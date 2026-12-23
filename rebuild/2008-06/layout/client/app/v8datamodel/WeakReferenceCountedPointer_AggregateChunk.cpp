// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <stddef.h>
#include <typeinfo>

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

namespace RBX {
class Name {
public:
    static const Name& declare(const char* name, int index);
};
}

// INFERRED: global at 0x976038 holds a pointer to a declared Name; string literal at 0x94a240
extern const char g_0094a240[];
extern const RBX::Name* g_00976038;

extern "C" void fn_007f42d0()
{
    g_00976038 = &RBX::Name::declare(g_0094a240, 1000);
}

// INFERRED: global at 0x976144 holds the address of the declared Name
extern const RBX::Name* g_00976144;

extern "C" void fn_007f42f0()
{
    g_00976144 = &RBX::Name::declare("CFrame", 1001);
}

// INFERRED: 8-byte small functor payload, copied by value for op 0 (boost::function-style manager)
struct Functor { int a; int b; };

extern "C" void fn_004e7160(const Functor* in, void* out, int op)
{
    if (op == 3) {
        *(const std::type_info**)out = &typeid(Functor);
    } else if (op == 0) {
        if (out)
            *(Functor*)out = *in;
    } else if (op != 1) {
        const std::type_info** p = (const std::type_info**)out;
        *p = (*(const std::type_info*)*p == typeid(Functor)) ? (const std::type_info*)in : 0;
    }
}

// INFERRED: this looks like a boost::function-style functor manager for a small
// 8-byte functor stored in-place in the function buffer.
// op 0 = clone, 1 = destroy (no-op), 3 = get_type, anything else = check_type.
struct FunctorBuf8 {
    int a;
    int b;
};

union FunctionBuffer {
    void* obj_ptr;
    const std::type_info* type;
    int data[2];
};

extern "C" void fn_004e71c0(const FunctionBuffer* in, FunctionBuffer* out, int op)
{
    if (op == 3) {
        out->type = &typeid(FunctorBuf8);
        return;
    }
    if (op == 0) {
        if (out) {
            out->data[0] = in->data[0];
            out->data[1] = in->data[1];
        }
        return;
    }
    if (op == 1)
        return;
    // check_type
    if (*out->type == typeid(FunctorBuf8))
        out->obj_ptr = const_cast<FunctionBuffer*>(in);
    else
        out->obj_ptr = 0;
}
