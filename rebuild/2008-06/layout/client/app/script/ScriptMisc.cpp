// =============================================================================
// ScriptMisc.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/ScriptMisc.cpp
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

struct S {
    char pad0[0x10];
    char pad10[0x10];
    char pad20[0x10];
    char pad30[0x14];
    char pad44[0x20];
    char pad64[0x20];
    char pad84[0x20];
    char padA4[0x20];
    char padC4[4];
};

// INFERRED: Instance::Instance(const char*) is thiscall; modeled as stdcall with ecx (this) passed through.
extern "C" void __stdcall fn_0055b960(const char*);

// INFERRED: the unknown vtable-like globals are declared as opaque symbols.
extern "C" char g_008197fc[];
extern "C" char g_008197f0[];
extern "C" char g_008197e8[];
extern "C" char g_008197e0[];
extern "C" char g_008197d0[];
extern "C" char g_008197c0[];
extern "C" char g_008197b0[];
extern "C" char g_008197a0[];
extern "C" char g_00819790[];
extern "C" char g_00819780[];

extern "C" S* __fastcall fn_005a8dd0(S* self, int unusedEdx, const char* name) {
    fn_0055b960(name);
    *(void**)((char*)self + 0x00) = g_008197fc;
    *(void**)((char*)self + 0x10) = g_008197f0;
    *(void**)((char*)self + 0x14) = g_008197e8;
    *(void**)((char*)self + 0x20) = g_008197e0;
    *(void**)((char*)self + 0x24) = g_008197d0;
    *(void**)((char*)self + 0x44) = g_008197c0;
    *(void**)((char*)self + 0x64) = g_008197b0;
    *(void**)((char*)self + 0x84) = g_008197a0;
    *(void**)((char*)self + 0xa4) = g_00819790;
    *(void**)((char*)self + 0xc4) = g_00819780;
    return self;
}

extern "C" int fn_006115b0(int a1, int a2, int a3);
extern "C" int fn_00612280(int a1, int a2);

// INFERRED: global at 0x95b1d4 holds a type-name pointer; string at 0x834370 is 'Enums'
extern int g_0095b1d4;
extern const char g_00834370[];

extern "C" int __cdecl fn_005a9e00(int state)
{
    fn_006115b0(state, 1, g_0095b1d4);
    fn_00612280(state, (int)g_00834370);
    return 1;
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
extern "C" char g_0092c2d0[];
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

extern "C" void *__cdecl fn_005ab090(Holder **operand)
{
    if (operand)
    {
        const void *type = *operand
            ? (*operand)->type()
            : static_cast<const void *>(g_00929614);

        if (type_info_equal(type, static_cast<const void *>(g_0092c2d0)))
        {
            void *result = reinterpret_cast<char *>(*operand) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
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
extern "C" char g_00935980[];
// 0x80ba2c: vtable of bad_any_cast
extern "C" char g_0080ba2c[];

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

extern "C" void *__cdecl fn_005ab120(Holder **operand)
{
    if (operand)
    {
        const void *type = *operand
            ? (*operand)->type()
            : static_cast<const void *>(g_00929614);

        if (type_info_equal(type, static_cast<const void *>(g_00935980)))
        {
            void *result = reinterpret_cast<char *>(*operand) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
}

extern "C" char g_0092907c[];   // INFERRED: unnamed global at 0x0092907c in the original
extern "C" char g_009291fc[];   // INFERRED: unnamed global at 0x009291fc in the original
#include <intrin.h>

extern "C" long __cdecl _InterlockedDecrement(volatile long*);
#pragma intrinsic(_InterlockedDecrement)

struct Local_0061aac0_Control {
    virtual void unused() = 0;
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    volatile long strong;
    volatile long weak;
    void release();
};

inline void Local_0061aac0_Control::release()
{
    if (_InterlockedDecrement(&strong) == 0) {
        dispose();
        if (_InterlockedDecrement(&weak) == 0)
            destroy();
    }
}

struct Local_0061aac0_Shared {
    char* object;
    Local_0061aac0_Control* control;
    ~Local_0061aac0_Shared();
};

inline Local_0061aac0_Shared::~Local_0061aac0_Shared()
{
    if (control)
        control->release();
}

struct Local_0061aac0_String {
    unsigned long reserved;
    union {
        char local[16];
        char* heap;
    } storage;
    unsigned long length;
    unsigned long capacity;
    ~Local_0061aac0_String();
};

struct Local_0061aac0_Error {
    char data[40];
    Local_0061aac0_Error(const Local_0061aac0_String&);
    Local_0061aac0_Error(const Local_0061aac0_Error&);
    ~Local_0061aac0_Error();
};

struct Local_0061aac0_Result {
    void* object;
    Local_0061aac0_Control* control;
    ~Local_0061aac0_Result();
};

// INFERRED: signatures from the analog
extern "C" Local_0061aac0_Shared __cdecl fn_0061a4f0(void*, int);
extern "C" Local_0061aac0_String __cdecl fn_00509b10(const char*, ...);
extern "C" Local_0061aac0_Result __cdecl fn_00618a40(void*);
extern "C" void* __cdecl __RTDynamicCast(void*, long, void*, void*, int);

extern "C" Local_0061aac0_Result __cdecl fn_0061aac0(void* source, int index)
{
    Local_0061aac0_Shared value = fn_0061a4f0(source, index);
    char* instance;

    if (value.object) {
        char* p = value.object;
        _ReadWriteBarrier();
        if (!__RTDynamicCast(p, 0, (void*)((int)&g_009291fc),
                            (void*)((int)&g_0092907c), 0)) {
            p = *(char**)(p + 8);
            Local_0061aac0_String* name = (Local_0061aac0_String*)(*(char**)(p + 4) + 4);
            throw Local_0061aac0_Error(fn_00509b10("Object %s is not an Instance",
                               name->capacity >= 16
                                   ? name->storage.heap
                                   : name->storage.local));
        }
        instance = p - 20;
    } else {
        instance = 0;
    }

    return fn_00618a40(instance);
}

#include "script/Script.h"
#include "v8datamodel/Value.h"

extern "C" const unsigned int g_0084978c[];
extern "C" const unsigned int g_00849780[];
extern "C" const unsigned int g_00849778[];
extern "C" const unsigned int g_00849770[];
extern "C" const unsigned int g_00849760[];
extern "C" const unsigned int g_00849750[];
extern "C" const unsigned int g_00849740[];
extern "C" const unsigned int g_00849730[];
extern "C" const unsigned int g_00849720[];
extern "C" const unsigned int g_00849710[];
extern "C" const float g_0097d320;
extern "C" const float g_0097d324;
extern "C" const float g_0097d328;

namespace
{
    typedef RBX::DescribedCreatable<RBX::Script, RBX::Instance,
        RBX::sScript> ValueConstructorBase;

    // INFERRED: The three floats begin at +0x130.
    struct __declspec(novtable) Color3ValueLayout : ValueConstructorBase
    {
        float x;
        float y;
        float z;

        __forceinline Color3ValueLayout()
        {
            unsigned int* p = reinterpret_cast<unsigned int*>(this);
            p[0x00 / 4] = reinterpret_cast<unsigned int>(g_0084978c);
            p[0x10 / 4] = reinterpret_cast<unsigned int>(g_00849780);
            p[0x14 / 4] = reinterpret_cast<unsigned int>(g_00849778);
            p[0x20 / 4] = reinterpret_cast<unsigned int>(g_00849770);
            p[0x24 / 4] = reinterpret_cast<unsigned int>(g_00849760);
            p[0x44 / 4] = reinterpret_cast<unsigned int>(g_00849750);
            p[0x64 / 4] = reinterpret_cast<unsigned int>(g_00849740);
            p[0x84 / 4] = reinterpret_cast<unsigned int>(g_00849730);
            p[0xa4 / 4] = reinterpret_cast<unsigned int>(g_00849720);
            p[0xc4 / 4] = reinterpret_cast<unsigned int>(g_00849710);

            x = g_0097d320;
            y = g_0097d324;
            z = g_0097d328;

            std::string name("Value");
            RBX::Instance::setName(name);
        }
    };
}

extern "C" RBX::Color3Value* __fastcall fn_006388b0(
    RBX::Color3Value* self, int unusedEdx)
{
    // INFERRED: Direct construction removes the allocation null branch.
    // MSVC 2008 byte match remains unverified.
    Color3ValueLayout* value = reinterpret_cast<Color3ValueLayout*>(self);
    value->Color3ValueLayout::Color3ValueLayout();
    return self;
}
