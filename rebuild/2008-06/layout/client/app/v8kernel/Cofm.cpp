// =============================================================================
// Cofm.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8kernel/Cofm.cpp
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

#include "v8kernel/Body2008.h"

namespace RBX
{
	Cofm::Cofm(Body* body)
		: body(body),
		  dirty(true),
		  cofmInBody(G3D::Vector3(0.0f, 0.0f, 0.0f))
	{
	}

	const float Cofm::getMass() const
	{
		updateIfDirty();
		return mass;
	}

	void Cofm::updateIfDirty() const
	{
		if (dirty)
		{
			mass = body->getMass();
			float bodyMass = body->getMass();
			G3D::Vector3 point = body->getPV().position.translation * bodyMass;
			for (int i = 0; i < body->numChildren(); i++)
			{
				Body* child = body->getChild(i);
				mass = mass + child->getBranchMass();
				point += child->getBranchCofmPos() * child->getBranchMass();
			}
			point = point / mass;
			const PV& bodyPV = body->getPV();
			cofmInBody = (point - bodyPV.position.translation) * bodyPV.position.rotation;
			G3D::Matrix3 IWorld = body->getIWorldAtPoint(point);
			for (int i = 0; i < body->numChildren(); i++)
				IWorld = IWorld + body->getChild(i)->getBranchIWorldAtPoint(point);
			moment = Math::momentToObjectSpace(IWorld, body->getPV().position.rotation);
			dirty = false;
		}
	}

	const G3D::Vector3& Cofm::getCofmInBody() const
	{
		updateIfDirty();
		return cofmInBody;
	}

	const G3D::Matrix3& Cofm::getMoment() const
	{
		updateIfDirty();
		return moment;
	}
}
