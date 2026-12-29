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
