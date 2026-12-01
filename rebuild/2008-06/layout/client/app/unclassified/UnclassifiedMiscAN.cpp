// INFERRED: class unknown; object has an int field at +4 used as count/index.
struct Obj54c000 { int f0; int f4; };

extern "C" int __fastcall fn_0054d6e0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_0054d910(void* self, int unusedEdx);

extern "C" void __fastcall fn_0054c000(Obj54c000* self, int unusedEdx)
{
    fn_0054d6e0(self, 0, self->f4 + 1, 0);
    fn_0054d910(self, 0);
}

// INFERRED: the object's first dword is a pointer to an array of 0x18-byte elements,
// and the function returns the address of element [index].
// The two never-taken self-loops (xor/jne) in the disassembly have no source-level
// equivalent that survives /O2, so they are not reproduced.
struct Elem24 {
    char data[0x18];
};

struct Elem24Array {
    Elem24* items;
};

extern "C" Elem24* __fastcall fn_0054c030(Elem24Array* self, int unusedEdx, int index)
{
    return self->items + index;
}

// INFERRED: class unknown; getter returns byte at offset 0x60.
struct Obj60 {
    char pad[0x60];
    unsigned char value;
};

extern "C" unsigned char __fastcall fn_00552690(Obj60* self, int unusedEdx)
{
    return self->value;
}

// INFERRED: unknown class; the function returns the byte at offset 0x61 of this.
struct Fn_005526b0_Obj {
    char pad[0x61];
    unsigned char value;
};

extern "C" unsigned char __fastcall fn_005526b0(Fn_005526b0_Obj* self, int unusedEdx)
{
    return self->value;
}

// INFERRED: wrapper calling G3D::Array<const void*>::resize(0) (clear without dealloc); ABI from disassembly.
extern "C" void __fastcall fn_00503100(void* self, int unusedEdx, int newSize);
extern "C" void __fastcall fn_005527b0(void* self, int unusedEdx);

extern "C" void __fastcall fn_005527b0(void* self, int unusedEdx)
{
    fn_00503100(self, 0, 0);
}

// INFERRED: no class header was provided, so a minimal G3D::Array<T> declaration is used.
// It exists only so the call mangles to ?resize@?$Array@PBX@G3D@@QAEXH@Z.
// The real definition lives elsewhere in the binary.
namespace G3D {
    template <class T>
    class Array {
    public:
        void resize(int n);
    private:
        // INFERRED: layout is irrelevant here; the function only forwards to resize(0).
        int m_dummy;
    };
}

// INFERRED: the function is unnamed, so it is exported under the fn_<addr> convention.
// It behaves like Array<const void*>::clear(), i.e. resize(0).
extern "C" void __fastcall fn_005527d0(G3D::Array<const void*>* self, int unusedEdx)
{
    self->resize(0);
}

// INFERRED: the second stack argument is used both as a RakNet::BitStream (GetWriteOffset)
// and as a DataStructures::List<RegisteredCommand> (Size). This is probably COMDAT-folded
// code, so the argument is treated as an opaque pointer.
extern "C" int __fastcall fn_0071f210(void* self, int unusedEdx);   // BitStream::GetWriteOffset
extern "C" unsigned int __fastcall fn_00442cd0(void* self, int unusedEdx); // List<RegisteredCommand>::Size
extern "C" int __fastcall fn_00552860(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" int __fastcall fn_00552830(void* self, int unusedEdx, int arg1, void* arg2)
{
    int writeOffset = fn_0071f210(arg2, 0);
    unsigned int size = fn_00442cd0(arg2, 0);
    return fn_00552860(self, 0, arg1, (int)size, writeOffset);
}

struct Obj552f10 { int pad; };
// INFERRED: local temp is ~0x28 bytes (ebp-0x38 .. ebp-0x10); layout unknown
struct Tmp552f10 { int v[10]; };

extern "C" int __fastcall fn_0054e310(void* self, int unusedEdx);
extern "C" int __fastcall fn_0054da40(void* self, int unusedEdx);
extern "C" int __fastcall fn_00552fa0(void* self, int unusedEdx);
extern "C" int __fastcall fn_00552ff0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_00547020(void* self, int unusedEdx);

extern "C" Obj552f10* __fastcall fn_00552f10(Obj552f10* self, int unusedEdx, int arg1)
{
    // INFERRED: by-value temp passed via stack slot, built by XMin call
    Tmp552f10 tmp;
    fn_0054e310(self, 0);
    fn_0054da40(self, 0);
    int r = fn_00552fa0(&tmp, 0);
    fn_00552ff0(self, 0, arg1, r);
    fn_00547020(&tmp, 0);
    return self;
}
