// =============================================================================
// RbxogreMisc.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/RbxogreMisc.cpp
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

// INFERRED: object with two heap pointers at +4 and +8; +4 holds an Ogre
// object with a TexturePtr member at +0x20c. Layout from disassembly only.
struct Obj670710 {
    int pad0;
    char* owned;     // +4, object with TexturePtr at +0x20c
    void* buffer;    // +8
};

// TexturePtr destructor, imported from rgmain (thiscall, ecx = this)
extern "C" void __fastcall fn_00804c8c_TexturePtrDtor(void* self, int unusedEdx);

extern "C" void __fastcall fn_00670710(Obj670710* self, int unusedEdx)
{
    char* p = self->owned;
    if (p) {
        fn_00804c8c_TexturePtrDtor(p + 0x20c, 0);
        operator delete(p);
    }
    operator delete(self->buffer);
}

// INFERRED: element is an 8-byte pair whose second dword is a float sort key.
struct HeapElem {
    int   first;
    float key;
};

// INFERRED: the disassembly shows a plain cdecl call with 5 stack args
// (base, hole, top, value by value as 2 dwords), caller pops 0x14.
// This is the push_heap step.
extern "C" void fn_0067c640(HeapElem* base, int hole, int top, HeapElem value);

// INFERRED: std::__adjust_heap on 8-byte elements, compared by the float key.
extern "C" void fn_0067c780(HeapElem* first, int holeIndex, int len, HeapElem value)
{
    int topIndex = holeIndex;
    int child = 2 * holeIndex + 2;
    while (child < len) {
        // INFERRED: comparator written as greater-than on [child-1] vs [child]
        if (first[child - 1].key > first[child].key)
            --child;
        first[holeIndex] = first[child];
        holeIndex = child;
        child = 2 * (child + 1);
    }
    if (child == len) {
        first[holeIndex] = first[len - 1];
        holeIndex = len - 1;
    }
    fn_0067c640(first, holeIndex, topIndex, value);
}

// INFERRED: layout from the disassembly only; field names are guesses.
struct Vec4f { float x, y, z, w; };

struct Func685e30Obj {
    int   f0;
    char  b4;
    int   f8;
    int   fC;
    Vec4f v;
    float p0, p1, p2;
};

// INFERRED: float constant at 0x0081c3b8, name is a guess.
extern "C" float g_float_0081c3b8;

extern "C" void __fastcall fn_00685e30(Func685e30Obj* self, int unusedEdx)
{
    self->v.x = 1.0f; self->v.y = 1.0f; self->v.z = 1.0f; self->v.w = 1.0f;
    self->f0 = 0;
    self->b4 = 0;
    self->f8 = 0;
    Vec4f t = { g_float_0081c3b8, g_float_0081c3b8, g_float_0081c3b8, g_float_0081c3b8 };
    self->v = t;
    self->fC = 2;
    self->p0 = 0.0f;
    self->p1 = 0.0f;
    self->p2 = 0.0f;
}

// INFERRED: the owning class is unknown, so the object is accessed through raw
// byte offsets, and the virtual calls go through the vtable by offset.
namespace Ogre {
class Viewport {
public:
    __declspec(dllimport) bool getShadowsEnabled() const;
};
}

typedef bool (__fastcall *VBoolFn)(void* self, int unusedEdx);

struct ArgObj2 {
    virtual void v00() {}
};

static inline bool callVirt(void* obj, unsigned byteOffset)
{
    void** vtbl = *(void***)obj;
    VBoolFn fn = (VBoolFn)vtbl[byteOffset / 4];
    return fn(obj, 0);
}

// INFERRED: arg1 is a struct with a 16-bit count at +4; arg2 is an object with a virtual at vtable+0x30.
extern "C" bool __fastcall fn_0068bfe0(void* self, int unusedEdx, void* arg1, void* arg2)
{
    char* p = (char*)self;

    if (*(unsigned char*)(p + 0x8b82) == 0) {
        Ogre::Viewport* vp = *(Ogre::Viewport**)(p + 0xbc);
        if (vp->getShadowsEnabled()) {
            if (callVirt(self, 0x2ec)) {
                if (*(int*)(p + 0x8a54) == 2) {
                    if (callVirt(arg2, 0x30)) {
                        if (*(unsigned char*)(p + 0x8af8) == 0)
                            return false;
                    }
                }
                bool cond = false;
                if (callVirt(self, 0x2f0) && *(int*)(p + 0x8a54) == 2)
                    cond = true;
                else if (*(int*)(p + 0x8a54) == 1)
                    cond = true;
                else if (*(unsigned char*)(p + 0x8b81) != 0)
                    cond = true;
                if (cond) {
                    if (*(unsigned short*)((char*)arg1 + 4) != 0)
                        return false;
                }
            }
        }
    }
    return true;
}

// INFERRED: owner class unknown (no header excerpt); file-local layout places the stored field at +0x274.
struct Func0067c510Self {
    char pad[0x274];
    int value;
};

extern "C" void __fastcall fn_0067c510(Func0067c510Self* self, int unusedEdx, int arg)
{
    self->value = arg;
}
