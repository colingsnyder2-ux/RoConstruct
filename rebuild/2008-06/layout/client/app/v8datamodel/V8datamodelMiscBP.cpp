// =============================================================================
// V8datamodelMiscBP.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscBP.cpp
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

// 00565790: explicit instantiation of the class the body at 00565790 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/DebugSettings.h"

template class RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::Debugable::AssertAction>;
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::Debugable::AssertAction>::EnumPropDescriptor(char const*, char const*, RBX::Debugable::AssertAction (RBX::DebugSettings::*)() const, void (RBX::DebugSettings::*)(RBX::Debugable::AssertAction), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::Debugable::AssertAction>::EnumPropDescriptor(char const*, char const*, RBX::Debugable::AssertAction (RBX::DebugSettings::*)() const, void (RBX::DebugSettings::*)(RBX::Debugable::AssertAction const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::Debugable::AssertAction>::EnumPropDescriptor(char const*, char const*, RBX::Debugable::AssertAction (RBX::DebugSettings::*)(), void (RBX::DebugSettings::*)(RBX::Debugable::AssertAction), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::Debugable::AssertAction>::EnumPropDescriptor(char const*, char const*, RBX::Debugable::AssertAction (RBX::DebugSettings::*)(), void (RBX::DebugSettings::*)(RBX::Debugable::AssertAction const&), RBX::Reflection::PropertyDescriptor::Functionality);

// INFERRED: no class headers were available, so this is the EnumDesc<EnviromentalPhysicsThrottle>
// constructor written against raw member offsets and fn_ externs.
// It will not match the original's SEH unwind states, because no destructible members are declared.

extern "C" void* __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const void* typeInfo);
extern "C" void* __fastcall fn_00446110(void* self, int unusedEdx, void* a, void* b);
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);
extern "C" int fn_006a0920(int a1);

extern "C" char g_009452a0[];   // type_info of the enum (INFERRED)
extern "C" char g_0082e2fc[];   // vtable (INFERRED)

static void initList(char* base)
{
    // INFERRED: empty container with a freshly allocated sentinel node
    int* head = (int*)fn_006a0920(4);
    if (head)
        *head = (int)base;
    else
        head = 0;
    *(int**)base = head;
    *(int*)(base + 0xc) = 0;
    *(int*)(base + 0x10) = 0;
    *(int*)(base + 0x14) = 0;
}

extern "C" void* __fastcall fn_00564be0(void* self, int unusedEdx)
{
    char* p = (char*)self;
    char a[4];
    char b[4];

    fn_0056c590(self, 0, "EnviromentalPhysicsThrottle", g_009452a0);
    *(void**)p = (void*)g_0082e2fc;
    fn_00446110(p + 0x30, 0, b, a);
    fn_00446110(p + 0x50, 0, b, a);
    initList(p + 0x70);
    initList(p + 0x88);
    initList(p + 0xa0);
    initList(p + 0xb8);
    initList(p + 0xd0);

    fn_0064d530(self, 0, 0, "DefaultAuto");
    fn_0064d530(self, 0, 1, "Disabled");
    fn_0064d530(self, 0, 2, "Random");
    fn_0064d530(self, 0, 3, "Always");
    return self;
}
