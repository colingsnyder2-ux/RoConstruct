// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: object names (not in the binary).
#include "v8datamodel/ChangeHistoryService.h"
#include "reflection/reflection.h"
namespace RBX
{
	static Reflection::BoundFuncDesc<ChangeHistoryService, void(bool), 1> desc_SetEnabled(&ChangeHistoryService::setEnabled, "SetEnabled", "state", Reflection::FunctionDescriptor::AnyCaller);   // 00975a40
	static Reflection::BoundFuncDesc<ChangeHistoryService, void(std::string), 1> desc_SetWaypoint(&ChangeHistoryService::setWaypoint, "SetWaypoint", "name", Reflection::FunctionDescriptor::AnyCaller);   // 009759f8
	static Reflection::BoundFuncDesc<ChangeHistoryService, void(), 0> desc_Redo(&ChangeHistoryService::play, "Redo", Reflection::FunctionDescriptor::AnyCaller);   // 00975b48
	static Reflection::BoundFuncDesc<ChangeHistoryService, void(), 0> desc_Undo(&ChangeHistoryService::unplay, "Undo", Reflection::FunctionDescriptor::AnyCaller);   // 00975ac8
}
