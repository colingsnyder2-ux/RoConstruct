#include <typeinfo>

// INFERRED: boost::function-style functor manager for an 8-byte small functor.
// Op 0 = clone, 1 = no-op (trivial destroy), 3 = get type, other = check type.
// Original typeinfo lives at 0x941918; the real functor type is unknown.
struct Functor8 {
    void* a;
    void* b;
};

extern "C" void fn_004e7220(const Functor8* in, void* out, int op)
{
    switch (op) {
    case 3:
        *(const std::type_info**)out = &typeid(Functor8);
        return;
    case 0:
        if (out)
            *(Functor8*)out = *in;
        return;
    case 1:
        return;
    default: {
        const std::type_info*& req = *(const std::type_info**)out;
        req = (*req == typeid(Functor8)) ? (const std::type_info*)in : 0;
        return;
    }
    }
}

// INFERRED: this is a boost::function functor manager for an 8-byte functor stored in the buffer.
// Op codes: 0 = clone, 1 = destroy, 2 = check type, 3 = get type.
// 0x009419d8 is the type_info of the stored functor type.
extern "C" const std::type_info g_typeinfo_009419d8;

struct FunctionBuffer {
    union {
        struct {
            void* a;
            void* b;
        } words;
        const std::type_info* type;
        void* obj_ptr;
    };
};

extern "C" void fn_004e7280(const FunctionBuffer* in, FunctionBuffer* out, int op)
{
    if (op == 3) {
        out->type = &g_typeinfo_009419d8;
        return;
    }
    if (op == 0) {
        if (out) {
            out->words.a = in->words.a;
            out->words.b = in->words.b;
        }
        return;
    }
    if (op == 1)
        return;
    // check_functor_type
    if (*out->type == g_typeinfo_009419d8)
        out->obj_ptr = (void*)in;
    else
        out->obj_ptr = 0;
}

// INFERRED: this is a boost::function functor manager for an 8-byte functor stored in-place.
// The functor type's typeinfo is at 0x941a90 in the original.
struct Fn004e72e0Functor {
    int a;
    int b;
};

// INFERRED: op 0 = clone, 1 = destroy (nothing to do), 2 = check type, 3 = get type
extern "C" void fn_004e72e0(const void* in, void* out, int op)
{
    if (op == 3) {
        *(const std::type_info**)out = &typeid(Fn004e72e0Functor);
        return;
    }
    if (op == 0) {
        if (out) {
            const int* src = (const int*)in;
            int* dst = (int*)out;
            dst[0] = src[0];
            dst[1] = src[1];
        }
        return;
    }
    if (op == 1)
        return;

    const std::type_info* ti = *(const std::type_info**)out;
    *(const void**)out = (*ti == typeid(Fn004e72e0Functor)) ? in : 0;
}


// INFERRED: boost::function-style manager. op 0 = clone, 1 = destroy, 2 = check type, 3 = get type.
extern "C" void fn_004e7340(Functor8* in, void* out, int op)
{
    if (op == 3) {
        *(const std::type_info**)out = &typeid(Functor8);
        return;
    }
    if (op == 0) {
        Functor8* dst = (Functor8*)out;
        if (dst) {
            dst->a = in->a;
            dst->b = in->b;
        }
        return;
    }
    if (op == 1)
        return;
    const std::type_info** slot = (const std::type_info**)out;
    *slot = (**slot == typeid(Functor8)) ? (const std::type_info*)in : 0;
}

#include <string>

// INFERRED: minimal local layouts; no class header was available for this unit.
struct TexRef { void* p; };

struct TexObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(...);
};

struct Part;
struct Decal;

struct DecalView {
    char pad[0xbc];
    Part* part;
    TexRef tex;
    bool pending;
    char pad2[3];
    char* obj;
    char pad3[4];
    Decal* decal;
};

extern "C" {
    extern const float g_00942904, g_00942908, g_0094290c, g_009326f8;
    void* __fastcall fn_004e5bb0(Decal* self, int unusedEdx, std::string* out);
    void* fn_00465210(Part* p);
    void __fastcall fn_00598fa0(TexRef* self, int unusedEdx, void* p);
    void* fn_00551730();
    int __fastcall fn_00562670(void* self, int unusedEdx, int a1, int a2, int a3);
    int __fastcall fn_00551920(void* self, int unusedEdx, int a1, int a2, int a3);

    TexRef* __fastcall fn_004ec070(DecalView* self, int unusedEdx, TexRef* out)
    {
        if (self->pending) {
            std::string s;
            int status = 0;
            bool ok;
            {
                std::string tid;
                void* t = fn_004e5bb0(self->decal, 0, &tid);
                void* cp = fn_00465210(self->part);
                fn_00562670(cp, 0, (int)t, (int)&status, (int)&s);
                ok = (status == 1);
            }
            if (ok) {
                fn_00598fa0(&self->tex, 0, fn_00551730());
                int a = *(int*)(*(char**)&self->obj + 0xc);
                TexObj* newTex = (TexObj*)(void*)fn_00551920(&s, 0, a, (int)&s, 1);
                TexObj* cur = (TexObj*)self->tex.p;
                float back = 1.0f - *(float*)((char*)self->part + 0x328);
                TexRef r;
                r.p = 0;
                fn_00598fa0(&r, 0, newTex);
                char* d = (char*)self->decal;
                cur->v3(r, g_00942904, g_00942908, g_0094290c,
                        *(float*)(d + 0x164), *(float*)(d + 0x168), 0.0f, back);
                newTex->v3(g_009326f8);
                self->pending = false;
            }
        }
        out->p = 0;
        fn_00598fa0(out, 0, self->tex.p);
        return out;
    }
}

// INFERRED: no header was available, so RBX::Name is declared minimally here.
// Only the static declare(const char*, int) member is needed for this initializer.
namespace RBX {
class Name {
public:
    static const Name& declare(const char* name, int index);
};
}

// INFERRED: the global is a const reference to a Name, which gives the dynamic initializer
// ??__Etag_schema_version@@YAXXZ. It stores the pointer returned by declare into 0x96ee1c.
const RBX::Name& tag_schema_version = RBX::Name::declare("schema_version", -1);


// INFERRED: the global is a reference, so the initializer stores the returned pointer.
static const RBX::Name& tag_color_map = RBX::Name::declare("color_map", -1);


// INFERRED: the global is a reference to a Name; the initializer stores the address returned by declare("color", -1).
const RBX::Name& tag_color = RBX::Name::declare("color", -1);


// INFERRED: tag_ldraw_code is a global const RBX::Name& (the mangled name has no namespace).
// The compiler generates its dynamic initializer, which calls declare("ldraw_code", -1)
// and stores the returned reference.
const RBX::Name& tag_ldraw_code = RBX::Name::declare("ldraw_code", -1);
