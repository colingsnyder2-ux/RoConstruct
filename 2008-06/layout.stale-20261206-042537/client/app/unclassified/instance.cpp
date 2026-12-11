// =============================================================================
// AutoRecover_0045b790.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0045b790.cpp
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

#pragma optimize("y", off)

void* __cdecl operator new(unsigned int);

// INFERRED: control block vtable at 0x819854, from `mov [eax], 0x819854`
extern void* g_00819854[];

// INFERRED: file-local types; real names unknown
struct Local_0045b790_Deleter {
    void operator()(void*) const;
};

struct Local_0045b790_Control {
    void** vtable;
    int strong;
    int weak;
    void* object;
    Local_0045b790_Deleter deleter;

    Local_0045b790_Control(void*, const Local_0045b790_Deleter&);
};

inline Local_0045b790_Control::Local_0045b790_Control(void* p, const Local_0045b790_Deleter& d)
    : strong(1), weak(1), deleter(d)
{
    vtable = g_00819854;
    object = p;
}

struct Local_0045b790_Holder {
    Local_0045b790_Control* control;
};

extern "C" Local_0045b790_Holder* __fastcall fn_0045b790(Local_0045b790_Holder* self, int unusedEdx, void* p, Local_0045b790_Deleter d)
{
    self->control = 0;
    try {
        self->control = new Local_0045b790_Control(p, d);
    }
    catch (...) {
        d(p);
        throw;
    }
    return self;
}
