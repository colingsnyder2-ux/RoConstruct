// =============================================================================
// NetworkMiscH.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/NetworkMiscH.cpp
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

// 004aa9a0: explicit instantiation of the class the body at 004aa9a0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "Network/NetworkSettings.h"

template class RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsSendMethod>;
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsSendMethod>::EnumPropDescriptor(char const*, char const*, RBX::NetworkSettings::PhysicsSendMethod (RBX::NetworkSettings::*)() const, void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsSendMethod), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsSendMethod>::EnumPropDescriptor(char const*, char const*, RBX::NetworkSettings::PhysicsSendMethod (RBX::NetworkSettings::*)() const, void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsSendMethod const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsSendMethod>::EnumPropDescriptor(char const*, char const*, RBX::NetworkSettings::PhysicsSendMethod (RBX::NetworkSettings::*)(), void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsSendMethod), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsSendMethod>::EnumPropDescriptor(char const*, char const*, RBX::NetworkSettings::PhysicsSendMethod (RBX::NetworkSettings::*)(), void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsSendMethod const&), RBX::Reflection::PropertyDescriptor::Functionality);

// INFERRED: no class header was provided, so this is a self-contained layout
// built from the offsets used in the disassembly.
struct PhysicsReceiveMethodEnumDesc;

extern "C" int fn_006a0920(int a1);
extern "C" void* g_008240c4[];  // vtable
extern "C" char g_0093a918;     // type_info for the enum type

// EnumDescriptor::EnumDescriptor(const char*, const type_info&)
extern "C" void* __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const void* typeInfo);
// std::map tree constructors
extern "C" void* __fastcall fn_00446110(void* self, int unusedEdx, void* a, void* b);
// EnumDesc::addPair(value, name)
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);

// INFERRED: each of the five containers at 0x70..0xd0 is a 0x18-byte list/map
// whose sentinel node is allocated with a 4-byte operator new.
static inline void initContainer(int* c)
{
    int* node = (int*)fn_006a0920(4);
    if (node)
        *node = (int)c;
    else
        node = 0;
    c[0] = (int)node;
    c[3] = 0;
    c[4] = 0;
    c[5] = 0;
}

extern "C" PhysicsReceiveMethodEnumDesc* __fastcall fn_004aa2c0(PhysicsReceiveMethodEnumDesc* self, int unusedEdx)
{
    char* base = (char*)self;
    char tmpA;
    char tmpB;

    fn_0056c590(self, 0, "PhysicsReceiveMethod", &g_0093a918);
    *(void***)base = g_008240c4;

    fn_00446110(base + 0x30, 0, &tmpA, &tmpB);
    fn_00446110(base + 0x50, 0, &tmpA, &tmpB);

    initContainer((int*)(base + 0x70));
    initContainer((int*)(base + 0x88));
    initContainer((int*)(base + 0xa0));
    initContainer((int*)(base + 0xb8));
    initContainer((int*)(base + 0xd0));

    fn_0064d530(self, 0, 0, "Direct");
    fn_0064d530(self, 0, 1, "Interpolation");
    return self;
}
