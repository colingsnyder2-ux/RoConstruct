// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
