// =============================================================================
// AutoRecover_005cfc30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005cfc30.cpp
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

// INFERRED: 0x802890 is the import slot for MSVCR90!_invalid_parameter_noinfo,
// modelled as a function pointer variable, as in the byte-exact analog.
extern "C" void (__cdecl *g_00802890)();

// INFERRED: the two type descriptors passed to ___RTDynamicCast (source and target types).
extern "C" char g_0092907c;
extern "C" char g_00951950;

// ___RTDynamicCast
extern "C" void* __cdecl fn_006a17c6(void*, long, const void*, const void*, int);

struct Container;

struct Proxy {
    Container* container;
};

struct Container {
    Proxy* proxy;
    unsigned char padding[8];
    unsigned char* first;
    unsigned char* last;
};

struct Service {
    unsigned char padding[0x108];
    Container* items;
};

extern "C" void* __fastcall fn_005cfc30(Service* self, int unusedEdx)
{
    Container* c = self->items;
    if (c) {
        unsigned char* finish = c->last;
        void (__cdecl *report)() = g_00802890;

        if (c->first > finish)
            report();
        Proxy* finishOwner = c->proxy;

        c = self->items;
        unsigned char* current = c->first;
        if (current > c->last)
            report();
        Proxy* owner = c->proxy;

        for (;;) {
            if (!owner || owner != finishOwner)
                report();

            if (current == finish)
                break;

            if (!owner)
                report();
            Container* range = owner ? owner->container : 0;
            if (current >= range->last)
                report();

            void* result = fn_006a17c6(
                *reinterpret_cast<void**>(current), 0,
                &g_0092907c,
                &g_00951950, 0);
            if (result)
                return result;

            if (!owner)
                report();
            range = owner ? owner->container : 0;
            if (current >= range->last)
                report();

            current += 8;
        }
    }
    return 0;
}
