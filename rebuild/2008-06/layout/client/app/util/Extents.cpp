// =============================================================================
// Extents.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Extents.cpp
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

#include "util/Extents.h"
#include "util/Math.h"

namespace RBX
{
	NormalId Extents::closestFace(const G3D::Vector3& point)
	{
		NormalId faceId = NORM_X;

		float hy = fabs(point.y - this->high.y);
		float hz = fabs(point.z - this->high.z);
		float lx = fabs(point.x - this->low.x);
		float ly = fabs(point.y - this->low.y);
		float lz = fabs(point.z - this->low.z);

		float hx = fabs(point.x - this->high.x);
		if (hx > hy)
		{
			faceId = NORM_Y;
		}
		else
		{
			hy = hx;
		}

		if (hz < hy)
		{
			hy = hz;
			faceId = NORM_Z;
		}

		if (lx < hy)
		{
			hy = lx;
			faceId = NORM_X_NEG;
		}

		if (ly < hy)
		{
			hy = ly;
			faceId = NORM_Y_NEG;
		}

		if (lz < hy)
		{
			faceId = NORM_Z_NEG;
		}

		return faceId;
	}

	G3D::Vector3 Extents::getCorner(int i) const
	{
		return G3D::Vector3(
			this->low[0 + 3 * (i / 4)],
			this->low[1 + 3 * (i / 2 % 2)],
			this->low[2 + 3 * (i % 2)]
		);
	}

	void Extents::getFaceCorners(NormalId faceId, G3D::Vector3& v0, G3D::Vector3& v1, G3D::Vector3& v2, G3D::Vector3& v3) const
	{
		switch (faceId)
		{
		case NORM_X:
			v0 = getCorner(4);
			v1 = getCorner(6);
			v2 = getCorner(7);
			v3 = getCorner(5);
			break;
		case NORM_Y:
			v0 = getCorner(2);
			v1 = getCorner(3);
			v2 = getCorner(7);
			v3 = getCorner(6);
			break;
		case NORM_Z:
			v0 = getCorner(1);
			v1 = getCorner(5);
			v2 = getCorner(7);
			v3 = getCorner(3);
			break;
		case NORM_X_NEG:
			v0 = getCorner(0);
			v1 = getCorner(1);
			v2 = getCorner(3);
			v3 = getCorner(2);
			break;
		case NORM_Y_NEG:
			v0 = getCorner(0);
			v1 = getCorner(4);
			v2 = getCorner(5);
			v3 = getCorner(1);
			break;
		case NORM_Z_NEG:
			v0 = getCorner(0);
			v1 = getCorner(2);
			v2 = getCorner(6);
			v3 = getCorner(4);
			break;
		}
	}

	bool Extents::separatedByMoreThan(const Extents& other, float distance) const
	{
		G3D::Vector3 dv(distance, distance, distance);

		Extents thisExpanded(*this);
		thisExpanded.low -= dv;
		thisExpanded.high += dv;

		return !thisExpanded.overlapsOrTouches(other);
	}

	G3D::Vector3 Extents::faceCenter(NormalId faceId) const
	{
		G3D::Vector3 v = this->center();

		int i = faceId % 3;
		if (faceId < NORM_X_NEG)
		{
			v[i] = this->high[i];
		}
		else
		{
			v[i] = this->low[i];
		}

		return v;
	}

	bool Extents::containedByFrustum(const G3D::GCamera::Frustum& frustum) const
	{
		for (int i = 0; i < frustum.faceArray.size(); i++)
		{
			const G3D::Plane& plane = (frustum.faceArray.getCArray() + i)->plane;
			for (int j = 0; j < 8; j++)
			{
				G3D::Vector3 corner = getCorner(j);
				if (!plane.halfSpaceContains(corner))
				{
					return false;
				}
			}
		}

		return true;
	}

	Extents Extents::vv(const G3D::Vector3& v0, const G3D::Vector3& v1)
	{
		Extents result;

		result.low = v0.min(v1);
		result.high = v0.max(v1);

		return result;
	}

	Extents Extents::express(const G3D::CoordinateFrame& myFrame, const G3D::CoordinateFrame& expressInFrame)
	{
		G3D::Vector3 minC(Math::inf(), Math::inf(), Math::inf());
		G3D::Vector3 maxC(-Math::inf(), -Math::inf(), -Math::inf());

		for (int i = 0; i < 8; i++)
		{
			G3D::Vector3 inOther = expressInFrame.pointToObjectSpace(myFrame.pointToWorldSpace(getCorner(i)));

			minC = minC.min(inOther);
			maxC = maxC.max(inOther);
		}

		return vv(minC, maxC);
	}

	Extents Extents::toWorldSpace(const G3D::CoordinateFrame& localCoord)
	{
		G3D::Vector3 minC(Math::inf(), Math::inf(), Math::inf());
		G3D::Vector3 maxC(-Math::inf(), -Math::inf(), -Math::inf());

		for (int i = 0; i < 8; i++)
		{
			G3D::Vector3 corner = getCorner(i);
			G3D::Vector3 world = localCoord.pointToWorldSpace(corner);

			minC = minC.min(world);
			maxC = maxC.max(world);
		}

		return vv(minC, maxC);
	}

	G3D::Plane Extents::getPlane(NormalId normalId) const
	{
		G3D::Vector3 point = faceCenter(normalId);
		G3D::Vector3 normal = normalIdToVector3(normalId);

		return G3D::Plane(normal, point);
	}
}

#include "tool/DragUtilities.h"
#include "tool/Dragger.h"
#include "v8datamodel/MouseCommand.h"
#include "v8world/ContactManager.h"
#include <G3D/Plane.h>

namespace RBX
{
	bool DragUtilities::hitObjectOrPlane(const ContactManager& contactManager, const G3D::Ray& unitSearchRay, const G3D::Array<Primitive*>* ignorePrims, G3D::Vector3& hit)
	{
		G3D::Ray ray = MouseCommand::getSearchRay(unitSearchRay);

		if (!contactManager.getHit(ray, toConstPrimitives(ignorePrims), NULL, hit))
		{
			if (!Math::intersectRayPlane(ray, G3D::Plane(G3D::Vector3::unitY(), G3D::Vector3::zero()), hit))
			{
				hit = G3D::Vector3::zero();
				return false;
			}
		}

		hit = Dragger::toGrid(hit);

		return true;
	}
}

namespace RBX
{
	void Extents::unionWith(const Extents& other)
	{
		low = low.min(other.low);
		high = high.max(other.high);
	}

	bool Extents::overlapsOrTouches(const Extents& other) const
	{
		if ((low.x > other.high.x) || (low.y > other.high.y) || (low.z > other.high.z))
			return false;
		if ((high.y < other.low.y) || (high.x < other.low.x) || (high.z < other.low.z))
			return false;
		return true;
	}
}
