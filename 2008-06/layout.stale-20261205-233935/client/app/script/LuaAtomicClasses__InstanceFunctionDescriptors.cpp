// =============================================================================
// LuaAtomicClasses__InstanceFunctionDescriptors.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/LuaAtomicClasses__InstanceFunctionDescriptors.cpp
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

#include "v8tree/Instance.h"
#include "reflection/function.h"
#include <vector>

namespace RBX
{
	static Reflection::BoundFuncDesc<Instance, boost::shared_ptr<Instance>(std::string, bool), 2> func_findFirstChild(
		&Instance::findFirstChildByName2,
		"FindFirstChild",
		"name",
		"recursive",
		false,
		static_cast<Reflection::FunctionDescriptor::Security>(0));
	static Reflection::BoundFuncDesc<Instance, boost::shared_ptr<Instance>(), 0> func_clone(
		&Instance::clone,
		"Clone",
		static_cast<Reflection::FunctionDescriptor::Security>(0));
	static Reflection::BoundFuncDesc<Instance, void(), 0> func_remove(
		&Instance::remove,
		"Remove",
		static_cast<Reflection::FunctionDescriptor::Security>(0));
	static Reflection::BoundFuncDesc<Instance, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(), 0> func_childrenOld(
		&Instance::getChildren2,
		"children",
		static_cast<Reflection::FunctionDescriptor::Security>(0));
	static Reflection::BoundFuncDesc<Instance, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(), 0> func_children(
		&Instance::getChildren2,
		"GetChildren",
		static_cast<Reflection::FunctionDescriptor::Security>(0));
	static Reflection::BoundFuncDesc<Instance, bool(boost::shared_ptr<Instance>), 1> func_isDescendantOf(
		&Instance::isDescendentOf2,
		"IsDescendantOf",
		"ancestor",
		static_cast<Reflection::FunctionDescriptor::Security>(0));
	static Reflection::BoundFuncDesc<Instance, bool(boost::shared_ptr<Instance>), 1> func_isAncestorOf(
		&Instance::isAncestorOf2,
		"IsAncestorOf",
		"descendant",
		static_cast<Reflection::FunctionDescriptor::Security>(0));
}
