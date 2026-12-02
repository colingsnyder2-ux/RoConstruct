// =============================================================================
// V8treeMisc.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/V8treeMisc.cpp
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

#include <typeinfo>
#include <exception>

// INFERRED: this is boost::any_cast<T&>(any*) for some held type T (unknown
// from the disassembly; typeid at 0x935398). It throws boost::bad_any_cast.

namespace boost {

class bad_any_cast : public std::bad_cast {
public:
    bad_any_cast() {}
};

template <class E>
__declspec(noreturn) void throw_exception(const E& e);

class any {
public:
    class placeholder {
    public:
        virtual ~placeholder() {}
        virtual const std::type_info& type() const = 0;
    };

    placeholder* content;
};

}

// INFERRED: held value type (BrickColor-like); layout: vptr then value at +4.
struct HeldType {
    int value;
};

struct HolderT : public boost::any::placeholder {
    const std::type_info& type() const { return typeid(HeldType); }
    HeldType held;
};

extern "C" HeldType* fn_0048b690(boost::any* operand)
{
    HeldType* result = 0;
    if (operand) {
        const std::type_info& t = operand->content
            ? operand->content->type()
            : typeid(void);
        if (t == typeid(HeldType))
            result = &static_cast<HolderT*>(operand->content)->held;
    }

    if (!result) {
        boost::throw_exception(boost::bad_any_cast());
    }

    return result;
}

// INFERRED: this is the copy constructor of a boost::signals
// list<connection_slot_pair>, written as a __thiscall with one stack argument.

struct SlotList {
    void** head;       // 0x00: allocator/proxy block, points back to the list
    int    pad[4];     // 0x04..0x13
    int*   node;       // 0x14: sentinel node from _Buynode
    int    size;       // 0x18
};

// INFERRED: func_006a0920 is called with a single argument (push 4), so it is
// declared with one parameter instead of the eight in the prompt.
extern "C" void* fn_006a0920(int size);
extern "C" int* __fastcall fn_00570d40(void* self, int unusedEdx); // _Buynode
extern "C" int __fastcall fn_00571230(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern "C" int __fastcall fn_0056ab70(void* self, int unusedEdx);

extern "C" SlotList* __fastcall fn_005715a0(SlotList* self, int unusedEdx, SlotList* other)
{
    void** p = (void**)fn_006a0920(4);
    if (p)
        *p = self;
    self->head = p;
    try {
        int* n = fn_00570d40(self, 0);
        void** h = self->head;
        self->node = n;
        self->size = 0;
        int edx = *n;
        int* on = other->node;
        int ebx = *on;
        void** oh = other->head;
        fn_00571230(self, 0, (int)h, edx, (int)oh, ebx, (int)oh, (int)on, (int)other);
    } catch (...) {
        fn_0056ab70(self, 0);
        throw;
    }
    return self;
}

// Inactive native 2008-06 CRobloxModule (native-headers/AppLeaves2008/RobloxModule2008.h).
#include "AppLeaves2008/RobloxModule2008.h"

CRobloxModule _AtlModule;   // 0096dbb4: dynamic initializer 007ef7d0, atexit destructor 007fae10

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class ATL::CAtlModuleT<ATL::CAtlMfcModule>;
