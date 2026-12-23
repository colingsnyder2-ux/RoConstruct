// =============================================================================
// NMX_WorkspaceVerifyCamera.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/NMX_WorkspaceVerifyCamera.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// 005a5710 (369 B) Workspace::verifyCamera (INFERRED name, see Workspace.h): keep currentCamera (+0x3fc) inside this
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"

namespace RBX
{
	void Workspace::verifyCamera()
	{
		if (currentCamera)
		{
			Instance* parent = currentCamera->getParent();
			if (parent == this || isAncestorOf(parent))
				return;
		}
		boost::shared_ptr<Camera> camera = shared_from(findFirstChildOfType<Camera>());
		if (!camera)
		{
			camera = boost::shared_polymorphic_downcast<Camera>(cameraTemplate->clone()); // exe 005a1680 = shared_polymorphic_downcast<Camera,Instance>
			camera->setParent(this);
		}
		setCamera(camera.get());
	}
}
