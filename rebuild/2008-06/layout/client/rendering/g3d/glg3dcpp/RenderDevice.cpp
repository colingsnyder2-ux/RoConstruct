// =============================================================================
// RenderDevice.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/RenderDevice.cpp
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

// INFERRED: the disassembly reads [ebp+8] and [ebp+0xc], so this is a cdecl
// function taking two stack arguments (an object and a RenderDevice*),
// even though the task header says 0 stack dwords.
// INFERRED: all types below are file-local stand-ins, since no headers were shown.
struct RenderDeviceOpaque;
struct IndexHolder;

// DataStructures::List<RegisteredCommand>::Size (thiscall, ecx = list), 0x00442cd0
extern "C" unsigned int __fastcall fn_00442cd0(void* list, int unusedEdx);

// G3D::RenderDevice::sendIndices<int>(Primitive, const Array<int>&) (thiscall), 0x005029c0
extern "C" void __fastcall fn_005029c0(RenderDeviceOpaque* rd, int unusedEdx, int primitive, void* indexArray);

// INFERRED: global byte flag at 0x009738a1 (a skip/disable flag)
extern "C" unsigned char g_flag_009738a1;

extern "C" void fn_00548fe0(IndexHolder* self, RenderDeviceOpaque* rd)
{
    if (g_flag_009738a1)
        return;
    if (!self)
        return;

    char* base = reinterpret_cast<char*>(self);
    int count = (int)fn_00442cd0(base + 0xc, 0);
    if (count > 0) {
        fn_005029c0(rd, 0, *reinterpret_cast<int*>(base + 0x18), base + 0xc);
    }
}

// INFERRED: thiscall thunk; loads the member at +4 into ecx and tail-calls 0x00478450.
// INFERRED: the callee takes no stack arguments and the return type is int.
extern "C" int __fastcall fn_00478450(void* self, int unusedEdx);

struct Fn006764a0Obj {
    void* unknown0;
    void* inner; // +4
};

extern "C" int __fastcall fn_006764a0(Fn006764a0Obj* self, int unusedEdx)
{
    return fn_00478450(self->inner, unusedEdx);
}

// INFERRED: class unknown; getter returns dword at +0x7c
struct Fn004781b0Obj {
    char pad[0x7c];
    int value;
};

extern "C" int __fastcall fn_004781b0(Fn004781b0Obj* self, int unusedEdx)
{
    return self->value;
}

// INFERRED: unknown class; the function is a plain getter for the dword at offset 0x74.
struct Fn_004781d0_Class {
    char pad[0x74];
    int value;
};

extern "C" int __fastcall fn_004781d0(Fn_004781d0_Class* self, int unusedEdx)
{
    return self->value;
}

// INFERRED: unnamed getter of the dword at offset 0x78; class unknown, use opaque struct.
struct Fn004781e0Self {
    char pad[0x78];
    int value;
};

extern "C" int __fastcall fn_004781e0(Fn004781e0Self* self, int unusedEdx)
{
    return self->value;
}
