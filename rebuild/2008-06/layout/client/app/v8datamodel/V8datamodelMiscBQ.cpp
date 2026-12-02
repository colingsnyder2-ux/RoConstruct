// =============================================================================
// V8datamodelMiscBQ.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscBQ.cpp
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

// 00565870: explicit instantiation of the class the body at 00565870 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/DebugSettings.h"

template class RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::DebugSettings::ErrorReporting>;
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::DebugSettings::ErrorReporting>::EnumPropDescriptor(char const*, char const*, RBX::DebugSettings::ErrorReporting (RBX::DebugSettings::*)() const, void (RBX::DebugSettings::*)(RBX::DebugSettings::ErrorReporting), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::DebugSettings::ErrorReporting>::EnumPropDescriptor(char const*, char const*, RBX::DebugSettings::ErrorReporting (RBX::DebugSettings::*)() const, void (RBX::DebugSettings::*)(RBX::DebugSettings::ErrorReporting const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::DebugSettings::ErrorReporting>::EnumPropDescriptor(char const*, char const*, RBX::DebugSettings::ErrorReporting (RBX::DebugSettings::*)(), void (RBX::DebugSettings::*)(RBX::DebugSettings::ErrorReporting), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::DebugSettings::ErrorReporting>::EnumPropDescriptor(char const*, char const*, RBX::DebugSettings::ErrorReporting (RBX::DebugSettings::*)(), void (RBX::DebugSettings::*)(RBX::DebugSettings::ErrorReporting const&), RBX::Reflection::PropertyDescriptor::Functionality);

// INFERRED: no native headers were available for this class, so the layout and the
// callee signatures below are reconstructed from the disassembly alone.
// The disassembly has SEH states 0..0xc, so the original has member destructors that
// this version does not reproduce.

struct TreeHead {
    void* head;      // +0x00 sentinel node pointer
    int   pad[2];    // +0x04, +0x08
    int   f0c;       // +0x0c
    int   f10;       // +0x10
    int   f14;       // +0x14
};

struct ErrorReportingEnumDesc {
    void*    vtable;          // +0x00
    char     base[0x2c];      // +0x04 .. +0x2f (base EnumDescriptor data)
    char     mapA[0x20];      // +0x30
    char     mapB[0x20];      // +0x50
    TreeHead t0;              // +0x70
    TreeHead t1;              // +0x88
    TreeHead t2;              // +0xa0
    TreeHead t3;              // +0xb8
    TreeHead t4;              // +0xd0
};

extern "C" int fn_006a0920(int a1);
extern "C" void __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const void* typeInfo);
extern "C" void __fastcall fn_00446110(void* self, int unusedEdx, void* a, void* b);
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);

extern char g_009452c4[];
extern char g_0082e308[];
extern char g_0082e3a0[];
extern char g_0082e390[];
extern char g_0082e380[];

static inline void initTree(TreeHead* t)
{
    void** node = (void**)fn_006a0920(4);
    if (node)
        *node = t;
    else
        node = 0;
    t->head = node;
    t->f0c = 0;
    t->f10 = 0;
    t->f14 = 0;
}

extern "C" ErrorReportingEnumDesc* __fastcall fn_00564d70(ErrorReportingEnumDesc* self, int unusedEdx)
{
    char tmpA;
    char tmpB;

    fn_0056c590(self, 0, g_0082e3a0, g_009452c4);
    self->vtable = g_0082e308;
    fn_00446110(self->mapA, 0, &tmpA, &tmpB);
    fn_00446110(self->mapB, 0, &tmpA, &tmpB);
    initTree(&self->t0);
    initTree(&self->t1);
    initTree(&self->t2);
    initTree(&self->t3);
    initTree(&self->t4);
    fn_0064d530(self, 0, 0, g_0082e390);
    fn_0064d530(self, 0, 1, g_0082e380);
    return self;
}
