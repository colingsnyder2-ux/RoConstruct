// =============================================================================
// NetworkSettings__InitStatics_ChangeHistoryService.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/network/NetworkSettings__InitStatics_ChangeHistoryService.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: object names (not in the binary).
#include "v8datamodel/ChangeHistoryService.h"
#include "reflection/reflection.h"
namespace RBX
{
	static Reflection::BoundFuncDesc<ChangeHistoryService, void(bool), 1> desc_SetEnabled(&ChangeHistoryService::setEnabled, "SetEnabled", "state", Reflection::FunctionDescriptor::AnyCaller);   // 00975a40
	static Reflection::BoundFuncDesc<ChangeHistoryService, void(std::string), 1> desc_SetWaypoint(&ChangeHistoryService::sub_0058c540, "SetWaypoint", "name", Reflection::FunctionDescriptor::AnyCaller);   // 009759f8
	static Reflection::BoundFuncDesc<ChangeHistoryService, void(), 0> desc_Redo(&ChangeHistoryService::play, "Redo", Reflection::FunctionDescriptor::AnyCaller);   // 00975b48
	static Reflection::BoundFuncDesc<ChangeHistoryService, void(), 0> desc_Undo(&ChangeHistoryService::unplay, "Undo", Reflection::FunctionDescriptor::AnyCaller);   // 00975ac8
}
