// port/gfx.h on OpenGL 3.3 core (PC). The window comes from SDL.
//
// GX per-vertex lighting runs in the vertex shader, driven by uniforms. The TEV stages are
// generated into the fragment shader from the GfxTevKey, one program per key (cached).
#include "port/gfx.h"
#include "port/platform.h"

#include <SDL.h>
#include <SDL_opengl.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- GL entry points ---------------------------------------------------------------------------
#define GL_FUNCS(X)                                                                                \
    X(PFNGLCREATESHADERPROC, glCreateShader)                                                       \
    X(PFNGLSHADERSOURCEPROC, glShaderSource)                                                       \
    X(PFNGLCOMPILESHADERPROC, glCompileShader)                                                     \
    X(PFNGLGETSHADERIVPROC, glGetShaderiv)                                                         \
    X(PFNGLGETSHADERINFOLOGPROC, glGetShaderInfoLog)                                               \
    X(PFNGLCREATEPROGRAMPROC, glCreateProgram)                                                     \
    X(PFNGLATTACHSHADERPROC, glAttachShader)                                                       \
    X(PFNGLLINKPROGRAMPROC, glLinkProgram)                                                         \
    X(PFNGLGETPROGRAMIVPROC, glGetProgramiv)                                                       \
    X(PFNGLGETPROGRAMINFOLOGPROC, glGetProgramInfoLog)                                             \
    X(PFNGLDELETESHADERPROC, glDeleteShader)                                                       \
    X(PFNGLUSEPROGRAMPROC, glUseProgram)                                                           \
    X(PFNGLBINDATTRIBLOCATIONPROC, glBindAttribLocation)                                           \
    X(PFNGLGETUNIFORMLOCATIONPROC, glGetUniformLocation)                                           \
    X(PFNGLUNIFORM1IPROC, glUniform1i)                                                             \
    X(PFNGLUNIFORM4IVPROC, glUniform4iv)                                                           \
    X(PFNGLUNIFORM4FVPROC, glUniform4fv)                                                           \
    X(PFNGLUNIFORM3FVPROC, glUniform3fv)                                                           \
    X(PFNGLUNIFORMMATRIX4FVPROC, glUniformMatrix4fv)                                               \
    X(PFNGLGENVERTEXARRAYSPROC, glGenVertexArrays)                                                 \
    X(PFNGLBINDVERTEXARRAYPROC, glBindVertexArray)                                                 \
    X(PFNGLGENBUFFERSPROC, glGenBuffers)                                                           \
    X(PFNGLDELETEBUFFERSPROC, glDeleteBuffers)                                                     \
    X(PFNGLBINDBUFFERPROC, glBindBuffer)                                                           \
    X(PFNGLBUFFERDATAPROC, glBufferData)                                                           \
    X(PFNGLGETBUFFERSUBDATAPROC, glGetBufferSubData)                                               \
    X(PFNGLENABLEVERTEXATTRIBARRAYPROC, glEnableVertexAttribArray)                                 \
    X(PFNGLVERTEXATTRIBPOINTERPROC, glVertexAttribPointer)                                         \
    X(PFNGLACTIVETEXTUREPROC, glActiveTexture)                                                     \
    X(PFNGLBLENDEQUATIONPROC, glBlendEquation)                                                         X(PFNGLGENFRAMEBUFFERSPROC, glGenFramebuffers)                                                     X(PFNGLBINDFRAMEBUFFERPROC, glBindFramebuffer)                                                     X(PFNGLFRAMEBUFFERTEXTURE2DPROC, glFramebufferTexture2D)                                           X(PFNGLBLITFRAMEBUFFERPROC, glBlitFramebuffer)

#define DECLARE(type, name) static type p_##name;
GL_FUNCS(DECLARE)
#undef DECLARE
#define glCreateShader p_glCreateShader
#define glShaderSource p_glShaderSource
#define glCompileShader p_glCompileShader
#define glGetShaderiv p_glGetShaderiv
#define glGetShaderInfoLog p_glGetShaderInfoLog
#define glCreateProgram p_glCreateProgram
#define glAttachShader p_glAttachShader
#define glLinkProgram p_glLinkProgram
#define glGetProgramiv p_glGetProgramiv
#define glGetProgramInfoLog p_glGetProgramInfoLog
#define glDeleteShader p_glDeleteShader
#define glUseProgram p_glUseProgram
#define glBindAttribLocation p_glBindAttribLocation
#define glGetUniformLocation p_glGetUniformLocation
#define glUniform1i p_glUniform1i
#define glUniform4iv p_glUniform4iv
#define glUniform4fv p_glUniform4fv
#define glUniform3fv p_glUniform3fv
#define glUniformMatrix4fv p_glUniformMatrix4fv
#define glGenVertexArrays p_glGenVertexArrays
#define glBindVertexArray p_glBindVertexArray
#define glGenBuffers p_glGenBuffers
#define glDeleteBuffers p_glDeleteBuffers
#define glBindBuffer p_glBindBuffer
#define glBufferData p_glBufferData
#define glGetBufferSubData p_glGetBufferSubData
#define glEnableVertexAttribArray p_glEnableVertexAttribArray
#define glVertexAttribPointer p_glVertexAttribPointer
#define glActiveTexture p_glActiveTexture
#define glBlendEquation p_glBlendEquation
#define glGenFramebuffers p_glGenFramebuffers
#define glBindFramebuffer p_glBindFramebuffer
#define glFramebufferTexture2D p_glFramebufferTexture2D
#define glBlitFramebuffer p_glBlitFramebuffer

static SDL_Window* s_window;
static SDL_GLContext s_gl;
static GLuint s_vao, s_vbo, s_ibo;
static int s_outX, s_outY, s_outW, s_outH; // the 4:3 picture inside the window
static int s_winW, s_winH;
// Set at exit, before the game's static destructors run (they may still try to present).
static int s_shutDown;
static void OnExit(void) { s_shutDown = 1; }

struct GfxTexture {
    GLuint id;
    int width, height, levels;
    int wrapS, wrapT, linear; // what the GL object is set to
};

struct GfxMesh {
    GLuint vbo, ibo;
    int prim, count, indexed;
    int numVerts;
    GfxVertex* staging; // dynamic (gfx_mesh_vertices): uploaded at the next draw when dirty
    int stagingDirty;
    float* stream;      // gfx_mesh_stream: merged into staging at the next draw
    int streamPending;  // 0 none, 1 positions, 2 positions and normals
};

// --- Window ------------------------------------------------------------------------------------
static void UpdateOutputRect(void) {
    SDL_GL_GetDrawableSize(s_window, &s_winW, &s_winH);
    // The 640x528 frame is shown at 4:3, as on a TV.
    int w = s_winW, h = s_winW * 3 / 4;
    if (h > s_winH) {
        h = s_winH;
        w = s_winH * 4 / 3;
    }
    s_outX = (s_winW - w) / 2;
    s_outY = (s_winH - h) / 2;
    s_outW = w;
    s_outH = h;
}

int gfx_init(void) {
    if (s_window) {
        return 1;
    }
    atexit(OnExit);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    // 16:9 with widescreen on (PORT_WIDESCREEN, default 1: races fill it, see gx_state.cpp).
    const char* ws = getenv("PORT_WIDESCREEN");
    int winW = (ws && ws[0] == '0') ? 960 : 1280;
    s_window = SDL_CreateWindow("Road Rage", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, winW,
                                720, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!s_window) {
        port_log("[gfx] SDL_CreateWindow: %s", SDL_GetError());
        return 0;
    }
    s_gl = SDL_GL_CreateContext(s_window);
    if (!s_gl) {
        port_log("[gfx] SDL_GL_CreateContext: %s", SDL_GetError());
        return 0;
    }
#define LOAD(type, name)                                                                           \
    p_##name = (type)SDL_GL_GetProcAddress(#name);                                                 \
    if (!p_##name) {                                                                               \
        port_log("[gfx] missing GL function %s", #name);                                           \
        return 0;                                                                                  \
    }
    GL_FUNCS(LOAD)
#undef LOAD
    SDL_GL_SetSwapInterval(1);
    port_log("[gfx] %s / %s", glGetString(GL_RENDERER), glGetString(GL_VERSION));
    {
        int stencil = 0;
        SDL_GL_GetAttribute(SDL_GL_STENCIL_SIZE, &stencil);
        if (stencil < 8) { // the car shadows (the GameCube's alpha plane) count in it
            port_log("[gfx] only %d stencil bits: shadows may be wrong", stencil);
        }
    }

    glGenVertexArrays(1, &s_vao);
    glBindVertexArray(s_vao);
    glGenBuffers(1, &s_vbo);
    glGenBuffers(1, &s_ibo);
    UpdateOutputRect();
    return 1;
}

// --- Programs ----------------------------------------------------------------------------------
enum {
    U_MV, U_PROJ, U_CHAN_CFG, U_CHAN_AMB, U_CHAN_MAT, U_LIGHT_POS, U_LIGHT_DIR, U_LIGHT_A,
    U_LIGHT_K, U_LIGHT_COL, U_TEX0, U_TEX1, U_TEVREG, U_ALPHA_REF, U_FOG_COL, U_FOG_RANGE,
    U_TEXMTX, U_COUNT
};
static const char* s_uniformNames[U_COUNT] = {
    "uMV", "uProj", "uChanCfg", "uChanAmb", "uChanMat", "uLightPos", "uLightDir", "uLightA",
    "uLightK", "uLightCol", "uTex0", "uTex1", "uTevReg", "uAlphaRef", "uFogCol", "uFogRange",
    "uTexMtx",
};

typedef struct Program {
    GfxTevKey key;
    GLuint id;
    GLint u[U_COUNT];
} Program;

#define MAX_PROGRAMS 64
static Program s_programs[MAX_PROGRAMS];
static int s_numPrograms;

static const char* s_vertexShader =
    "#version 330 core\n"
    "in vec3 aPos; in vec3 aNrm; in vec4 aCol; in vec2 aUV0; in vec2 aUV1;\n"
    "uniform vec4 uMV[3]; uniform mat4 uProj; uniform vec4 uTexMtx[4];\n"
    // per channel (COLOR0, COLOR1, ALPHA0, ALPHA1): enable, ambSrc, matSrc, attnFn | mask << 8
    "uniform ivec4 uChanCfg[4]; uniform vec4 uChanAmb[4]; uniform vec4 uChanMat[4];\n"
    "uniform vec3 uLightPos[8]; uniform vec3 uLightDir[8]; uniform vec3 uLightA[8];\n"
    "uniform vec3 uLightK[8]; uniform vec4 uLightCol[8];\n"
    "out vec4 vCol0; out vec4 vCol1; out vec2 vTex0; out vec2 vTex1; out float vEyeZ;\n"
    "vec4 Lit(int c, vec3 p, vec3 n) {\n"
    "    ivec4 cfg = uChanCfg[c];\n"
    "    vec4 mat = cfg.z != 0 ? aCol : uChanMat[c];\n"
    "    if (cfg.x == 0) return mat;\n"
    "    vec4 acc = cfg.y != 0 ? aCol : uChanAmb[c];\n"
    "    int attnFn = cfg.w & 0xFF; int mask = cfg.w >> 8;\n"
    "    for (int i = 0; i < 8; i++) {\n"
    "        if ((mask & (1 << i)) == 0) continue;\n"
    "        vec3 ldir; float attn;\n"
    "        if (attnFn == 0) {\n" // GX_AF_SPEC
    "            ldir = normalize(uLightPos[i]);\n"
    "            attn = dot(n, ldir) >= 0.0 ? max(0.0, dot(n, uLightDir[i])) : 0.0;\n"
    "            attn = max(0.0, dot(uLightA[i], vec3(1.0, attn, attn * attn))) /\n"
    "                   dot(uLightK[i], vec3(1.0, attn, attn * attn));\n"
    "        } else if (attnFn == 1) {\n" // GX_AF_SPOT
    "            ldir = uLightPos[i] - p; float d2 = dot(ldir, ldir); float d = sqrt(d2);\n"
    "            ldir /= d;\n"
    "            attn = max(0.0, dot(ldir, uLightDir[i]));\n"
    "            attn = max(0.0, uLightA[i].x + uLightA[i].y * attn + uLightA[i].z * attn * attn) /\n"
    "                   dot(uLightK[i], vec3(1.0, d, d2));\n"
    "        } else {\n"
    "            ldir = normalize(uLightPos[i] - p); attn = 1.0;\n"
    "        }\n"
    "        float diff = attnFn == 0 ? 1.0 : max(0.0, dot(ldir, n));\n" // GX_DF_CLAMP
    "        acc += attn * diff * uLightCol[i];\n"
    "    }\n"
    "    return mat * clamp(acc, 0.0, 1.0);\n"
    "}\n"
    "void main() {\n"
    "    vec4 p4 = vec4(aPos, 1.0);\n"
    "    vec3 p = vec3(dot(uMV[0], p4), dot(uMV[1], p4), dot(uMV[2], p4));\n"
    "    vec3 n = normalize(vec3(dot(uMV[0].xyz, aNrm), dot(uMV[1].xyz, aNrm), dot(uMV[2].xyz, aNrm)) + 1e-12);\n"
    "    vec4 clip = uProj * vec4(p, 1.0);\n"
    "    clip.z = 2.0 * clip.z + clip.w;\n" // GX clip depth [-w, 0] -> GL [-w, w]
    "    gl_Position = clip;\n"
    "    vEyeZ = -p.z;\n"
    "    vCol0 = vec4(Lit(0, p, n).rgb, Lit(2, p, n).a);\n"
    "    vCol1 = vec4(Lit(1, p, n).rgb, Lit(3, p, n).a);\n"
    "    vec4 s0 = vec4(aUV0, 1.0, 1.0); vec4 s1 = vec4(aUV1, 1.0, 1.0);\n"
    "    vTex0 = vec2(dot(uTexMtx[0], s0), dot(uTexMtx[1], s0));\n"
    "    vTex1 = vec2(dot(uTexMtx[2], s1), dot(uTexMtx[3], s1));\n"
    "}\n";

static const char* ColorArg(int a) {
    static const char* names[16] = {
        "prev.rgb", "prev.aaa", "c0.rgb", "c0.aaa", "c1.rgb", "c1.aaa", "c2.rgb", "c2.aaa",
        "tex.rgb", "tex.aaa", "ras.rgb", "ras.aaa", "vec3(1.0)", "vec3(0.5)", "vec3(1.0)", "vec3(0.0)",
    };
    return names[a & 15];
}

static const char* AlphaArg(int a) {
    static const char* names[8] = {"prev.a", "c0.a", "c1.a", "c2.a", "tex.a", "ras.a", "1.0", "0.0"};
    return names[a & 7];
}

static const char* ScaleExpr(int s) {
    static const char* names[4] = {"1.0", "2.0", "4.0", "0.5"};
    return names[s & 3];
}

static void AppendStage(char* fs, size_t size, const GfxTevStage* st, int index) {
    char buf[1600];
    const char* tex = "vec4(1.0)";
    if (st->texMap != 0xFF) {
        tex = st->texMap == 0 ? (st->texCoord == 1 ? "texture(uTex0, vTex1)" : "texture(uTex0, vTex0)")
                              : (st->texCoord == 0 ? "texture(uTex1, vTex0)" : "texture(uTex1, vTex1)");
    }
    const char* ras = st->channel == 5 ? "vCol1" : st->channel == 4 ? "vCol0" : "vec4(0.0)";
    char colour[400], alpha[400];
    const char *a = ColorArg(st->colorIn[0]), *b = ColorArg(st->colorIn[1]),
               *c = ColorArg(st->colorIn[2]), *d = ColorArg(st->colorIn[3]);
    if (st->colorOp <= 1) {
        snprintf(colour, sizeof(colour), "clamp((%s %s mix(%s, %s, %s)) * %s, 0.0, 1.0)", d,
                 st->colorOp ? "-" : "+", a, b, c, ScaleExpr(st->colorScale));
    } else if (st->colorOp == 15) { // GX_TEV_COMP_RGB8_EQ
        snprintf(colour, sizeof(colour), "clamp(%s + mix(vec3(0.0), %s, vec3(equal(%s, %s))), 0.0, 1.0)", d, c, a, b);
    } else { // the other compares, as GX_TEV_COMP_RGB8_GT
        snprintf(colour, sizeof(colour), "clamp(%s + mix(vec3(0.0), %s, vec3(greaterThan(%s, %s))), 0.0, 1.0)", d, c, a, b);
    }
    const char *aa = AlphaArg(st->alphaIn[0]), *ab = AlphaArg(st->alphaIn[1]),
               *ac = AlphaArg(st->alphaIn[2]), *ad = AlphaArg(st->alphaIn[3]);
    if (st->alphaOp <= 1) {
        snprintf(alpha, sizeof(alpha), "clamp((%s %s mix(%s, %s, %s)) * %s, 0.0, 1.0)", ad,
                 st->alphaOp ? "-" : "+", aa, ab, ac, ScaleExpr(st->alphaScale));
    } else if (st->alphaOp == 15) { // GX_TEV_COMP_A8_EQ
        snprintf(alpha, sizeof(alpha), "clamp(%s + (abs(%s - %s) < 0.002 ? %s : 0.0), 0.0, 1.0)", ad, aa, ab, ac);
    } else { // GX_TEV_COMP_A8_GT and the rest
        snprintf(alpha, sizeof(alpha), "clamp(%s + (%s > %s + 0.002 ? %s : 0.0), 0.0, 1.0)", ad, aa, ab, ac);
    }
    snprintf(buf, sizeof(buf),
             "    // stage %d\n"
             "    tex = %s; ras = %s;\n"
             "    prev = vec4(%s, %s);\n",
             index, tex, ras, colour, alpha);
    strncat(fs, buf, size - strlen(fs) - 1);
}

static GLuint Compile(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, 0);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[2048];
        glGetShaderInfoLog(s, sizeof(log), 0, log);
        port_fatal("[gfx] shader compile failed:\n%s\n%s", log, src);
    }
    return s;
}

static Program* GetProgram(const GfxTevKey* key) {
    for (int i = 0; i < s_numPrograms; i++) {
        if (memcmp(&s_programs[i].key, key, sizeof(*key)) == 0) {
            return &s_programs[i];
        }
    }
    if (s_numPrograms == MAX_PROGRAMS) {
        port_fatal("[gfx] more than %d TEV setups", MAX_PROGRAMS);
    }
    char fs[8192] =
        "#version 330 core\n"
        "in vec4 vCol0; in vec4 vCol1; in vec2 vTex0; in vec2 vTex1; in float vEyeZ;\n"
        "uniform sampler2D uTex0; uniform sampler2D uTex1;\n"
        "uniform vec4 uTevReg[4]; uniform ivec4 uAlphaRef; uniform vec4 uFogCol; uniform vec4 uFogRange;\n"
        "out vec4 fragColour;\n"
        "void main() {\n"
        "    vec4 prev = uTevReg[0], c0 = uTevReg[1], c1 = uTevReg[2], c2 = uTevReg[3];\n"
        "    vec4 tex, ras;\n";
    for (int i = 0; i < key->numStages && i < 3; i++) {
        AppendStage(fs, sizeof(fs), &key->stages[i], i);
    }
    if (key->alphaTest) {
        strncat(fs,
                "    int a = int(prev.a * 255.0 + 0.5); bool pass;\n"
                "    switch (uAlphaRef.x) {\n"
                "    case 0: pass = false; break; case 1: pass = a < uAlphaRef.y; break;\n"
                "    case 2: pass = a == uAlphaRef.y; break; case 3: pass = a <= uAlphaRef.y; break;\n"
                "    case 4: pass = a > uAlphaRef.y; break; case 5: pass = a != uAlphaRef.y; break;\n"
                "    case 6: pass = a >= uAlphaRef.y; break; default: pass = true; break; }\n"
                "    if (!pass) discard;\n",
                sizeof(fs) - strlen(fs) - 1);
    }
    if (key->fog) {
        strncat(fs,
                "    float f = clamp((vEyeZ - uFogRange.x) / max(uFogRange.y - uFogRange.x, 1e-4), 0.0, 1.0);\n"
                "    prev.rgb = mix(prev.rgb, uFogCol.rgb, f);\n",
                sizeof(fs) - strlen(fs) - 1);
    }
    strncat(fs, "    fragColour = prev;\n}\n", sizeof(fs) - strlen(fs) - 1);

    Program* p = &s_programs[s_numPrograms++];
    p->key = *key;
    {
        // The setups the game uses, for building the Vita's precompiled program set.
        char hex[sizeof(*key) * 2 + 1];
        for (size_t i = 0; i < sizeof(*key); i++) {
            snprintf(hex + i * 2, 3, "%02X", ((const uint8_t*)key)[i]);
        }
        port_log("[gfx] program %d: %s", s_numPrograms - 1, hex);
    }
    GLuint vs = Compile(GL_VERTEX_SHADER, s_vertexShader);
    GLuint f = Compile(GL_FRAGMENT_SHADER, fs);
    p->id = glCreateProgram();
    glAttachShader(p->id, vs);
    glAttachShader(p->id, f);
    glBindAttribLocation(p->id, 0, "aPos");
    glBindAttribLocation(p->id, 1, "aNrm");
    glBindAttribLocation(p->id, 2, "aCol");
    glBindAttribLocation(p->id, 3, "aUV0");
    glBindAttribLocation(p->id, 4, "aUV1");
    glLinkProgram(p->id);
    GLint ok = 0;
    glGetProgramiv(p->id, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[2048];
        glGetProgramInfoLog(p->id, sizeof(log), 0, log);
        port_fatal("[gfx] program link failed:\n%s", log);
    }
    glDeleteShader(vs);
    glDeleteShader(f);
    for (int i = 0; i < U_COUNT; i++) {
        p->u[i] = glGetUniformLocation(p->id, s_uniformNames[i]);
    }
    glUseProgram(p->id);
    glUniform1i(p->u[U_TEX0], 0);
    glUniform1i(p->u[U_TEX1], 1);
    return p;
}

// --- Textures ----------------------------------------------------------------------------------
GfxTexture* gfx_texture_create(int width, int height, int levels, int format) {
    (void)format;
    GfxTexture* t = (GfxTexture*)calloc(1, sizeof(GfxTexture));
    t->width = width;
    t->height = height;
    t->levels = levels < 1 ? 1 : levels;
    t->wrapS = t->wrapT = t->linear = -1;
    glGenTextures(1, &t->id);
    glBindTexture(GL_TEXTURE_2D, t->id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, t->levels - 1);
    for (int i = 0; i < t->levels; i++) {
        int w = width >> i, h = height >> i;
        glTexImage2D(GL_TEXTURE_2D, i, GL_RGBA8, w ? w : 1, h ? h : 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, 0);
    }
    return t;
}

void gfx_texture_upload(GfxTexture* t, int level, const void* pixels) {
    int w = t->width >> level, h = t->height >> level;
    glBindTexture(GL_TEXTURE_2D, t->id);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexSubImage2D(GL_TEXTURE_2D, level, 0, 0, w ? w : 1, h ? h : 1, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
}

void gfx_texture_upload_rows(GfxTexture* t, int level, int y, int rows, const void* pixels) {
    int w = t->width >> level;
    glBindTexture(GL_TEXTURE_2D, t->id);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexSubImage2D(GL_TEXTURE_2D, level, 0, y, w ? w : 1, rows, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
}

// Static destructors release textures and meshes after SDL_Quit has taken the GL context
// down; their GL objects went with it.
static int GLAlive(void) {
    return s_gl && SDL_GL_GetCurrentContext() == s_gl;
}

unsigned gfx_free_bytes(void) {
    return 0xFFFFFFFFu;
}

void gfx_texture_destroy(GfxTexture* t) {
    if (t) {
        if (GLAlive()) {
            glDeleteTextures(1, &t->id);
        }
        free(t);
    }
}

static GLint GLWrap(int gx) {
    return gx == 1 ? GL_REPEAT : gx == 2 ? GL_MIRRORED_REPEAT : GL_CLAMP_TO_EDGE;
}

static void BindTexture(int unit, GfxTexture* t, int wrapS, int wrapT, int linear) {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, t ? t->id : 0);
    if (!t) {
        return;
    }
    if (t->wrapS != wrapS || t->wrapT != wrapT) {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GLWrap(wrapS));
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GLWrap(wrapT));
        t->wrapS = wrapS;
        t->wrapT = wrapT;
    }
    if (t->linear != linear) {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, linear ? GL_LINEAR : GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                        t->levels > 1 ? (linear ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_NEAREST)
                                      : (linear ? GL_LINEAR : GL_NEAREST));
        t->linear = linear;
    }
}

// --- Meshes ------------------------------------------------------------------------------------
GfxMesh* gfx_mesh_create(int prim, const GfxVertex* verts, int numVerts, const uint16_t* indices,
                         int numIndices) {
    GfxMesh* m = (GfxMesh*)calloc(1, sizeof(GfxMesh));
    m->prim = prim;
    m->numVerts = numVerts;
    glGenBuffers(1, &m->vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m->vbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)numVerts * sizeof(GfxVertex), verts, GL_STATIC_DRAW);
    if (indices && numIndices) {
        glGenBuffers(1, &m->ibo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m->ibo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)numIndices * 2, indices, GL_STATIC_DRAW);
        m->indexed = 1;
        m->count = numIndices;
    } else {
        m->count = numVerts;
    }
    return m;
}

void gfx_mesh_destroy(GfxMesh* m) {
    if (m) {
        if (GLAlive()) {
            glDeleteBuffers(1, &m->vbo);
            if (m->ibo) {
                glDeleteBuffers(1, &m->ibo);
            }
        }
        free(m->staging);
        free(m->stream);
        free(m);
    }
}

GfxVertex* gfx_mesh_vertices(GfxMesh* m) {
    if (!m || m->numVerts <= 0) {
        return NULL;
    }
    if (!m->staging) {
        m->staging = (GfxVertex*)malloc((size_t)m->numVerts * sizeof(GfxVertex));
        if (!m->staging) {
            return NULL;
        }
        glBindBuffer(GL_ARRAY_BUFFER, m->vbo);
        glGetBufferSubData(GL_ARRAY_BUFFER, 0, (GLsizeiptr)m->numVerts * sizeof(GfxVertex), m->staging);
    }
    m->stagingDirty = 1;
    return m->staging;
}

float* gfx_mesh_stream(GfxMesh* m, int withNormals) {
    if (!gfx_mesh_vertices(m)) {
        return NULL;
    }
    if (!m->stream) {
        m->stream = (float*)malloc((size_t)m->numVerts * 6 * sizeof(float));
        if (!m->stream) {
            return NULL;
        }
    }
    m->streamPending = withNormals ? 2 : 1;
    return m->stream;
}

int gfx_mesh_vertex_count(const GfxMesh* m) {
    return m ? m->numVerts : 0;
}

GfxState* gfx_state_slot(void) {
    static GfxState s;
    return &s;
}

// GL draws as the game submits: nothing is deferred.
void* gfx_defer(void (*fn)(void* data), int size) {
    (void)fn;
    (void)size;
    return NULL;
}

void gfx_deferred_flush(const void* key) {
    (void)key;
}

GfxVertex* gfx_frame_vertices(int numVerts) {
    (void)numVerts;
    return NULL; // nothing is deferred here
}

void gfx_draw_frame_vertices(const GfxState* state, const GfxVertex* verts, int numVerts) {
    gfx_draw(state, GFX_PRIM_TRIANGLES, verts, numVerts, NULL, 0);
}

// --- Drawing -----------------------------------------------------------------------------------
static void Colour4(float* out, const uint8_t* c) {
    for (int i = 0; i < 4; i++) {
        out[i] = c[i] / 255.0f;
    }
}

static void ToWindowRect(float x, float y, float w, float h, int* gx, int* gy, int* gw, int* gh) {
    float sx = (float)s_outW / GFX_FRAME_WIDTH, sy = (float)s_outH / GFX_FRAME_HEIGHT;
    *gx = s_outX + (int)floorf(x * sx + 0.5f); // x < 0: the widescreen sides
    *gw = (int)(w * sx + 0.5f);
    *gh = (int)(h * sy + 0.5f);
    *gy = s_outY + s_outH - (int)((y + h) * sy + 0.5f);
}

static GLenum BlendFactor(int gx, int isDst) {
    switch (gx) {
    case 0: return GL_ZERO;
    case 1: return GL_ONE;
    case 2: return isDst ? GL_SRC_COLOR : GL_DST_COLOR;
    case 3: return isDst ? GL_ONE_MINUS_SRC_COLOR : GL_ONE_MINUS_DST_COLOR;
    case 4: return GL_SRC_ALPHA;
    case 5: return GL_ONE_MINUS_SRC_ALPHA;
    case 6: return GL_DST_ALPHA;
    default: return GL_ONE_MINUS_DST_ALPHA;
    }
}

static const GLenum s_compare[8] = {GL_NEVER,   GL_LESS,     GL_EQUAL,  GL_LEQUAL,
                                    GL_GREATER, GL_NOTEQUAL, GL_GEQUAL, GL_ALWAYS};

static void Apply(const GfxState* s) {
    Program* p = GetProgram(&s->tev);
    glUseProgram(p->id);

    float mv[12];
    memcpy(mv, s->modelview, sizeof(mv));
    glUniform4fv(p->u[U_MV], 3, mv);
    glUniformMatrix4fv(p->u[U_PROJ], 1, GL_TRUE, s->projection);
    float texMtx[16];
    memcpy(texMtx, s->texMtx, sizeof(texMtx));
    glUniform4fv(p->u[U_TEXMTX], 4, texMtx);

    GLint cfg[16];
    float amb[16], mat[16];
    for (int c = 0; c < 4; c++) {
        const GfxChannel* ch = &s->chans[c];
        cfg[c * 4 + 0] = ch->enable;
        cfg[c * 4 + 1] = ch->ambSrc;
        cfg[c * 4 + 2] = ch->matSrc;
        cfg[c * 4 + 3] = ch->attnFn | (ch->lightMask << 8);
        Colour4(&amb[c * 4], ch->amb);
        Colour4(&mat[c * 4], ch->mat);
    }
    glUniform4iv(p->u[U_CHAN_CFG], 4, cfg);
    glUniform4fv(p->u[U_CHAN_AMB], 4, amb);
    glUniform4fv(p->u[U_CHAN_MAT], 4, mat);

    float pos[24], dir[24], la[24], lk[24], col[32];
    for (int i = 0; i < 8; i++) {
        memcpy(&pos[i * 3], s->lights[i].pos, 12);
        memcpy(&dir[i * 3], s->lights[i].dir, 12);
        memcpy(&la[i * 3], s->lights[i].a, 12);
        memcpy(&lk[i * 3], s->lights[i].k, 12);
        Colour4(&col[i * 4], s->lights[i].colour);
    }
    glUniform3fv(p->u[U_LIGHT_POS], 8, pos);
    glUniform3fv(p->u[U_LIGHT_DIR], 8, dir);
    glUniform3fv(p->u[U_LIGHT_A], 8, la);
    glUniform3fv(p->u[U_LIGHT_K], 8, lk);
    glUniform4fv(p->u[U_LIGHT_COL], 8, col);

    float reg[16];
    for (int i = 0; i < 4; i++) {
        Colour4(&reg[i * 4], s->tevColour[i]);
    }
    glUniform4fv(p->u[U_TEVREG], 4, reg);
    GLint aref[4] = {s->alphaFunc, s->alphaRef, 0, 0};
    glUniform4iv(p->u[U_ALPHA_REF], 1, aref);
    float fogCol[4], fogRange[4] = {s->fogStart, s->fogEnd, s->fogNear, s->fogFar};
    Colour4(fogCol, s->fogColour);
    glUniform4fv(p->u[U_FOG_COL], 1, fogCol);
    glUniform4fv(p->u[U_FOG_RANGE], 1, fogRange);

    BindTexture(0, s->textures[0], s->wrapS[0], s->wrapT[0], s->linear[0]);
    BindTexture(1, s->textures[1], s->wrapS[1], s->wrapT[1], s->linear[1]);

    if (s->blendType == 1 || s->blendType == 3) {
        glEnable(GL_BLEND);
        if (s->blendType == 3) {
            glBlendEquation(GL_FUNC_REVERSE_SUBTRACT);
            glBlendFunc(GL_ONE, GL_ONE);
        } else {
            glBlendEquation(GL_FUNC_ADD);
            glBlendFunc(BlendFactor(s->blendSrc, 0), BlendFactor(s->blendDst, 1));
        }
    } else {
        glDisable(GL_BLEND);
    }
    if (s->zEnable) {
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(s_compare[s->zFunc & 7]);
    } else {
        glDisable(GL_DEPTH_TEST);
    }
    glDepthMask(s->zWrite ? GL_TRUE : GL_FALSE);
    // GX's front faces are the ones that come out clockwise in GL's window space (checked in game:
    // with CCW fronts, GX_CULL_BACK removed the road, the sky and the outside of the cars).
    glFrontFace(GL_CW);
    if (s->cull == 0) {
        glDisable(GL_CULL_FACE);
    } else {
        glEnable(GL_CULL_FACE);
        glCullFace(s->cull == 1 ? GL_FRONT : s->cull == 2 ? GL_BACK : GL_FRONT_AND_BACK);
    }
    glColorMask(s->colourWrite, s->colourWrite, s->colourWrite, s->alphaWrite);
    if (s->stencilFunc == 7 && s->stencilPass == GFX_STENCIL_KEEP && s->stencilZFail == GFX_STENCIL_KEEP) {
        glDisable(GL_STENCIL_TEST);
    } else {
        static const GLenum ops[4] = {GL_KEEP, GL_REPLACE, GL_INCR, GL_DECR};
        glEnable(GL_STENCIL_TEST);
        glStencilFunc(s_compare[s->stencilFunc & 7], s->stencilRef, 0xFF);
        glStencilOp(GL_KEEP, ops[s->stencilZFail & 3], ops[s->stencilPass & 3]);
        glStencilMask(0xFF);
    }

    int x, y, w, h;
    ToWindowRect(s->viewport[0], s->viewport[1], s->viewport[2], s->viewport[3], &x, &y, &w, &h);
    glViewport(x, y, w, h);
    ToWindowRect((float)s->scissor[0], (float)s->scissor[1], (float)s->scissor[2], (float)s->scissor[3],
              &x, &y, &w, &h);
    glEnable(GL_SCISSOR_TEST);
    glScissor(x, y, w, h);
}

static void SetAttribs(void) {
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(GfxVertex), (void*)offsetof(GfxVertex, pos));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(GfxVertex), (void*)offsetof(GfxVertex, nrm));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(GfxVertex), (void*)offsetof(GfxVertex, colour));
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(GfxVertex), (void*)offsetof(GfxVertex, uv[0]));
    glEnableVertexAttribArray(4);
    glVertexAttribPointer(4, 2, GL_FLOAT, GL_FALSE, sizeof(GfxVertex), (void*)offsetof(GfxVertex, uv[1]));
}

static GLenum GLPrim(int prim) {
    return prim == GFX_PRIM_LINES ? GL_LINES : prim == GFX_PRIM_POINTS ? GL_POINTS : GL_TRIANGLES;
}

static int s_statDraws, s_statVerts;

void gfx_take_stats(int* draws, int* verts) {
    *draws = s_statDraws;
    *verts = s_statVerts;
    s_statDraws = s_statVerts = 0;
}

const char* gfx_take_timing(int frames) {
    (void)frames;
    return "";
}

// Development aid: PORT_TRACE=<seconds> prints every draw of one frame after that time.
static int s_traceFrame; // 1 while tracing the current frame, 2 once done
static void TraceDraw(const GfxState* st, const GfxVertex* v, int n) {
    const float* m = st->modelview;
    const float* P = st->projection;
    fprintf(stderr, "[trace] draw n=%d tex=%p/%p blend=%d %d->%d atest=%d f%d r%d z=%d/%d cw=%d aw=%d cull=%d stages=%d tg=%d ch=%d\n",
            n, (void*)st->textures[0], (void*)st->textures[1], st->blendType, st->blendSrc, st->blendDst,
            st->tev.alphaTest, st->alphaFunc, st->alphaRef, st->zEnable, st->zWrite, st->colourWrite,
            st->alphaWrite, st->cull, st->tev.numStages, st->tev.numTexGens, st->tev.numChans);
    for (int i = 0; i < st->tev.numStages; i++) {
        const GfxTevStage* t = &st->tev.stages[i];
        fprintf(stderr, "[trace]   st%d tc%d map%d ch%d c[%d %d %d %d] op%d s%d a[%d %d %d %d] op%d s%d\n", i,
                t->texCoord, t->texMap, t->channel, t->colorIn[0], t->colorIn[1], t->colorIn[2],
                t->colorIn[3], t->colorOp, t->colorScale, t->alphaIn[0], t->alphaIn[1], t->alphaIn[2],
                t->alphaIn[3], t->alphaOp, t->alphaScale);
    }
    const GfxChannel* c0 = &st->chans[0];
    const GfxChannel* a0 = &st->chans[2];
    fprintf(stderr, "[trace]   chan0 en%d amb%d mat%d mat=%d,%d,%d,%d  alpha0 en%d mat%d mat=%d  tevreg0=%d,%d,%d,%d vp=%.0f,%.0f,%.0f,%.0f sc=%d,%d,%d,%d\n",
            c0->enable, c0->ambSrc, c0->matSrc, c0->mat[0], c0->mat[1], c0->mat[2], c0->mat[3], a0->enable,
            a0->matSrc, a0->mat[3], st->tevColour[1][0], st->tevColour[1][1], st->tevColour[1][2],
            st->tevColour[1][3], st->viewport[0], st->viewport[1], st->viewport[2], st->viewport[3],
            st->scissor[0], st->scissor[1], st->scissor[2], st->scissor[3]);
    fprintf(stderr, "[trace]   mv %g %g %g %g | %g %g %g %g | %g %g %g %g\n", m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11]);
    fprintf(stderr, "[trace]   pj %g %g %g %g | %g %g %g %g | %g %g %g %g | %g %g %g %g\n", P[0], P[1], P[2], P[3], P[4], P[5], P[6], P[7], P[8], P[9], P[10], P[11], P[12], P[13], P[14], P[15]);
    for (int i = 0; i < n && i < 4; i++) {
        float e[3], c[4];
        for (int r = 0; r < 3; r++) {
            e[r] = m[r * 4] * v[i].pos[0] + m[r * 4 + 1] * v[i].pos[1] + m[r * 4 + 2] * v[i].pos[2] + m[r * 4 + 3];
        }
        for (int r = 0; r < 4; r++) {
            c[r] = P[r * 4] * e[0] + P[r * 4 + 1] * e[1] + P[r * 4 + 2] * e[2] + P[r * 4 + 3];
        }
        fprintf(stderr, "[trace]   v%d pos=%.4f,%.4f,%.4f ndc=%.2f,%.2f,%.2f col=%d,%d,%d,%d uv=%.2f,%.2f\n", i,
                v[i].pos[0], v[i].pos[1], v[i].pos[2], c[0] / c[3], c[1] / c[3], c[2] / c[3], v[i].colour[0],
                v[i].colour[1], v[i].colour[2], v[i].colour[3], v[i].uv[0][0], v[i].uv[0][1]);
    }
}

void gfx_draw(const GfxState* state, int prim, const GfxVertex* verts, int numVerts,
              const uint16_t* indices, int numIndices) {
    if (numVerts <= 0) {
        return;
    }
    if (s_traceFrame == 1) {
        TraceDraw(state, verts, numVerts);
    }
    s_statDraws++;
    s_statVerts += numVerts;
    Apply(state);
    glBindBuffer(GL_ARRAY_BUFFER, s_vbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)numVerts * sizeof(GfxVertex), verts, GL_STREAM_DRAW);
    SetAttribs();
    if (indices && numIndices) {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, s_ibo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)numIndices * 2, indices, GL_STREAM_DRAW);
        glDrawElements(GLPrim(prim), numIndices, GL_UNSIGNED_SHORT, 0);
    } else {
        glDrawArrays(GLPrim(prim), 0, numVerts);
    }
}

void gfx_draw_mesh_shared(const GfxState* shared, const float* lights, unsigned lightsSerial,
                          const float* modelview, int cull, GfxMesh* mesh) {
    static GfxState s;
    (void)lightsSerial;
    s = *shared;
    memcpy(s.modelview, modelview, sizeof(s.modelview));
    s.cull = (uint8_t)cull;
    for (int i = 0; i < 8; i++) {
        memcpy(s.lights[i].pos, lights + i * 6, 6 * sizeof(float)); // pos, dir
    }
    gfx_draw_mesh(&s, mesh);
}

void gfx_draw_mesh(const GfxState* state, GfxMesh* mesh) {
    if (!mesh || mesh->count == 0) {
        return;
    }
    s_statDraws++;
    s_statVerts += mesh->count;
    Apply(state);
    glBindBuffer(GL_ARRAY_BUFFER, mesh->vbo);
    if (mesh->streamPending) {
        int n = mesh->streamPending == 2 ? 6 : 3;
        for (int i = 0; i < mesh->numVerts; i++) {
            memcpy(&mesh->staging[i], mesh->stream + i * n, (size_t)n * sizeof(float)); // pos, nrm
        }
        mesh->streamPending = 0;
        mesh->stagingDirty = 1;
    }
    if (mesh->staging && mesh->stagingDirty) {
        glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)mesh->numVerts * sizeof(GfxVertex), mesh->staging,
                     GL_STREAM_DRAW);
        mesh->stagingDirty = 0;
    }
    SetAttribs();
    if (mesh->indexed) {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->ibo);
        glDrawElements(GLPrim(mesh->prim), mesh->count, GL_UNSIGNED_SHORT, 0);
    } else {
        glDrawArrays(GLPrim(mesh->prim), 0, mesh->count);
    }
}

// --- Frames ------------------------------------------------------------------------------------
static float s_frameExt; // gfx_set_frame_extent

void gfx_begin_frame(void) {
    UpdateOutputRect();
}

float gfx_wide_extent(void) {
    float sx = (float)s_outW / GFX_FRAME_WIDTH;
    float e = sx > 0 ? (s_winW - s_outW) * 0.5f / sx : 0.0f;
    float max = (GFX_FRAME_WIDTH * (16.0f / 9.0f) / (4.0f / 3.0f) - GFX_FRAME_WIDTH) * 0.5f; // 16:9
    return e < 0 ? 0 : e > max ? max : e;
}

void gfx_set_frame_extent(float extent) {
    s_frameExt = extent;
}

void gfx_clear(int colour, int depth, const uint8_t rgba[4], float z) {
    glDisable(GL_SCISSOR_TEST);
    glViewport(0, 0, s_winW, s_winH);
    // Bars outside the picture stay black.
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glDepthMask(GL_TRUE);
    glStencilMask(0xFF);
    glClearColor(0, 0, 0, 1);
    glClearDepth(1.0);
    glClearStencil(0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    glEnable(GL_SCISSOR_TEST);
    int ext = (int)(s_frameExt * s_outW / GFX_FRAME_WIDTH + 0.5f);
    glScissor(s_outX - ext, s_outY, s_outW + 2 * ext, s_outH);
    GLbitfield mask = 0;
    if (colour) {
        glClearColor(rgba[0] / 255.0f, rgba[1] / 255.0f, rgba[2] / 255.0f, rgba[3] / 255.0f);
        mask |= GL_COLOR_BUFFER_BIT;
    }
    if (depth) {
        glClearDepth(z);
        mask |= GL_DEPTH_BUFFER_BIT;
    }
    if (mask) {
        glClear(mask);
    }
}

// Development aid: with PORT_SHOTS=<folder>, a BMP of the window every 2 seconds (shotNNN.bmp).
static void MaybeScreenshot(void) {
    static const char* dir;
    static int checked, count;
    static uint64_t next;
    if (!checked) {
        checked = 1;
        dir = getenv("PORT_SHOTS");
    }
    if (!dir) {
        return;
    }
    uint64_t now = port_time_us();
    if (now < next) {
        return;
    }
    next = now + 2000000;
    int w = s_winW, h = s_winH;
    uint8_t* px = (uint8_t*)malloc((size_t)w * h * 3);
    if (!px) {
        return;
    }
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, w, h, GL_BGR, GL_UNSIGNED_BYTE, px);
    char path[512];
    snprintf(path, sizeof(path), "%s/shot%03d.bmp", dir, count++);
    FILE* f = fopen(path, "wb");
    if (f) {
        int row = (w * 3 + 3) & ~3;
        uint32_t size = 54 + (uint32_t)row * h;
        uint8_t hdr[54] = {'B', 'M'};
        memcpy(hdr + 2, &size, 4);
        hdr[10] = 54;
        hdr[14] = 40;
        memcpy(hdr + 18, &w, 4);
        memcpy(hdr + 22, &h, 4); // bottom-up, as GL reads
        hdr[26] = 1;
        hdr[28] = 24;
        fwrite(hdr, 1, 54, f);
        static const uint8_t pad[3] = {0};
        for (int y = 0; y < h; y++) {
            fwrite(px + (size_t)y * w * 3, 1, (size_t)w * 3, f);
            fwrite(pad, 1, (size_t)(row - w * 3), f);
        }
        fclose(f);
    }
    free(px);
}

void gfx_present(void) {
    if (s_shutDown) {
        return;
    }
    {
        static double traceAt = -1;
        if (traceAt < 0) {
            const char* e = getenv("PORT_TRACE");
            traceAt = e ? (double)port_time_us() + atof(e) * 1e6 : 1e30;
        }
        if (s_traceFrame == 1) {
            s_traceFrame = 2;
        } else if (s_traceFrame == 0 && (double)port_time_us() >= traceAt) {
            s_traceFrame = 1;
            fprintf(stderr, "[trace] frame start\n");
        }
    }
    MaybeScreenshot();
    SDL_GL_SwapWindow(s_window);
}

int gfx_present_yuv420(const uint8_t* yuv, int width, int height) {
    (void)yuv;
    (void)width;
    (void)height;
    return 0; // through the YUY2 framebuffer and gfx_present_xfb
}

// An external framebuffer the game wrote itself (the movie player): 32-bit words, each two
// pixels as Y0 << 24 | U << 16 | Y1 << 8 | V (the GameCube's YUY2 as the game stores it).
// Converted here (BT.601 video range), then scaled into the picture rectangle and presented.
void gfx_present_xfb(const uint32_t* xfb, int width, int height, int strideWords) {
    if (s_shutDown) {
        return;
    }
    static GLuint tex, fbo;
    static uint8_t* rgba;
    static int texW, texH;
    if (!tex || texW != width || texH != height) {
        if (!tex) {
            glGenTextures(1, &tex);
            glGenFramebuffers(1, &fbo);
        }
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, 0);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        free(rgba);
        rgba = (uint8_t*)malloc((size_t)width * height * 4);
        texW = width;
        texH = height;
    }
    for (int y = 0; y < height; y++) {
        const uint32_t* in = xfb + (size_t)y * strideWords;
        uint8_t* out = rgba + (size_t)y * width * 4;
        for (int x = 0; x < width; x += 2) {
            uint32_t w = *in++;
            int ys[2] = {(int)(w >> 24), (int)((w >> 8) & 0xFF)};
            int u = (int)((w >> 16) & 0xFF) - 128, v = (int)(w & 0xFF) - 128;
            for (int k = 0; k < 2; k++) {
                int c = (ys[k] - 16) * 298;
                int r = (c + 409 * v + 128) >> 8;
                int g = (c - 100 * u - 208 * v + 128) >> 8;
                int b = (c + 516 * u + 128) >> 8;
                out[0] = (uint8_t)(r < 0 ? 0 : r > 255 ? 255 : r);
                out[1] = (uint8_t)(g < 0 ? 0 : g > 255 ? 255 : g);
                out[2] = (uint8_t)(b < 0 ? 0 : b > 255 ? 255 : b);
                out[3] = 255;
                out += 4;
            }
        }
    }
    glBindTexture(GL_TEXTURE_2D, tex);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, rgba);

    UpdateOutputRect();
    glDisable(GL_SCISSOR_TEST);
    glViewport(0, 0, s_winW, s_winH);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
    // Row 0 is the top of the picture: blit upside down into GL's bottom-up window.
    glBlitFramebuffer(0, 0, width, height, s_outX, s_outY + s_outH, s_outX + s_outW, s_outY,
                      GL_COLOR_BUFFER_BIT, GL_LINEAR);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    MaybeScreenshot();
    SDL_GL_SwapWindow(s_window);
}
