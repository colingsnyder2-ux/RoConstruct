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

// INFERRED: layout stand-ins for RBX::Reflection::BoundProp<TextureId,1>.
// The object has a vptr at +0 (reset to the base vtable 0x80b730 by the base
// destructor) and a heap pointer owned by a member at +0x18 that is deleted first.

namespace RBX {

class TextureId;

namespace Reflection {

// INFERRED: polymorphic base whose (empty) destructor resets the vptr last.
class PropertyDescriptorBase {
public:
    virtual void describe() {}
    ~PropertyDescriptorBase() {}
protected:
    char pad_[0x14];          // +0x04 .. +0x17
};

// INFERRED: owning holder for the pointer at +0x18.
struct OwnedPtr {
    void* p;
    ~OwnedPtr() { if (p) operator delete(p); }
};

template<class T, int N>
class BoundProp : public PropertyDescriptorBase {
public:
    OwnedPtr owned;           // +0x18
};

} // namespace Reflection

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;

} // namespace RBX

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
