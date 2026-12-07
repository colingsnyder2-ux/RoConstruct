// INFERRED: the two MSVCR90 imports are called through function-pointer slots
// (0x802878 = type_info::operator==, 0x802864 = std::bad_cast ctor), as in the analog.
extern void (__thiscall *construct_bad_cast)(void *, const char *);
extern bool (__thiscall *type_info_equal)(const void *, const void *);

// INFERRED: the constants in the disassembly are relocated data addresses, so they are
// declared as extern symbols instead of literal integers.
// 0x929614: type_info of the empty any placeholder
extern "C" char g_00929614[];
// 0x92bef8: type_info of the requested type
extern "C" char g_00946380[];
// 0x80ba2c: vtable of bad_any_cast
extern "C" char g_0080ba2c[];

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

struct Holder
{
    virtual ~Holder();
    virtual const void *type() const;
};

// INFERRED: std::bad_cast as MSVCR90 exports it (std::exception base: vptr, what string, free flag); its constructor
// is an import (0x802864), so the call goes through the import slot, not through a local definition.
namespace std {
class bad_cast
{
public:
    __declspec(dllimport) bad_cast(const char *);
    virtual ~bad_cast();
    virtual const char *what() const;
private:
    const char *_m_what;
    int _m_doFree;
};
}

namespace boost {
// INFERRED: boost::bad_any_cast : std::bad_cast; its virtual members are defined elsewhere in the exe
// (dtor 0040a360, scalar deleting dtor 0040a370), the constructor is inline (bad_cast ctor import, then vptr store).
class bad_any_cast : public std::bad_cast
{
public:
    bad_any_cast() : std::bad_cast("bad cast") {}
    virtual ~bad_any_cast();
    virtual const char *what() const;
};
}

extern "C" void *__cdecl fn_00584590(Holder **operand)
{
    if (operand)
    {
        const void *type = *operand
            ? (*operand)->type()
            : static_cast<const void *>(g_00929614);

        if (type_info_equal(type, static_cast<const void *>(g_00946380)))
        {
            void *result = reinterpret_cast<char *>(*operand) + 4;
            if (result)
                return result;
        }
    }

    boost::bad_any_cast error;
    fn_0040a3f0(&error);
}

// INFERRED: the 8-byte values are small pair structs (e.g. points/sizes), copied as two dwords.
struct Pair8 {
    int a;
    int b;
};

extern "C" Pair8* __fastcall fn_00540660(void* self, int unusedEdx, void* a1);
extern "C" Pair8* __fastcall fn_00540630(void* self, int unusedEdx, void* a1);
extern "C" int __fastcall fn_00541400(void* self, int unusedEdx, void* a1, int a2, int a3, int a4, int a5);

extern "C" int __fastcall fn_00540780(void* self, int unusedEdx)
{
    Pair8 tmp1;
    Pair8 tmp2;
    Pair8 out;

    Pair8 first = *fn_00540660(self, 0, &tmp1);
    Pair8 second = *fn_00540630(self, 0, &tmp2);

    return fn_00541400(self, 0, &out, second.a, second.b, first.a, first.b);
}

// INFERRED: the function returns whether the first dword of the object is non-null.
struct Fn_005407e0_Obj {
    void* ptr;
};

extern "C" bool __fastcall fn_005407e0(Fn_005407e0_Obj* self, int unusedEdx)
{
    return self->ptr != 0;
}

// INFERRED: the CRT header in this toolchain does not declare this, so declare it here.
// The call goes through an import-table slot, hence dllimport.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is a checked-iterator operator== (iterator base at +0, pointer at +4).
struct CheckedIter {
    void* _Container;   // +0 (iterator base / proxy)
    void* _Ptr;         // +4
};

// INFERRED: the disassembly pushes no stack args to this callee, so it is declared with none
// instead of the two stack args suggested; it returns a bool in al.
extern "C" bool __fastcall fn_00402410(void* self, int unusedEdx);
// std::_Iterator_base_aux::_Same_container(const _Iterator_base_aux&) const
extern "C" bool __fastcall fn_004d71d0(void* self, int unusedEdx, const void* other);

extern "C" bool __fastcall fn_00540ed0(CheckedIter* self, int unusedEdx, const CheckedIter* right)
{
    if (!fn_00402410(self, 0) || !fn_004d71d0(self, 0, right)) {
        _invalid_parameter_noinfo();
    }
    return self->_Ptr == right->_Ptr;
}

// INFERRED: layout from disassembly; field +4 is a pointer to an object whose +8 slot holds a freshly built 8-byte node.
extern "C" void* __cdecl fn_006a0920(unsigned size);  // cdecl: push 8 / add esp,4 (really operator new)
extern "C" void __fastcall fn_004f0840(void* self, int unusedEdx);  // zeroPointer

struct Node;
extern "C" Node* __fastcall fn_005f1270(Node* self, int unusedEdx, int a, int b);  // CSize(int,int)

struct Node {
    int a, b;
    static void* operator new(unsigned size) { return fn_006a0920(size); }
};

struct Target {
    int unk0;
    struct Obj { int pad0, pad4; Node* slot; }* ptr;
};

extern "C" void __fastcall fn_005412b0(Target* self, int unusedEdx, Target::Obj* arg)
{
    fn_004f0840(self, 0);
    self->ptr = arg;
    if (self->ptr) {
        Node* n = new Node;
        Node* r = n ? fn_005f1270(n, 0, (int)self, (int)(self->ptr->slot)) : 0;
        self->ptr->slot = r;
    }
}

// INFERRED: no headers were available, so these are opaque local stand-ins for the Ogre types.
struct OgreQuaternion;
struct OgreRadian;
struct OgreVector3;

// Ogre::Quaternion::Quaternion(const Radian&, const Vector3&), at 0x5426f0.
// INFERRED: the callee is thiscall (ecx = quaternion) with two stack args, so it is declared fastcall with a dummy edx.
extern "C" OgreQuaternion* __fastcall fn_005426f0(OgreQuaternion* self, int unusedEdx,
                                                  const OgreRadian* angle,
                                                  const OgreVector3* axis);

// INFERRED: the target is thiscall with ecx = a Vector3* (the axis).
// It forwards (this = arg1, angle = arg3, axis = ecx) to the Quaternion constructor and returns arg1.
// arg2 is unused.
extern "C" OgreQuaternion* __fastcall fn_00541360(OgreVector3* self, int unusedEdx,
                                                  OgreQuaternion* out, int arg2,
                                                  const OgreRadian* angle)
{
    fn_005426f0(out, 0, angle, self);
    return out;
}

// Wml::ConvexClipper<float>::Face (WildMagic header absent from the tree): declaration only, the callee is the real
// std::_Destroy_range<Face, std::allocator<Face>>(first, last, alloc&) template (Face is only passed by pointer).
// Face is incomplete here, so only declare the real _Destroy_range template (its MSVC9 definition needs a complete type).
namespace std { template <class _Ty> class allocator; template <class _Ty, class _Alloc> void _Destroy_range(_Ty*, _Ty*, _Alloc&); }
namespace Wml { template <class Real> class ConvexClipper { public: struct Face; }; }
typedef Wml::ConvexClipper<float>::Face ConvexClipperFace;

// INFERRED: thiscall member of a std::vector-like container; self+8 is the embedded allocator.
extern "C" void __fastcall fn_005414a0(void* self, int unusedEdx, ConvexClipperFace* first, ConvexClipperFace* last)
{
    std::_Destroy_range(first, last, *reinterpret_cast<std::allocator<ConvexClipperFace>*>((char*)self + 8));
}
