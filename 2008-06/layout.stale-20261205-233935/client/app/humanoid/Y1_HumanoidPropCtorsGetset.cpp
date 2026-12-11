// =============================================================================
// Y1_HumanoidPropCtorsGetset.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/Y1_HumanoidPropCtorsGetset.cpp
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

#include "humanoid/Humanoid2008.h"
#include "util/Object.h"

namespace RBX
{
	namespace Reflection
	{
		template std::auto_ptr<PropDescriptor<Humanoid, G3D::Vector3>::GetSet>
			PropDescriptor<Humanoid, G3D::Vector3>::getset<const G3D::Vector3& (Humanoid::*)() const, void (Humanoid::*)(const G3D::Vector3&)>(
				const G3D::Vector3& (Humanoid::*)() const, void (Humanoid::*)(const G3D::Vector3&));
		template std::auto_ptr<PropDescriptor<Humanoid, G3D::Vector3>::GetSet>
			PropDescriptor<Humanoid, G3D::Vector3>::getset<G3D::Vector3 (Humanoid::*)() const, void (Humanoid::*)(const G3D::Vector3&)>(
				G3D::Vector3 (Humanoid::*)() const, void (Humanoid::*)(const G3D::Vector3&));
		template std::auto_ptr<PropDescriptor<Humanoid, bool>::GetSet>
			PropDescriptor<Humanoid, bool>::getset<bool (Humanoid::*)() const, void (Humanoid::*)(bool)>(
				bool (Humanoid::*)() const, void (Humanoid::*)(bool));
		template std::auto_ptr<PropDescriptor<Humanoid, float>::GetSet>
			PropDescriptor<Humanoid, float>::getset<float (Humanoid::*)() const, void (Humanoid::*)(float)>(
				float (Humanoid::*)() const, void (Humanoid::*)(float));
	}

	Reflection::PropDescriptor<Humanoid, G3D::Vector3>* y1VecRef()
	{
		return new Reflection::PropDescriptor<Humanoid, G3D::Vector3>("WalkToPoint", "Control", &Humanoid::getWalkToPoint, &Humanoid::setWalkToPoint,
		                                                              Reflection::PropertyDescriptor::STREAMING);
	}
	Reflection::PropDescriptor<Humanoid, G3D::Vector3>* y1VecVal()
	{
		return new Reflection::PropDescriptor<Humanoid, G3D::Vector3>("WalkDirection", "Control", &Humanoid::getWalkDirection, &Humanoid::setWalkDirection,
		                                                              Reflection::PropertyDescriptor::STREAMING);
	}
	Reflection::PropDescriptor<Humanoid, bool>* y1Bool()
	{
		return new Reflection::PropDescriptor<Humanoid, bool>("Jump", "Control", &Humanoid::getJump, &Humanoid::setJump,
		                                                      Reflection::PropertyDescriptor::STREAMING);
	}
	Reflection::PropDescriptor<Humanoid, float>* y1Float()
	{
		return new Reflection::PropDescriptor<Humanoid, float>("MaxHealth", "Game", &Humanoid::getMaxHealth, &Humanoid::setMaxHealth,
		                                                       Reflection::PropertyDescriptor::STANDARD);
	}
}
