#ifndef SCROOBY_FEALLOCATESMEMORY_H
#define SCROOBY_FEALLOCATESMEMORY_H

// FeAllocatesMemory: empty mix-in giving the Scrooby classes their own heap-tracking
// operator new/delete (virtual base of FeEntity and FeParent). The out-of-line allocators live in
// the provisional unit game/AsyncFileLoader.cpp (0x8011DE4C..). Created by the FeEntity worker
// because every Fe* header needs it; the owner of 0x8011DE4C may take it over.

typedef unsigned long size_t;

extern "C" void fn_8011DE4C(void* p);                       // FeAllocatesMemory::operator delete
extern "C" void* fn_8011DE6C(int heap, unsigned int size);   // allocate size bytes, counted on heap
extern "C" void* fn_8011DEAC(size_t size);                  // FeAllocatesMemory::operator new
extern "C" void* fn_8011DEE0(size_t size, int heap);        // FeAllocatesMemory::operator new(heap)
extern "C" int lbl_802A4D4C;                                // current Scrooby allocation heap

class FeAllocatesMemory {
public:
    // Out of line (fn_8011DEAC): with an inline wrapper the null check after `new` differs.
    static void* operator new(size_t size); // 0x8011DEAC
#ifdef FEALLOCATESMEMORY_OUT_OF_LINE_NEW
    // The real declaration (0x8011DEE0, symbol still fn_8011DEE0): define the macro before
    // including this header to call it by its real name (game/XMLNode.cpp does).
    static void* operator new(size_t size, int heap);
#else
    static void* operator new(size_t size, int heap) { return fn_8011DEE0(size, heap); }
#endif
    static void operator delete(void* p) { fn_8011DE4C(p); }
};

#endif
