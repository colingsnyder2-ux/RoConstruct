// =============================================================================
// AutoRecover_00667ec0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/GettingUp.cpp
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

#include "humanoid/HumanoidState.h"
extern "C" char g_0097a630[];

// INFERRED: GettingUp::~GettingUp() (00667ec0). Two polymorphic bases emit the two
extern "C" void* __fastcall fn_00793d50(void* self);
extern "C" void __cdecl fn_0056b620();
extern "C" void __cdecl fn_005e1f00();

typedef void* (__thiscall *ThisFn_0056b620)(void*, void*);
typedef void (__thiscall *ThisFn_005e1f00)(void*, char*, int);

struct LocalPrimary { virtual ~LocalPrimary() {} };
struct LocalSecondary { virtual ~LocalSecondary() {} };
struct LocalBase : LocalPrimary, LocalSecondary
{
    int value;
    virtual ~LocalBase() { ((RBX::HUMAN::HumanoidState*)this)->RBX::HUMAN::HumanoidState::~HumanoidState(); }
};
struct LocalGettingUp : LocalBase
{
    __forceinline virtual ~LocalGettingUp()
    {
        void* p = fn_00793d50(this);
        void* key = p ? static_cast<char*>(p) + 20 : 0;
        void* found = ((ThisFn_0056b620)(void*)fn_0056b620)(g_0097a630, key);
        if (found)
        {
            char tag;
            ((ThisFn_005e1f00)(void*)fn_005e1f00)(static_cast<char*>(found) + 16, &tag, 0);
        }
    }
};

extern "C" void __fastcall fn_00667ec0(LocalGettingUp* self, int unusedEdx)
{
    self->LocalGettingUp::~LocalGettingUp();
}
