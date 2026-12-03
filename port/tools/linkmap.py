"""Resolve the decomp's address-named cross-unit references for the port link.

Decompiled units often call code in other units through stand-in names that carry the original
GameCube address (fn_8004C288, Class::fn_8004C288, L_800571A4 constructors, lbl_80269D14 data),
while the real definition lives elsewhere under its proper name. The GameCube build never
links those units together, so it never had to resolve them; the port does.

This script maps original addresses to the symbols GCC emitted for them, using the
`// 0x8XXXXXXX` comment above each definition (found through the objects' DWARF line info), and
writes a linker script of aliases (stand-in name = real symbol) plus a report of what it
could not resolve.

Usage (from the repo root, after building port/build once):
    python port/tools/linkmap.py port/build port/build/gen
"""
import collections, os, re, subprocess, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
TOOLBIN = r"C:\msys64\mingw32\bin"
ADDR_COMMENT = re.compile(r"//\s*(0x8[0-9A-Fa-f]{7})\b")
ADDR_IN_NAME = re.compile(r"(?:fn_|func_|lbl_|L_|Unk|unk_)(8[0-9A-Fa-f]{7})")


def tool(name):
    p = os.path.join(TOOLBIN, name + ".exe")
    return p if os.path.exists(p) else name


def run(args):
    return subprocess.run(args, capture_output=True, text=True, errors="replace").stdout


_lines_cache = {}


def source_lines(path):
    if path not in _lines_cache:
        try:
            _lines_cache[path] = open(path, encoding="utf-8", errors="replace").read().splitlines()
        except OSError:
            _lines_cache[path] = []
    return _lines_cache[path]


def address_for(path, line):
    """The `// 0x8...` comment on the definition line or in the comment block right above it."""
    lines = source_lines(path)
    if not 0 < line <= len(lines):
        return None
    m = ADDR_COMMENT.search(lines[line - 1])
    if m and lines[line - 1].lstrip().startswith("//"):
        return int(m.group(1), 16)
    i = line - 2
    while i >= 0 and i >= line - 12:
        s = lines[i].strip()
        if s.startswith("//"):
            m = ADDR_COMMENT.search(s)
            if m:
                return int(m.group(1), 16)
        elif not s or s.endswith(("}", ";")):
            break  # left the definition's own lines and its comment block
        i -= 1
    return None


def cxxfilt(names):
    """GCC demangling for PE symbol names (MinGW's c++filt expects the leading underscore)."""
    # Bytes, not text: text mode on Windows sends CRLF, and then nothing demangles.
    out = subprocess.run([tool("c++filt")], input="\n".join(names).encode(),
                         capture_output=True).stdout.decode(errors="replace").splitlines()
    return dict(zip(names, out)) if len(out) == len(names) else {n: n for n in names}


def norm(demangled):
    """Loose form for matching CodeWarrior and GCC demanglings of the same declaration."""
    s = re.sub(r"\b(const|volatile)\b", "", demangled)
    s = re.sub(r"\blong\b", "int", s)
    s = s.replace("(void)", "()")
    return re.sub(r"\s+", "", s)


def name_and_arity(n):
    """'Class::fn' plus the parameter count, for a fuzzier second match."""
    i = n.find("(")
    if i < 0:
        return (n, -1)
    depth, count, inner = 0, 0, n[i + 1:n.rfind(")")]
    if inner.strip() in ("", "void"):
        return (n[:i], 0)
    for ch in inner:
        depth += ch in "<("
        depth -= ch in ">)"
        count += ch == "," and depth == 0
    return (n[:i], count + 1)


def vote(counter):
    """The agreed target of a reference, or None when the readings disagree."""
    ranked = sorted(counter.items(), key=lambda kv: -kv[1])
    if len(ranked) == 1 or ranked[0][1] >= 3 * ranked[1][1]:
        return ranked[0][0]
    return None


def main():
    build, out = sys.argv[1], sys.argv[2]
    lib = os.path.join(build, "libdecomp.a")
    os.makedirs(out, exist_ok=True)
    sys.path.insert(0, os.path.dirname(__file__))
    import gcrefs

    # Defined symbols with source locations.
    by_addr = collections.defaultdict(set)
    local_by_addr = collections.defaultdict(set)
    defined, global_defined = set(), set()
    for l in run([tool("nm"), "-l", "--defined-only", lib]).splitlines():
        head, _, loc = l.partition("\t")
        parts = head.split()
        if len(parts) < 3 or parts[1] not in "TtDdBbRrWwVv":
            continue
        name = parts[2]
        if name.startswith("."):  # section symbols (.text, .data$...), not definitions
            continue
        defined.add(name)
        if parts[1] in "TDBRWV":
            global_defined.add(name)
        if loc:
            m = re.match(r"(.*):(\d+)$", loc.strip())
            if m:
                path = m.group(1).replace("/", os.sep)
                addr = address_for(path, int(m.group(2)))
                if addr is not None:
                    # Only global symbols can be linked to; a static (local) definition at the
                    # address is recorded so the report can say why it was not used.
                    (by_addr if parts[1] in "TDBRWV" else local_by_addr)[addr].add(name)
    undefined = sorted(
        {l.split()[1] for l in run([tool("nm"), "--undefined-only", lib]).splitlines()
         if len(l.split()) == 2 and l.split()[0] == "U"} - defined)

    # Symbols the rest of the link provides: the port's own SDK layer and the toolchain runtime.
    portsdk = os.path.join(build, "libportsdk.a")
    port_defined = global_names(portsdk) if os.path.exists(portsdk) else set()
    runtime = toolchain_names(out)
    provided = port_defined | runtime

    # Second way to find a definition for an address: symbols.txt's name for it, matched by
    # demangled form against the port's own global definitions.
    gdem = cxxfilt(sorted(global_defined))
    def_by_norm = collections.defaultdict(set)
    def_by_arity = collections.defaultdict(set)
    for n, d in gdem.items():
        def_by_norm[norm(d)].add(n)
        def_by_arity[name_and_arity(norm(d))].add(n)
    names_at = collections.defaultdict(list)
    for n, a, _, _ in gcrefs.read_symbols():
        names_at[a].append(n)

    # What each GameCube-side reference really pointed at (read from main.dol).
    refs = gcrefs.gc_references(out)
    cwdem = gcrefs.cw_demangle(list(refs), out)
    ref_by_norm = collections.defaultdict(set)
    ref_by_arity = collections.defaultdict(set)
    for n, d in cwdem.items():
        ref_by_norm[norm(d)].add(n)
        ref_by_arity[name_and_arity(norm(d))].add(n)

    udem = cxxfilt(undefined)
    # C names: drop the PE underscore; a C name that is itself a CodeWarrior mangling (the decomp
    # declares a few as extern "C" Activate__7TrafficFv) is demangled the CodeWarrior way.
    plain_c = {u: u[1:] for u in undefined if udem[u] == u and u.startswith("_")
               and not u.startswith("__Z")}
    cw_plain = gcrefs.cw_demangle([p for p in plain_c.values() if "__" in p.strip("_")], out)
    for u, p in plain_c.items():
        udem[u] = cw_plain.get(p, p)

    def dol_target(u):
        d = norm(udem[u])
        for key, index in ((d, ref_by_norm), (name_and_arity(d), ref_by_arity)):
            cw = index.get(key)
            if cw:
                agreed = {vote(collections.Counter(refs[c])) for c in cw}
                if len(agreed) == 1 and None not in agreed:
                    return agreed.pop()
                return None
        return None

    def definitions_at(addr):
        cands = set(by_addr.get(addr, ()))
        if not cands:
            need = [n for n in names_at.get(addr, ())]
            for n, d in gcrefs.cw_demangle(need, out).items():
                nd = norm(d)
                cands |= def_by_norm.get(nd, set())
                if not cands:
                    cands |= def_by_arity.get(name_and_arity(nd), set())
        if not cands:
            # SDK / C library / CodeWarrior runtime: the port layer or the toolchain provides
            # it under its real name (OSGetTime, strcat) or a runtime equivalent (__nw__FUl).
            need = names_at.get(addr, [])
            for n, d in gcrefs.cw_demangle(need, out).items():
                for c in (CW_RUNTIME.get(n), "_" + n, port_by_norm.get(norm(d))):
                    if c and c in provided:
                        cands.add(c)
        return sorted(cands)

    # The port layer's C++ definitions by demangled form, to match CodeWarrior names.
    pdem = cxxfilt(sorted(n for n in port_defined if n.startswith("__Z")))
    port_by_norm = {norm(d): n for n, d in pdem.items()}

    aliases, unresolved, review = [], [], []
    unresolved_addr = {}
    for u in undefined:
        if u in provided:
            continue
        m = ADDR_IN_NAME.search(u)
        name_addr = int(m.group(1), 16) if m else None
        addr = dol_target(u)
        how = "dol"
        if addr is None:
            addr, how = name_addr, "name"
        if addr is None:
            unresolved.append((u, "no address (not referenced from a GameCube object)"))
            continue
        if name_addr is not None and how == "dol" and name_addr != addr:
            review.append((u, "name says 0x%08X but the DOL reference goes to 0x%08X"
                           % (name_addr, addr)))
        cands = definitions_at(addr)
        if not cands:
            what = ",".join(names_at.get(addr, ())) or "?"
            if local_by_addr.get(addr):
                unresolved.append((u, "only a static definition at 0x%08X (%s)" % (addr, what)))
            else:
                unresolved.append((u, "no definition at 0x%08X (%s)" % (addr, what)))
            unresolved_addr[u] = addr
            continue
        # Prefer a candidate with the same constructor/destructor variant (C1/C2/D0/D1/D2).
        variant = re.search(r"([CD][0-2])E", u)
        pick = cands
        if variant:
            same = [c for c in cands if variant.group(1) + "E" in c]
            pick = same or cands
        pick = sorted(pick, key=len)
        target = pick[0]
        if target == u:
            continue
        aliases.append((u, target, addr))
        # Parameter lists that disagree still link, but the call may pass the wrong things.
        ud, td = norm(udem[u]), norm(gdem.get(target, target))
        if "(" in ud and "(" in td and ud[ud.find("("):] != td[td.find("("):]:
            review.append((u, "declared %s, defined %s" % (udem[u], gdem.get(target, target))))

    # A linker script, not assembler: COFF can't express an alias to a symbol defined elsewhere.
    with open(os.path.join(out, "aliases.ld"), "w") as f:
        f.write("/* Generated by port/tools/linkmap.py: stand-in names -> real definitions. */\n")
        for u, target, addr in aliases:
            f.write("%s = %s; /* 0x%08X */\n" % (u, target, addr))
    with open(os.path.join(out, "unresolved.txt"), "w") as f:
        for u, why in unresolved:
            f.write("%s\t%s\t%s\n" % (u, udem.get(u, u), why))
    with open(os.path.join(out, "review.txt"), "w") as f:
        for u, why in review:
            f.write("%s\t%s\n" % (udem.get(u, u), why))
    write_stubs(os.path.join(out, "stubs.c"), unresolved, unresolved_addr, udem)
    print("linkmap: undefined %d -> aliased %d, stubbed %d, to review %d"
          % (len(undefined), len(aliases), len(unresolved), len(review)))


# CodeWarrior runtime helpers -> the GCC runtime functions that do the same job.
CW_RUNTIME = {
    "__nw__FUl": "__Znwj", "__nwa__FUl": "__Znaj", "__dl__FPv": "__ZdlPv", "__dla__FPv": "__ZdaPv",
    "__div2u": "___udivdi3", "__div2i": "___divdi3", "__mod2u": "___umoddi3", "__mod2i": "___moddi3",
    "__shl2i": "___ashldi3", "__shr2i": "___ashrdi3", "__shr2u": "___lshrdi3",
}


def global_names(lib):
    names = set()
    for l in run([tool("nm"), "--defined-only", lib]).splitlines():
        parts = l.split()
        if len(parts) == 3 and parts[1] in "TDBRWVIi":
            names.add(parts[2])
    return names


def toolchain_names(out):
    """Global symbols of the runtime libraries the port links by default (cached)."""
    cache = os.path.join(out, "toolchain_symbols.txt")
    gxx = tool("g++")
    version = run([gxx, "-dumpfullversion"]).strip()
    if os.path.exists(cache):
        lines = open(cache).read().splitlines()
        if lines and lines[0] == version:
            return set(lines[1:])
    names = set()
    for lib in ("libmsvcrt.a", "libmingwex.a", "libgcc.a", "libstdc++.a", "libmingw32.a",
                "libmoldname.a", "libkernel32.a"):
        path = run([gxx, "-print-file-name=" + lib]).strip()
        if os.path.exists(path):
            names |= global_names(path)
    with open(cache, "w") as f:
        f.write("\n".join([version] + sorted(names)))
    return names


def write_stubs(path, unresolved, unresolved_addr, udem):
    """Placeholder definitions for everything still unresolved, so the port links.

    Functions report their name and original address and stop (port_stub_hit). Data gets zeroed
    storage of its original size. Defining the real thing in port/src makes the stub disappear
    at the next build."""
    sizes = {}
    kinds = {}
    import gcrefs
    for n, a, t, sz in gcrefs.read_symbols():
        sizes.setdefault(a, sz)
        kinds.setdefault(a, t)
    with open(path, "w") as f:
        f.write("/* Generated by port/tools/linkmap.py: placeholders for code and data the port\n"
                " * does not provide yet. See unresolved.txt for why each one is here. */\n"
                "void port_stub_hit(const char* name, unsigned int address);\n\n")
        for i, (u, why) in enumerate(unresolved):
            addr = unresolved_addr.get(u, 0)
            d = udem.get(u, u)
            is_data = (kinds.get(addr) == "object" or "lbl_" in u
                       or d.startswith(("vtable for", "typeinfo for")) or u in DATA_NAMES)
            if addr and kinds.get(addr) == "function":
                is_data = False
            label = d.replace("\\", "\\\\").replace('"', '\\"').replace("*/", "* /")
            if is_data:
                size = max(sizes.get(addr, 0), 16)
                f.write('unsigned char port_stub_data_%d[%d] __asm__("%s") '
                        '__attribute__((aligned(16))); /* %s 0x%08X */\n'
                        % (i, size, u, label, addr))
            else:
                f.write('void port_stub_%d(void) __asm__("%s");\n'
                        'void port_stub_%d(void) { port_stub_hit("%s", 0x%08Xu); }\n'
                        % (i, u, i, label, addr))


# Unresolved names without an address that are data, not code.
DATA_NAMES = {"___OSBusClock", "___files"}


if __name__ == "__main__":
    main()
