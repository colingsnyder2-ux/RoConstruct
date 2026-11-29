// =============================================================================
// Workspace__AppUnit5A4WorkspaceReflection.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Workspace__AppUnit5A4WorkspaceReflection.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#undef _RELEASEASSERT
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"

namespace RBX
{
	static Reflection::BoundFuncDesc<Workspace, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(ContentId), 1> func_insertContent(
		&Workspace::insertContent,
		"InsertContent",
		"url",
		Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<Workspace, void(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >), 1> func_makeJoints(
		&Workspace::makeJoints,
		"MakeJoints",
		"objects",
		Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<Workspace, void(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >), 1> func_breakJoints(
		&Workspace::breakJoints,
		"BreakJoints",
		"objects",
		Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<Workspace, void(bool), 1> func_setPhysicsThrottleEnabled(
		&Workspace::setThrottleEnabled,
		"SetPhysicsThrottleEnabled",
		"value",
		Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<Workspace, void(), 0> func_zoomToExtents(
		&Workspace::zoomToExtents,
		"ZoomToExtents",
		Reflection::FunctionDescriptor::AnyCaller);

	Reflection::RefPropDescriptor<Workspace, Camera> currentCameraProxyProp(
		"CurrentCamera",
		"Data",
		&Workspace::getCamera,
		&Workspace::setCamera,
		Reflection::PropertyDescriptor::STANDARD);

	void Workspace::setCamera(Camera* value)
	{
		if (value != currentCamera.get())
		{
			currentCamera = shared_from(value);
			raisePropertyChanged(currentCameraProxyProp);
		}
	}
}
