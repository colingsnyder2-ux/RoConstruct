// INFERRED: no class headers were available, so the object is accessed through raw offsets.
// INFERRED: this is the constructor of Reflection::EnumDesc<DebugSettings::ErrorReporting>.
// INFERRED: the exception-unwind states (the fs:[0] frame) are not reproduced with explicit destructors.

extern "C" int fn_006a0920(int a1);

// EnumDescriptor::EnumDescriptor(const char* name, const type_info& ti)
extern "C" void* __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const void* ti);

// std::_Tree constructor (comparator and allocator by reference)
extern "C" void* __fastcall fn_00446110(void* self, int unusedEdx, void* a, void* b);

// EnumDesc<ErrorReporting>::addPair(value, name)
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);

extern "C" char g_00945270[];  // INFERRED: typeid(DebugSettings::ErrorReporting)
extern "C" char g_0082e2f0[];  // INFERRED: EnumDesc vftable
extern "C" char g_0082e32c[];  // 'ErrorReporting'
extern "C" char g_0082e320[];  // 'DontReport'
extern "C" char g_0082e318[];  // 'Prompt'
extern "C" char g_0082e310[];  // 'Report'

static inline void initListHead(unsigned char* base, int off)
{
    void** member = (void**)(base + off);
    void** node = (void**)fn_006a0920(4);
    if (node)
        *node = member;
    else
        node = 0;
    member[0] = node;
    member[3] = 0;
    member[4] = 0;
    member[5] = 0;
}

extern "C" void* __fastcall fn_00564a60(void* self, int unusedEdx)
{
    unsigned char* p = (unsigned char*)self;
    char tmpA;
    char tmpB;

    fn_0056c590(self, 0, g_0082e32c, g_00945270);
    *(void**)p = (void*)g_0082e2f0;

    fn_00446110(p + 0x30, 0, &tmpB, &tmpA);
    fn_00446110(p + 0x50, 0, &tmpB, &tmpA);

    initListHead(p, 0x70);
    initListHead(p, 0x88);
    initListHead(p, 0xa0);
    initListHead(p, 0xb8);
    initListHead(p, 0xd0);

    fn_0064d530(self, 0, 0, g_0082e320);
    fn_0064d530(self, 0, 1, g_0082e318);
    fn_0064d530(self, 0, 2, g_0082e310);
    return self;
}

// INFERRED: no class headers were available, so this is the EnumDesc<EnviromentalPhysicsThrottle>
// constructor written against raw member offsets and fn_ externs.
// It will not match the original's SEH unwind states, because no destructible members are declared.

extern "C" void* __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const void* typeInfo);
extern "C" void* __fastcall fn_00446110(void* self, int unusedEdx, void* a, void* b);
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);
extern "C" int fn_006a0920(int a1);

extern "C" char g_009452a0[];   // type_info of the enum (INFERRED)
extern "C" char g_0082e2fc[];   // vtable (INFERRED)

static void initList(char* base)
{
    // INFERRED: empty container with a freshly allocated sentinel node
    int* head = (int*)fn_006a0920(4);
    if (head)
        *head = (int)base;
    else
        head = 0;
    *(int**)base = head;
    *(int*)(base + 0xc) = 0;
    *(int*)(base + 0x10) = 0;
    *(int*)(base + 0x14) = 0;
}

extern "C" void* __fastcall fn_00564be0(void* self, int unusedEdx)
{
    char* p = (char*)self;
    char a[4];
    char b[4];

    fn_0056c590(self, 0, "EnviromentalPhysicsThrottle", g_009452a0);
    *(void**)p = (void*)g_0082e2fc;
    fn_00446110(p + 0x30, 0, b, a);
    fn_00446110(p + 0x50, 0, b, a);
    initList(p + 0x70);
    initList(p + 0x88);
    initList(p + 0xa0);
    initList(p + 0xb8);
    initList(p + 0xd0);

    fn_0064d530(self, 0, 0, "DefaultAuto");
    fn_0064d530(self, 0, 1, "Disabled");
    fn_0064d530(self, 0, 2, "Random");
    fn_0064d530(self, 0, 3, "Always");
    return self;
}

// INFERRED: layout of the static; only the vtable slot and the deleted pointer matter.
struct FakeProp {
    void* vtbl;
    char pad[0x14];
    void* owned;
};

extern FakeProp g_prop_SkyRt;
extern char g_vtbl_80b730[];

// INFERRED: stands in for the compiler-generated atexit destructor.
extern "C" void fn_007fcc90()
{
    if (g_prop_SkyRt.owned)
        operator delete(g_prop_SkyRt.owned);
    g_prop_SkyRt.vtbl = g_vtbl_80b730;
}

#include <stddef.h>

// INFERRED: String stands in for the 28-byte std::string; its destructor is the
// MSVCP90 import called through the pointer at 0x802468.
struct String;
typedef void (__thiscall *DestroyStringFunction)(String *);
extern DestroyStringFunction destroyString;

struct String
{
    char storage[28];
    ~String();
};

inline String::~String()
{
    destroyString(this);
}

namespace RBX {
namespace LDraw2Lua {
    // INFERRED: parameter is const char* (the callee is passed a string literal).
    String resolveMapPath(const char *);
}
}

// INFERRED: argument types chosen from the call sites (context, path string, flag).
extern "C" void *fn_00551920(void *a1, const String &a2, bool a3);
extern "C" void *fn_00551a30(void *a1, const String &a2);

struct Reference;

namespace G3D {
    class Texture;
    template <class T>
    class ReferenceCountedPointer
    {
    private:
        T *m_pointer;
        void setPointer(T *x);
        friend struct ::Reference;
    };
}

struct Reference
{
    G3D::ReferenceCountedPointer<G3D::Texture> ptr;
    Reference() { ptr.m_pointer = 0; }
    ~Reference();
    void operator=(void *p)
    {
        ptr.setPointer(static_cast<G3D::Texture *>(p));
    }
};

struct Material
{
    Reference strip;
    Reference surfaces;
    Reference john;
    Reference extra;

    __forceinline Material(void *context)
    {
        surfaces = fn_00551920(
            context, RBX::LDraw2Lua::resolveMapPath("textures\\surfaces.png"), true);
        john = fn_00551920(
            context, RBX::LDraw2Lua::resolveMapPath("textures\\JohnTex.png"), false);
        strip = fn_00551a30(
            context, RBX::LDraw2Lua::resolveMapPath("textures\\SurfacesStrip.png"));
    }
};

extern "C" Material * __fastcall fn_004f0920(Material *self, int unusedEdx, void *context)
{
    // INFERRED: explicit constructor call (MSVC extension) reproduces the in-place ctor body.
    self->Material::Material(context);
    return self;
}

extern "C" char g_00975f68[];
// INFERRED: class layout unknown; value at +0x16c, tail-calls fn_0040db00 with property ptr 0x975f68.
struct Local_00598710 {
    char padding[0x16c];
    float value;
};

extern "C" void __fastcall fn_0040db00(Local_00598710* self, int unusedEdx, const void* property);

extern "C" void __fastcall fn_00598710(Local_00598710* self, int unusedEdx, float v)
{
    if (v != self->value && v > 0.0f) {
        self->value = v;
        fn_0040db00(self, unusedEdx, (const void*)(unsigned)g_00975f68);
    }
}

extern "C" char g_0040db00[];
extern "C" char g_00975f4c[];

struct Local_00598750 {
    char padding[0x170]; // INFERRED: class header not available, only the 0x170 offset is known
    float value;
    void changed(const void*); // INFERRED: (unsigned)g_0040db00 is a __thiscall member (tail call, no edx setup)
};

extern "C" void __fastcall fn_00598750(Local_00598750* self, int unusedEdx, float v)
{
    if (v != self->value && v > 0.0f) {
        self->value = v;
        self->changed(reinterpret_cast<const void*>(g_00975f4c));
    }
}
