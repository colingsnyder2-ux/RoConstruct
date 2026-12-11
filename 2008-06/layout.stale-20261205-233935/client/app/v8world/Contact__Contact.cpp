// =============================================================================
// Contact__Contact.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/Contact__Contact.cpp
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

#include "v8world/Contact2008.h"
#include "v8kernel/Kernel2008.h" // the 2008 Kernel (removeConnector 005fb1f0); formerly the donor v8kernel/Kernel.h
#include "v8kernel/Connector.h"

namespace RBX
{
	Contact::Contact(Primitive* prim0, Primitive* prim1)
		: Edge(prim0, prim1),
		  lastContactStep(-1),
		  steppingIndex(-1),
		  jointK(0),
		  elasticJointK(0),
		  kFriction(0)
	{
	}

	void Contact::deleteConnector(ContactConnector*& c)
	{
		getKernel()->removeConnector(c);
		delete c;
		c = NULL;
	}

	ContactConnector::ContactConnector(float _k, float _kNeg, float _kFriction)
		: geoPair()
	{
		k = _k;
		kNeg = _kNeg;
		kFriction = _kFriction;
		frictionOffset = G3D::Vector3::zero();
		firstApproach = 0;
		threshold = 0;
		forceMagLast = 0;
	}
}
