// Extents.cpp
// Axis-aligned bounding box math: faces, corners, overlap, frustum test and transforms.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Math.h"
#include "tool/DragUtilities.h"
#include "tool/Dragger.h"
#include "v8datamodel/MouseCommand.h"
#include "v8world/ContactManager.h"

namespace RBX
{
	// Returns the box face nearest to a point.
	NormalId Extents::closestFace(const G3D::Vector3& point)
	{
		NormalId faceId = NORM_X;

		float best = fabs(point.y - high.y);
		float toHighZ = fabs(point.z - high.z);
		float toLowX = fabs(point.x - low.x);
		float toLowY = fabs(point.y - low.y);
		float toLowZ = fabs(point.z - low.z);

		float toHighX = fabs(point.x - high.x);
		if (toHighX > best)
		{
			faceId = NORM_Y;
		}
		else
		{
			best = toHighX;
		}

		if (toHighZ < best)
		{
			best = toHighZ;
			faceId = NORM_Z;
		}

		if (toLowX < best)
		{
			best = toLowX;
			faceId = NORM_X_NEG;
		}

		if (toLowY < best)
		{
			best = toLowY;
			faceId = NORM_Y_NEG;
		}

		if (toLowZ < best)
		{
			faceId = NORM_Z_NEG;
		}

		return faceId;
	}

	G3D::Vector3 Extents::getCorner(int i) const
	{
		return G3D::Vector3(low[0 + 3 * (i / 4)], low[1 + 3 * (i / 2 % 2)], low[2 + 3 * (i % 2)]);
	}

	// Returns the four corners of the given face.
	void Extents::getFaceCorners(
	    NormalId faceId, G3D::Vector3& v0, G3D::Vector3& v1, G3D::Vector3& v2, G3D::Vector3& v3) const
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

	// True if the other box is farther away than the given distance.
	bool Extents::separatedByMoreThan(const Extents& other, float distance) const
	{
		G3D::Vector3 dv(distance, distance, distance);

		Extents thisExpanded(*this);
		thisExpanded.low -= dv;
		thisExpanded.high += dv;

		return !thisExpanded.overlapsOrTouches(other);
	}

	// Returns the center point of a face.
	G3D::Vector3 Extents::faceCenter(NormalId faceId) const
	{
		G3D::Vector3 v = center();

		int i = faceId % 3;
		if (faceId < NORM_X_NEG)
		{
			v[i] = high[i];
		}
		else
		{
			v[i] = low[i];
		}

		return v;
	}

	// True if all eight corners are inside the view frustum.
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

	// Builds a box from two arbitrary corner points.
	Extents Extents::vv(const G3D::Vector3& v0, const G3D::Vector3& v1)
	{
		Extents result;

		result.low = v0.min(v1);
		result.high = v0.max(v1);

		return result;
	}

	// Returns the box that encloses these extents after applying a coordinate frame.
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

	// Returns the plane of a face, with its outward normal.
	G3D::Plane Extents::getPlane(NormalId normalId) const
	{
		G3D::Vector3 point = faceCenter(normalId);
		G3D::Vector3 normal = normalIdToVector3(normalId);

		return G3D::Plane(normal, point);
	}

	// Casts a mouse ray at parts, falling back to the ground plane, to find a hit point.
	bool DragUtilities::hitObjectOrPlane(const ContactManager& contactManager, const G3D::Ray& unitSearchRay,
	    const G3D::Array<Primitive*>* ignorePrims, G3D::Vector3& hit)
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

	void Extents::unionWith(const Extents& other)
	{
		low = low.min(other.low);
		high = high.max(other.high);
	}

	// True if the two boxes intersect or touch.
	bool Extents::overlapsOrTouches(const Extents& other) const
	{
		if ((low.x > other.high.x) || (low.y > other.high.y) || (low.z > other.high.z))
			return false;
		if ((high.y < other.low.y) || (high.x < other.low.x) || (high.z < other.low.z))
			return false;
		return true;
	}

	const Extents& Extents::zero()
	{
		static Extents e(G3D::Vector3::zero(), G3D::Vector3::zero());
		return e;
	}

	const Extents& Extents::negativeInfiniteExtents()
	{
		static Extents e;
		return e;
	}

	// INFERRED: shipped expands Extents::getCorner here.
	static inline G3D::Vector3 cornerOf(const G3D::Vector3* corners, int i)
	{
		return G3D::Vector3(corners[i / 4].x, corners[i / 2 % 2].y, corners[i % 2].z);
	}

	// INFERRED: row-loaded pointToWorldSpace matches shipped register allocation of Extents::express.
	static inline G3D::Vector3 pointToWorldRow(const G3D::CoordinateFrame& cf, const G3D::Vector3& v)
	{
		float m10 = cf.rotation[1][0];
		float m11 = cf.rotation[1][1];
		float m12 = cf.rotation[1][2];
		float t1 = cf.translation[1];
		return G3D::Vector3(
		    cf.rotation[0][0] * v[0] + cf.rotation[0][1] * v[1] + cf.rotation[0][2] * v[2] + cf.translation[0],
		    m10 * v[0] + m11 * v[1] + m12 * v[2] + t1,
		    cf.rotation[2][0] * v[0] + cf.rotation[2][1] * v[1] + cf.rotation[2][2] * v[2] + cf.translation[2]);
	}

	// Returns the box enclosing all eight corners as seen from the other frame.
	Extents Extents::express(const G3D::CoordinateFrame& myFrame, const G3D::CoordinateFrame& expressInFrame)
	{
		G3D::Vector3 minC(Math::inf(), Math::inf(), Math::inf());
		G3D::Vector3 maxC(-Math::inf(), -Math::inf(), -Math::inf());

		for (int i = 0; i < 8; ++i)
		{
			G3D::Vector3 world = pointToWorldRow(myFrame, cornerOf(&low, i));
			G3D::Vector3 inOther = expressInFrame.pointToObjectSpace(world);

			minC = minC.min(inOther);
			maxC = maxC.max(inOther);
		}

		return vv(minC, maxC);
	}
}

#include "util/IndexBox.h"

namespace RBX
{
	const float IndexBox::INDEXBOX_FACE_TO_NORMAL[6][3] = {{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f},
	    {-1.0f, 0.0f, 0.0f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f, -1.0f}};

	const int IndexBox::INDEXBOX_FACE_TO_VERTEX[6][4] = {
	    {1, 0, 2, 3}, {0, 1, 5, 4}, {0, 4, 6, 2}, {4, 5, 7, 6}, {2, 6, 7, 3}, {1, 3, 7, 5}};

	const int IndexBox::INDEXBOX_EDGE_TO_VERTEX_AND_NORMALS[12][4] = {{0, 2, 0, 2}, {2, 3, 0, 4}, {3, 1, 0, 5},
	    {1, 0, 0, 1}, {0, 4, 2, 1}, {2, 6, 4, 2}, {3, 7, 5, 4}, {1, 5, 1, 5}, {6, 4, 3, 2}, {4, 5, 3, 1}, {5, 7, 3, 5},
	    {7, 6, 3, 4}};

	const int IndexBox::INDEXBOX_FACE_EDGE_TO_NORMAL[6][4] = {
	    {1, 2, 4, 5}, {0, 5, 3, 2}, {1, 3, 4, 0}, {1, 5, 4, 2}, {2, 3, 5, 0}, {0, 4, 3, 1}};

	// Fills the eight corners from the minimum and maximum points.
	IndexBox::IndexBox(const G3D::Vector3& min, const G3D::Vector3& max)
	{
		corner[0].x = corner[1].x = corner[2].x = corner[3].x = max.x;
		corner[4].x = corner[5].x = corner[6].x = corner[7].x = min.x;

		corner[0].y = corner[1].y = corner[4].y = corner[5].y = max.y;
		corner[2].y = corner[3].y = corner[6].y = corner[7].y = min.y;

		corner[0].z = corner[2].z = corner[4].z = corner[6].z = max.z;
		corner[1].z = corner[3].z = corner[5].z = corner[7].z = min.z;
	}

	// Returns the four corners of one face.
	void IndexBox::getFaceCorners(int f, G3D::Vector3& v0, G3D::Vector3& v1, G3D::Vector3& v2, G3D::Vector3& v3) const
	{
		v0 = corner[INDEXBOX_FACE_TO_VERTEX[f][0]];
		v1 = corner[INDEXBOX_FACE_TO_VERTEX[f][1]];
		v2 = corner[INDEXBOX_FACE_TO_VERTEX[f][2]];
		v3 = corner[INDEXBOX_FACE_TO_VERTEX[f][3]];
	}
}
