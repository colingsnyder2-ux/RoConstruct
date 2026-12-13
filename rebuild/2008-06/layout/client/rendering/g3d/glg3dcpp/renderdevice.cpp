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

// INFERRED: class layout unknown; only touched fields declared via offsets.
struct GLState {
    char pad0[0x70];
    int counterA;          // 0x70
    char pad1[0x04];
    int counterB;          // 0x78
    char pad2[0x45c - 0x7c];
    float color[3];        // 0x45c..0x464
};

// INFERRED: global GL material cache (ambient-ish vec4) at 0x96f024
extern float g_materialCache[4];

extern "C" void __stdcall glMaterialfv(unsigned int face, unsigned int pname, const float* params);

extern "C" void __fastcall fn_00476a70(GLState* self, int unusedEdx, const float* v)
{
    self->counterB++;
    if (v[0] != self->color[0] || v[1] != self->color[1] || v[2] != self->color[2]) {
        self->color[0] = v[0];
        self->color[1] = v[1];
        self->color[2] = v[2];
        g_materialCache[0] = v[0];
        g_materialCache[1] = v[1];
        g_materialCache[2] = v[2];
        g_materialCache[3] = 1.0f;
        glMaterialfv(0x408, 0x1202, g_materialCache);
        self->counterA++;
    }
}

// 0079a850: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/JointInstance.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sMotor>();
