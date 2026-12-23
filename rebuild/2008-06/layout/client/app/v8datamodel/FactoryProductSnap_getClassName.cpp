// =============================================================================
// FactoryProductSnap_getClassName.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/FactoryProductSnap_getClassName.cpp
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

#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/ScriptMouseCommand.h"
#include "tool/SurfaceTool.h"
#include "tool/DecalTool.h"
#include "v8datamodel/PartInstance.h"
#include "util/Name.h"

namespace RBX
{

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template const Name& FactoryProduct<Camera, Instance, sCamera>::getClassName() const;
	// PartInstance: the layout Name.cpp object folded getClassName<PartInstance> into the boost::mutex singleton getter (Insert dialog sorts by class name -> strcmp on garbage).
	// Explicit instantiations: they give this file the same symbols as the original object,
	// where other files used them. Likely removable once the whole client links and those users exist.
	template const Name& FactoryProduct<PartInstance, PVInstance, sPart>::getClassName() const;
	template const Name& FactoryProduct<Glue, JointInstance, sGlue>::getClassName() const;
	template const Name& FactoryProduct<Motor, JointInstance, sMotor>::getClassName() const;
	template const Name& FactoryProduct<Rotate, JointInstance, sRotate>::getClassName() const;
	template const Name& FactoryProduct<RotateP, JointInstance, sRotateP>::getClassName() const;
	template const Name& FactoryProduct<RotateV, JointInstance, sRotateV>::getClassName() const;
	template const Name& FactoryProduct<Snap, JointInstance, sSnap>::getClassName() const;
	template const Name& FactoryProduct<Weld, JointInstance, sWeld>::getClassName() const;

}
