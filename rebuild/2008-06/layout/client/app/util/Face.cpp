// Face.cpp
// Quad face geometry: overlap and containment tests, and brick mesh bevel and bulge shaping.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/PBBMesh.h"
#include "ViewNew/QuadVolumeFace.h"
#include "ViewNew/BrickMesh.h"
#include "util/Face.h"
#include "util/Math.h"

namespace RBX
{
	namespace ViewNew
	{
		class Face
		{
		protected:
			G3D::Vector2 perturbation;
			bool bulge[2];

		public:
			// Picks random normal perturbation and bulge flags for one face.
			Face()
			{
				perturbation.x = G3D::uniformRandom(-BrickMesh::normalPerturbation, BrickMesh::normalPerturbation);
				perturbation.y = G3D::uniformRandom(-BrickMesh::normalPerturbation, BrickMesh::normalPerturbation);
				bulge[0] = G3D::uniformRandom() > 0.5f;
				bulge[1] = G3D::uniformRandom() > 0.5f;
			}

			// Pulls the vertex in by the bevel and tilts its normal where the face bulges.
			void operator()(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2&, const G3D::Vector3& size,
			    const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
					vertex.x -= BrickMesh::bevel;
				else
					vertex.x += BrickMesh::bevel;
				if (vertex.y > 0)
					vertex.y -= BrickMesh::bevel;
				else
					vertex.y += BrickMesh::bevel;
				for (int i = 0; i < 2; ++i)
				{
					if (bulge[i])
						normal[i] = vertex[i] / size[i] * perturbation[i];
					else
						normal[i] = perturbation[i];
				}
			}
		};

		class Side : public Face
		{
		public:
			// Bevels the vertex in x and z and tilts its normal where the face bulges.
			void operator()(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2&, const G3D::Vector3& size,
			    const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
					vertex.x -= BrickMesh::bevel;
				else
					vertex.x += BrickMesh::bevel;
				vertex.z -= BrickMesh::bevel;
				for (int i = 0; i < 2; ++i)
				{
					if (bulge[i])
						normal[i] = vertex[i] / size[i] * perturbation[i];
					else
						normal[i] = perturbation[i];
				}
			}
		};

		// Splits the box into one to four strips per axis based on its size.
		PBBBuilder::PBBBuilder(G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& level, G3D::Vector3 size,
		    RenderSurfaceTypes surfaceTypes)
		    : LevelBuilder(level, size, surfaceTypes)
		{
			strips.x = std::max<int>(1, size.x / 6.0f);
			strips.y = std::max<int>(1, size.y / 6.0f);
			strips.z = std::max<int>(1, size.z / 6.0f);
			strips.x = std::min<int>(4, strips.x);
			strips.y = std::min<int>(4, strips.y);
			strips.z = std::min<int>(4, strips.z);
		}

		void PBBBuilder::buildTop(Purpose purpose)
		{
			Face deform;
			buildFace<NORM_Y>(deform, G3D::Vector2int16(1, 1), purpose);
		}

		void PBBBuilder::buildBottom(Purpose purpose)
		{
			Face deform;
			buildFace<NORM_Y_NEG>(deform, G3D::Vector2int16(1, 1), purpose);
		}

		void PBBBuilder::buildLeft(Purpose purpose)
		{
			Side deform;
			buildFace<NORM_X_NEG>(deform, G3D::Vector2int16(1, 1), purpose);
		}

		void PBBBuilder::buildRight(Purpose purpose)
		{
			Side deform;
			buildFace<NORM_X>(deform, G3D::Vector2int16(1, 1), purpose);
		}

		void PBBBuilder::buildFront(Purpose purpose)
		{
			Side deform;
			buildFace<NORM_Z_NEG>(deform, G3D::Vector2int16(1, 1), purpose);
		}

		void PBBBuilder::buildBack(Purpose purpose)
		{
			Side deform;
			buildFace<NORM_Z>(deform, G3D::Vector2int16(1, 1), purpose);
		}
	}

	const G3D::Vector3& Face::operator[](int i) const
	{
		return (&c0)[i];
	}

	G3D::Vector3& Face::operator[](int i)
	{
		return (&c0)[i];
	}

	// Snaps all four corners to the grid.
	void Face::snapToGrid(float grid)
	{
		for (int i = 0; i < 4; ++i)
		{
			G3D::Vector3& v = (*this)[i];
			v = Math::toGrid(v, grid);
		}
	}

	// True when each face, projected onto the other, overlaps it within a distance tolerance.
	bool Face::overlapWithinPlanes(const Face& f0, const Face& f1, float tolerance)
	{
		for (int i = 0; i < 2; ++i)
		{
			const Face& face = i == 0 ? f0 : f1;
			const Face& otherFace = i == 0 ? f1 : f0;

			G3D::Plane plane(face.c0, face.c1, face.c3);

			G3D::Vector3 normal;
			float distance;
			plane.getEquation(normal, distance);

			Face overlap = otherFace.projectOverlapOnMe(face);

			for (int j = 0; j < 4; ++j)
			{
				if (fabs(overlap[j].dot(normal) + distance) > tolerance)
					return false;
			}
		}

		return true;
	}

	// True if the point lies within the face's outline extruded along its normal.
	bool Face::fuzzyContainsInExtrusion(const G3D::Vector3& point, float tolerance) const
	{
		RBXASSERT(tolerance >= 0.0);

		for (int i = 0; i < 4; ++i)
		{
			const G3D::Vector3& start = (*this)[i];
			const G3D::Vector3& end = (*this)[(i + 1) % 4];

			if ((end - start).dot(point - start) < -tolerance)
				return false;
		}

		return true;
	}

	// Finds the range of the corners' distances along a normal from a point.
	void Face::minMax(const G3D::Vector3& point, const G3D::Vector3& normal, float& min, float& max) const
	{
		min = 1.0e10;
		max = -1.0e10;

		for (int i = 0; i < 4; ++i)
		{
			const G3D::Vector3& v = (*this)[i];
			float offset = (v - point).dot(normal);
			min = std::min(min, offset);
			max = std::max(max, offset);
		}
	}

	// True if two faces overlap along both axes by at least the given amount.
	bool Face::hasOverlap(const Face& f0, const Face& f1, float byAtLeast)
	{
		for (int i = 0; i < 2; ++i)
		{
			G3D::Vector3 axis = f0.getAxis(i);

			float f0min, f0max, f1min, f1max;
			f0.minMax(f0.c0, axis, f0min, f0max);
			f1.minMax(f0.c0, axis, f1min, f1max);

			if (f1max - byAtLeast < f0min || f0max < f1min + byAtLeast)
				return false;
		}

		return true;
	}

	// True if every corner of one face is within tolerance of a corner of the other.
	bool Face::cornersAligned(const Face& f0, const Face& f1, float tolerance)
	{
		RBXASSERT(tolerance > 0.0);

		float toleranceSquared = tolerance * tolerance;

		for (int i = 0; i < 4; ++i)
		{
			bool aligned = false;

			for (int j = 0; j < 4; ++j)
			{
				const G3D::Vector3& v1 = f0[i];
				const G3D::Vector3& v2 = f1[j];

				if ((v1 - v2).squaredMagnitude() < toleranceSquared)
				{
					aligned = true;
					break;
				}
			}

			if (!aligned)
				return false;
		}

		return true;
	}

	// Returns the part of the other face that overlaps this one, expressed on this face.
	Face Face::projectOverlapOnMe(const Face& other) const
	{
		float f0min, f0max, f1min, f1max;
		float minL[2];
		float maxL[2];
		G3D::Vector3 normal[2] = {getAxis(0), getAxis(1)};

		for (int i = 0; i < 2; ++i)
		{
			minMax(c0, normal[i], f0min, f0max);
			other.minMax(c0, normal[i], f1min, f1max);

			minL[i] = std::max(f0min, f1min);
			maxL[i] = std::min(f0max, f1max);
		}

		return Face(normal[0] * minL[0] + normal[1] * minL[1] + c0, normal[0] * minL[0] + normal[1] * maxL[1] + c0,
		    normal[0] * maxL[0] + normal[1] * maxL[1] + c0, normal[0] * maxL[0] + normal[1] * minL[1] + c0);
	}

	// Builds a face from one side of a bounding box.
	Face Face::fromExtentsSide(const Extents& e, NormalId faceId)
	{
		Face face;
		e.getFaceCorners(faceId, face.c0, face.c1, face.c2, face.c3);
		return face;
	}

	// Returns the face transformed into world space.
	Face Face::toWorldSpace(const G3D::CoordinateFrame& objectCoord) const
	{
		Face face;
		for (int i = 0; i < 4; ++i)
		{
			face[i] = objectCoord.pointToWorldSpace((*this)[i]);
		}
		return face;
	}

	// Returns the face transformed into the given object's space.
	Face Face::toObjectSpace(const G3D::CoordinateFrame& objectCoord) const
	{
		Face face;
		for (int i = 0; i < 4; ++i)
		{
			face[i] = objectCoord.pointToObjectSpace((*this)[i]);
		}
		return face;
	}
}

#include "util/Rect.h"

namespace RBX
{
	G3D::Vector2 Rect::positionPoint(Location xLocation, Location yLocation) const
	{
		G3D::Vector2 point = center();

		switch (xLocation)
		{
			case LEFT:
				point.x = low.x;
				break;
			case RIGHT:
				point.x = high.x;
				break;
		}

		switch (yLocation)
		{
			case TOP:
				point.y = low.y;
				break;
			case BOTTOM:
				point.y = high.y;
				break;
			case CENTER:
				return point;
		}

		return point;
	}

	// Converts a point offset into a position measured from the chosen edges or centre of the rect.
	G3D::Vector2 Rect::positionPoint(const G3D::Vector2& point, Location xLocation, Location yLocation) const
	{
		G3D::Vector2 answer;

		switch (xLocation)
		{
			case LEFT:
				answer.x = point.x + low.x;
				break;
			case RIGHT:
				answer.x = high.x - point.x;
				break;
		}

		switch (yLocation)
		{
			case TOP:
				answer.y = point.y + low.y;
				break;
			case BOTTOM:
				answer.y = high.y - point.y;
				break;
		}

		return answer;
	}

	// Returns the child rect repositioned inside this rect at the chosen horizontal and vertical spots.
	Rect Rect::positionChild(const Rect& child, Location xLocation, Location yLocation) const
	{
		G3D::Vector2 newLow;
		G3D::Vector2 childSize = child.size();

		switch (xLocation)
		{
			case LEFT:
				newLow.x = low.x;
				break;
			case RIGHT:
				newLow.x = high.x - childSize.x;
				break;
			case CENTER:
				newLow.x = (high.x - childSize.x) * 0.5f;
				break;
		}

		switch (yLocation)
		{
			case TOP:
				newLow.y = low.y;
				break;
			case BOTTOM:
				newLow.y = high.y - childSize.y;
				break;
			case CENTER:
				newLow.y = (high.y - childSize.y) * 0.5f;
				break;
		}

		return fromLowSize(newLow, childSize);
	}

	// std::min/std::max select by reference.
	void Rect::unionWith(const Rect& other)
	{
		low.x = std::min(low.x, other.low.x);
		low.y = std::min(low.y, other.low.y);
		high.x = std::max(high.x, other.high.x);
		high.y = std::max(high.y, other.high.y);
	}
}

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
