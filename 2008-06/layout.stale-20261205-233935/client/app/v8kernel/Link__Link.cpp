// =============================================================================
// Link__Link.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8kernel/Link__Link.cpp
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

#pragma float_control(precise, off, push)
#include "v8kernel/Link.h"
#include "v8kernel/Body.h"

#if defined(LINK_DUPLICATE_BODIES_ENABLED)
void G3D::Matrix3::_mul(const Matrix3& A, const Matrix3& B, Matrix3& out) {
	const float* ARowPtr = A.elt[0];
	float* outRowPtr     = out.elt[0];
		outRowPtr[0] =
			ARowPtr[0] * B.elt[0][0] +
			ARowPtr[1] * B.elt[1][0] +
			ARowPtr[2] * B.elt[2][0];
		outRowPtr[1] =
			ARowPtr[0] * B.elt[0][1] +
			ARowPtr[1] * B.elt[1][1] +
			ARowPtr[2] * B.elt[2][1];
		outRowPtr[2] =
			ARowPtr[0] * B.elt[0][2] +
			ARowPtr[1] * B.elt[1][2] +
			ARowPtr[2] * B.elt[2][2];

	ARowPtr       = A.elt[1];
	outRowPtr     = out.elt[1];

		outRowPtr[0] =
			ARowPtr[0] * B.elt[0][0] +
			ARowPtr[1] * B.elt[1][0] +
			ARowPtr[2] * B.elt[2][0];
		outRowPtr[1] =
			ARowPtr[0] * B.elt[0][1] +
			ARowPtr[1] * B.elt[1][1] +
			ARowPtr[2] * B.elt[2][1];
		outRowPtr[2] =
			ARowPtr[0] * B.elt[0][2] +
			ARowPtr[1] * B.elt[1][2] +
			ARowPtr[2] * B.elt[2][2];

	ARowPtr       = A.elt[2];
	outRowPtr     = out.elt[2];

		outRowPtr[0] =
			ARowPtr[0] * B.elt[0][0] +
			ARowPtr[1] * B.elt[1][0] +
			ARowPtr[2] * B.elt[2][0];
		outRowPtr[1] =
			ARowPtr[0] * B.elt[0][1] +
			ARowPtr[1] * B.elt[1][1] +
			ARowPtr[2] * B.elt[2][1];
		outRowPtr[2] =
			ARowPtr[0] * B.elt[0][2] +
			ARowPtr[1] * B.elt[1][2] +
			ARowPtr[2] * B.elt[2][2];
}
#endif

namespace RBX
{
void recoveredFrameMultiply(const G3D::CoordinateFrame& A, const G3D::CoordinateFrame& B, G3D::CoordinateFrame& out);
#if defined(LINK_MATRIX3_GRANTS_MUL_ACCESS)
#pragma float_control(precise, off, push)
void recoveredFrameMultiply(const G3D::CoordinateFrame& A, const G3D::CoordinateFrame& B, G3D::CoordinateFrame& out) {
 G3D::Matrix3::_mul(A.rotation,B.rotation,out.rotation);
 out.translation = A.pointToWorldSpace(B.translation);
}
#pragma float_control(pop)
#endif
}
using namespace RBX;

#if defined(LINK_DUPLICATE_BODIES_ENABLED)
Link::Link():body(NULL) {stateIndex = Body::getNextStateIndex();}
#endif

Link::~Link()
{
}

#if defined(LINK_DUPLICATE_BODIES_ENABLED)
void Link::dirty()
{
	if (body)
	{
		RBXASSERT(body->getLink() == this);
		body->getRoot()->advanceStateIndex();
	}
}
#endif

#if defined(LINK_DUPLICATE_BODIES_ENABLED)
const G3D::CoordinateFrame& Link::getChildInParent() const
{
	int bodyStateIndex = body->getParent()->getStateIndex();

	if (stateIndex != bodyStateIndex)
	{
		computeChildInParent(childInParent);
		stateIndex = bodyStateIndex;
	}
	return childInParent;
}
#endif

#if defined(LINK_DUPLICATE_BODIES_ENABLED)
void RevoluteLink::computeChildInParent(G3D::CoordinateFrame& answer) const
{
	G3D::CoordinateFrame rotatedParentCoord(
		Math::rotateAboutZ(parentCoord.rotation, jointAngle),
		parentCoord.translation);

	recoveredFrameMultiply(rotatedParentCoord, childCoordInverse, answer);
}
#endif

#pragma float_control(pop)
