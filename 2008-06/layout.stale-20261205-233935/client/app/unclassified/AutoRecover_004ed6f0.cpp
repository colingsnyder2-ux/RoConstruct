// =============================================================================
// AutoRecover_004ed6f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004ed6f0.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: layouts below are guesses from the disassembly. This draft is not byte-matched.
// INFERRED: singleton at 0x972734 built by call_once(0x4d98d0, flag 0x97274c).
// INFERRED: the singleton holds a hash table of nodes and two std::map members. Each node has a

struct RefCounted {
    virtual void* destroyNode() = 0;
    virtual void destroy(int del) = 0;
};

struct GuidRegistryMutex {
    void lock();
    void unlock();
};

namespace boost { void call_once(void (*fn)(), long& flag); }

extern "C" void fn_004d98d0();
extern long g_guidOnceFlag;      // 0x97274c
extern char* g_guidRegistry;     // 0x972734
extern "C" int __fastcall fn_004e6cf0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004e6c90(void* self, int unusedEdx, int a1, int a2);

extern "C" void fn_004ed6f0()
{
    boost::call_once(fn_004d98d0, g_guidOnceFlag);
    char* reg = g_guidRegistry;
    GuidRegistryMutex* m = (GuidRegistryMutex*)(reg + 0x10);
    m->lock();

    // INFERRED: outer iteration over the buckets at reg+8, count at reg+0xc;
    // per node the inner slots are released via fn_004e6cf0/fn_004e6c90 helpers.
    int count = *(int*)(reg + 0xc);
    void** buckets = *(void***)(reg + 8);
    for (int i = 0; i < count; ++i) {
        char* node = (char*)buckets[i];
        if (!node)
            continue;
        int zero = 0;
        fn_004e6cf0(node + 8, 0, (int)&zero, 0);
    }
    fn_004e6c90(reg, 0, 0, 0);

    m->unlock();
}
