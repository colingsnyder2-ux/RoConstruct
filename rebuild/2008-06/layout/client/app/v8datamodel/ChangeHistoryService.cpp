// =============================================================================
// ChangeHistoryService.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ChangeHistoryService.cpp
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

#include "v8datamodel/ChangeHistoryService.h"

// INFERRED: names from BoundFuncDesc N=0 registrations at 007f40b0 ("GetCanUndo",
#include "reflection/reflection.h"
#include "reflection/type.h"
#include <string>

RBX::Reflection::Tuple RBX::ChangeHistoryService::getCanUndo()
{
	std::string text;
	if (enabled && queryUnplay(text, 0)) {
		RBX::Reflection::Tuple values(2);
		bool flag = true;
		values.values[0] = flag;
		values.values[1].set(text);
		return values;
	} else {
		RBX::Reflection::Tuple values(1);
		bool flag = false;
		values.values[0] = flag;
		return values;
	}
}

RBX::Reflection::Tuple RBX::ChangeHistoryService::getCanRedo()
{
	std::string text;
	if (enabled && queryPlay(text, 0)) {
		RBX::Reflection::Tuple values(2);
		bool flag = true;
		values.values[0] = flag;
		values.values[1].set(text);
		return values;
	} else {
		RBX::Reflection::Tuple values(1);
		bool flag = false;
		values.values[0] = flag;
		return values;
	}
}

// INFERRED: object names (not in the binary).
namespace RBX
{
	static Reflection::BoundFuncDesc<ChangeHistoryService, Reflection::Tuple(), 0> desc_GetCanUndo(&ChangeHistoryService::getCanUndo, "GetCanUndo", Reflection::FunctionDescriptor::AnyCaller);   // 00975a88 (007f40b0)
	static Reflection::BoundFuncDesc<ChangeHistoryService, Reflection::Tuple(), 0> desc_GetCanRedo(&ChangeHistoryService::getCanRedo, "GetCanRedo", Reflection::FunctionDescriptor::AnyCaller);   // 00975b08 (007f40e0)
}

// INFERRED: RBX::ChangeHistoryService::sub_0058c540 (placeholder name for 0058c540 from the identity tier; body byte-proved against the native headers by the placeholder lane)

void RBX::ChangeHistoryService::sub_0058c540(std::string name)
{
	commit(name.c_str());
}
