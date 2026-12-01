// =============================================================================
// AutoRecover_0059d390.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0059d390.cpp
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

// INFERRED: every callee is declared as extern "C" fn_<addr>, following the roles in the analog.
// INFERRED: the target is a constructor-like function taking 9 dwords: name, attributes,
//           two 3-dword Triples and flags.
// INFERRED: fn_0059a820 is declared cdecl with a hidden return pointer. The disassembly
//           shows the caller cleaning up 0x1c bytes after the call and no real ecx argument.

struct Triple {
    unsigned long x, y, z;
};

extern "C" void __cdecl fn_00557330(void (__cdecl *)(), long *);   // boost::call_once
extern "C" void __cdecl fn_0059c7e0();                             // call_once init function
extern "C" void *__cdecl fn_0059c780();                            // descriptor getter
extern "C" void *__cdecl fn_0059c7f0();                            // base descriptor getter
extern "C" void __cdecl fn_006a067a(void *);                       // operator delete

// INFERRED: once_flag global used by call_once
extern "C" long g_00976644;
// INFERRED: vtable of the derived property descriptor class
extern "C" void *g_008330cc[];

struct Owner {
    void *p;
    explicit Owner(void *v) : p(v) {}
    Owner(Owner &o) : p(o.release()) {}
    ~Owner() { if (p) fn_006a067a(p); }
    void *release() { void *v = p; p = 0; return v; }
};

// INFERRED: make_property returns Owner through a hidden pointer.
extern "C" Owner __cdecl fn_0059a820(Triple, Triple);

struct S;

extern "C" void __fastcall fn_0056c650(S *self, int unusedEdx, void *baseDesc, void *value,
                                       void *name, unsigned long attributes,
                                       unsigned long flags);

struct S {
    void *vtable;
    char padding[20];
    void *descriptor;
    Owner property;
    void *classDescriptor;
};

static __forceinline void *registered_descriptor()
{
    fn_00557330(fn_0059c7e0, &g_00976644);
    return fn_0059c780();
}

extern "C" S *__fastcall fn_0059d390(S *self, int unusedEdx, void *name,
                                     unsigned long attributes,
                                     unsigned long f0, unsigned long f1, unsigned long f2,
                                     unsigned long s0, unsigned long s1, unsigned long s2,
                                     unsigned long flags)
{
    Triple first;
    first.x = f0; first.y = f1; first.z = f2;
    Triple second;
    second.x = s0; second.y = s1; second.z = s2;

    void *value = registered_descriptor();
    void *baseDescriptor = fn_0059c7f0();
    fn_0056c650(self, 0, baseDescriptor, value, name, attributes, flags);
    self->descriptor = value;
    self->vtable = reinterpret_cast<void *>(g_008330cc);
    self->property.p = fn_0059a820(first, second).release();
    self->classDescriptor = registered_descriptor();
    return self;
}
