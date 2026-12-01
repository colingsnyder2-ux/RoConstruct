#include <stdlib.h>

// The CRT import is declared locally because the headers did not provide it.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: the target is a checked-iterator dereference (_SECURE_SCL style),
// i.e. operator* / operator-> on a vector-like iterator.
// The iterator holds a pointer at +4.
struct CheckedIter {
    void* proxy;        // +0
    unsigned char* ptr; // +4
};

// INFERRED: the callee takes no stack args in the actual call (no pushes in the
// disassembly), so it is declared with none. It most likely returns a bool, such
// as a "has container" check.
extern "C" unsigned char __fastcall fn_00402410(void* self, int unusedEdx);

// INFERRED: returns a container-like pointer whose field at +0x10 is the end pointer.
struct ContainerLike {
    int pad[4];
    unsigned char* end; // +0x10
};
extern "C" ContainerLike* __fastcall fn_00402400(void* self, int unusedEdx);

extern "C" unsigned char* __fastcall fn_00542990(CheckedIter* self, int unusedEdx)
{
    if (!fn_00402410(self, 0))
        _invalid_parameter_noinfo();
    if (!(self->ptr < fn_00402400(self, 0)->end))
        _invalid_parameter_noinfo();
    return self->ptr;
}

// INFERRED: callee is std::_Iterator_base_aux::_Same_container (thiscall, 1 stack arg, bool return);
// declared with the fn_ convention. The element pointer is passed as "this" and the third
// argument is passed as the single stack argument.
extern "C" bool __fastcall fn_004d71d0(void* self, int unusedEdx, int arg);

// INFERRED: a find-if style loop over 4-byte elements; returns the first element for which the
// callee returns true, or `last`.
extern "C" int* fn_00546880(int* first, int* last, int val)
{
    while (first != last)
    {
        if (fn_004d71d0(first, 0, val))
            break;
        ++first;
    }
    return first;
}

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: no class header was found. The object has a data pointer at +0xC,
// and 0x546320 (labelled ConvexBody::getPolygonCount) is likely an identical
// size() routine folded together with it.
struct ElemContainer {
    int pad0;
    int pad1;
    int pad2;
    unsigned* first; // +0xC
};

extern "C" unsigned __fastcall fn_00546320(ElemContainer* self, int unusedEdx);

// INFERRED: this looks like a checked vector<T>::operator[] returning &first[index] for a 4-byte element.
extern "C" unsigned* __fastcall fn_00552e60(ElemContainer* self, int unusedEdx, unsigned index)
{
    if (!(index < fn_00546320(self, 0)))
        _invalid_parameter_noinfo();
    return self->first + index;
}

// INFERRED: layout from disassembly only; +8 is an embedded allocator-like sub-object, +0xc/+0x10/+0x14 are begin/cur/end of a dword buffer.
// INFERRED: fn_00542a30 is called with no pushed args in the disassembly, so it is declared with none (max-size query).
extern "C" unsigned __fastcall fn_00542a30(void* self, int unusedEdx);
extern "C" int fn_00553270(void);
extern "C" unsigned* __fastcall fn_00542de0(void* self, int unusedEdx, unsigned a1);

struct Buf553 {
    char pad[8];
    char sub[4];      // +8
    unsigned* begin;  // +0xc
    unsigned* cur;    // +0x10
    unsigned* end;    // +0x14
};

extern "C" bool __fastcall fn_005530e0(Buf553* self, int unusedEdx, unsigned count)
{
    self->begin = 0;
    self->cur = 0;
    self->end = 0;
    if (count == 0)
        return false;
    if (fn_00542a30(self, 0) < count) {
        fn_00553270();
    } else {
        self->begin = fn_00542de0(self->sub, 0, count);
        self->cur = self->begin;
        self->end = self->begin + count;
    }
    return true;
}

// INFERRED: simple constructor-like function storing its argument at offset 0 and returning this
struct Fn_005534a0_Obj {
    int value;
};

extern "C" Fn_005534a0_Obj* __fastcall fn_005534a0(Fn_005534a0_Obj* self, int unusedEdx, int arg1)
{
    self->value = arg1;
    return self;
}

// INFERRED: unnamed class; self+0xc is forwarded as arg1, self as arg2, result is the stack arg returned.
extern "C" int __fastcall fn_005444a0(void* self, int unusedEdx, int a1, int a2);

extern "C" void* __fastcall fn_00553850(void* self, int unusedEdx, void* out)
{
    fn_005444a0(out, 0, *(int*)((char*)self + 0xc), (int)self);
    return out;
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

    BadCast error;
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
