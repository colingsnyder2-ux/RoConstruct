#include <exception>
#include <new>
#include <string>

namespace G3D { class TextureManager; }

// INFERRED: global selecting the render factory (0 = RenderNew, 1 = Render); name guessed.
extern int g_renderFactoryType; // 0x00942ec4

// RBX::RenderNew::TextureProxy::TextureProxy(TextureManager&, const std::string&, bool)
extern "C" void* __fastcall fn_00551e30(void* self, int unusedEdx, G3D::TextureManager& tm, const std::string& name, bool flag);
// RBX::Render::TextureProxy::TextureProxy(TextureManager&, const std::string&, bool)
extern "C" void* __fastcall fn_00551b30(void* self, int unusedEdx, G3D::TextureManager& tm, const std::string& name, bool flag);

// INFERRED: target is an unnamed TextureProxy factory; returns the new proxy (base pointer).
extern "C" void* fn_00551920(G3D::TextureManager& tm, const std::string& name, bool flag)
{
    if (g_renderFactoryType == 0)
    {
        void* p = ::operator new(0x60);
        return p ? fn_00551e30(p, 0, tm, name, flag) : 0;
    }
    if (g_renderFactoryType == 1)
    {
        void* p = ::operator new(0x54);
        return p ? fn_00551b30(p, 0, tm, name, flag) : 0;
    }
    const char* msg = "Invalid factory type";
    throw std::exception(msg);
}

// INFERRED: opaque forward declarations; the function only forwards the two arguments.
namespace G3D { class TextureManager; }

extern "C" void* fn_006a0920(unsigned int size); // operator new
extern "C" void* __fastcall fn_007ae4b0(void* self, int unusedEdx, G3D::TextureManager& mgr, const std::string& name); // RenderNew::MegaTextureProxy::MegaTextureProxy
extern "C" void* __fastcall fn_007b8fb0(void* self, int unusedEdx, G3D::TextureManager& mgr, const std::string& name); // Render::MegaTextureProxy::MegaTextureProxy

// INFERRED: global render factory type selector at 0x942ec4 (0 = RenderNew, 1 = Render)
extern int g_renderFactoryType;

extern "C" void* fn_00551a30(G3D::TextureManager& mgr, const std::string& name)
{
    if (g_renderFactoryType == 0) {
        void* mem = fn_006a0920(0x64);
        return mem ? fn_007ae4b0(mem, 0, mgr, name) : 0;
    }
    if (g_renderFactoryType == 1) {
        void* mem = fn_006a0920(0x58);
        return mem ? fn_007b8fb0(mem, 0, mgr, name) : 0;
    }
    const char* msg = "Invalid factory type";
    throw std::exception(msg);
}

// INFERRED: the two MSVCR90 imports are called through function-pointer slots
// (0x802878 = type_info::operator==, 0x802864 = std::bad_cast ctor), as in the analog.
extern void (__thiscall *construct_bad_cast)(void *, const char *);
extern bool (__thiscall *type_info_equal)(const void *, const void *);

// INFERRED: the constants in the disassembly are relocated data addresses, so they are
// declared as extern symbols instead of literal integers.
// 0x929614: type_info of the empty any placeholder
extern "C" char g_00929614[];
// 0x92bef8: type_info of the requested type
extern "C" char g_00949c78[];
// 0x80ba2c: vtable of bad_any_cast
extern "C" char g_0080ba2c[];

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

struct Holder
{
    virtual ~Holder();
    virtual const void *type() const;
};

// INFERRED: stands in for boost::bad_any_cast (derived from std::bad_cast)
struct BadCast
{
    unsigned long storage[3];
    BadCast();
    ~BadCast();
};

inline BadCast::BadCast()
{
    construct_bad_cast(this, "bad cast");
    storage[0] = reinterpret_cast<unsigned long>(g_0080ba2c);
}

extern "C" void *__cdecl fn_00597a00(Holder **operand)
{
    if (operand)
    {
        const void *type = *operand
            ? (*operand)->type()
            : static_cast<const void *>(g_00929614);

        if (type_info_equal(type, static_cast<const void *>(g_00949c78)))
        {
            void *result = reinterpret_cast<char *>(*operand) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
}

#include <typeinfo>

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

// INFERRED: no Name header was shown, so RBX::Name is declared locally with only the static declare() the initializer calls.
namespace RBX {
class Name {
public:
    static const Name& declare(const char* name, int index);
};
}

// INFERRED: tag_ldraw_code is a global const RBX::Name& (the mangled name has no namespace).
// The compiler generates its dynamic initializer, which calls declare("ldraw_code", -1)
// and stores the returned reference.
const RBX::Name& tag_ldraw_code = RBX::Name::declare("ldraw_code", -1);


// INFERRED: the global is a reference to a declared Name (stored as a pointer at 0x96ee2c).
const RBX::Name& tag_roblox_code = RBX::Name::declare("roblox_code", -1);


// INFERRED: tag_part is a global reference to the interned Name "part" (stored as a pointer at 0x96ee34).
extern const RBX::Name& tag_part;
const RBX::Name& tag_part = RBX::Name::declare("part", -1);

// INFERRED: the callee at 0x5875e0 takes one stack argument (the instance) and
// returns the signal object. The other four pushed dwords are consumed by
// fn_0042b400, which has ret 0x10.
extern "C" char* __stdcall fn_005875e0(int instance);
extern "C" int __fastcall fn_0042b400(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

// INFERRED: ecx is unused by the target; arg1 is an output/result block that is also returned.
extern "C" int* __fastcall fn_0042b680(void* self, int unusedEdx, int* out, int instance, int a3, int a4)
{
    if (instance != 0)
    {
        char* sig = fn_005875e0(instance);
        fn_0042b400(sig + 0x10, 0, (int)out, (int)&a4, a3, 0);
        return out;
    }
    out[1] = 0;
    out[2] = 0;
    *((char*)out + 0xc) = 0;
    return out;
}
