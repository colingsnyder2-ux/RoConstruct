// =============================================================================
// WinMiscAB.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/WinMiscAB.cpp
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

#include "PropertyGridItems.h"
#include "v8tree/Instance.h"
#include "../../../native-classes/DataModelLock.cpp"

template<>
void XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::writeValue(RBX::Instance* instance, const float& value)
{
    RBX::DataModel::Lock lock(grid->dataModel);
    descriptor->setValue(instance, value);
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class XItem<float,CXTPPropertyGridItem,RBX::Reflection::TypedPropertyDescriptor<float> >;

// INFERRED: file-local layout; offsets taken from the disassembly (multiple-inheritance vptrs at 0, 0x20, 0x10c).
struct Local_0043d6c0 {
    char pad[0x130];
    int field130;
    int field134;
    int field138;
};

extern "C" void __fastcall fn_0043c020(Local_0043d6c0* self, int unusedEdx, int a, int b);

extern "C" Local_0043d6c0* __fastcall fn_0043d6c0(Local_0043d6c0* self, int unusedEdx, int a, int b) {
    // edx passed through untouched: the original callee is plain __thiscall, so no edx setup is emitted.
    fn_0043c020(self, unusedEdx, a, b);
    self->field138 = 0;
    self->field134 = 0;
    self->field130 = 0;
    *(int*)self = 0x81497c;
    *(int*)((char*)self + 0x20) = 0x81491c;
    *(int*)((char*)self + 0x10c) = 0x814914;
    return self;
}
