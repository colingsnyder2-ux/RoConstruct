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

#include <typeinfo>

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
