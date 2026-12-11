// =============================================================================
// Face__Face.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Face__Face.cpp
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

#undef _RELEASEASSERT   // the 2008 Face bodies carry no release asserts (fuzzyContainsInExtrusion 00649830, cornersAligned 006498b0, getAxis)
#include "util/Face.h"
#include "util/Math.h"

namespace RBX
{
	const G3D::Vector3& Face::operator[](int i) const
	{
		return ((G3D::Vector3*)this)[i];
	}

	G3D::Vector3& Face::operator[](int i)
	{
		return ((G3D::Vector3*)this)[i];
	}

	void Face::snapToGrid(float grid)
	{
		for (int i = 0; i < 4; ++i)
		{
			G3D::Vector3& v = (*this)[i];
			v = Math::toGrid(v, grid);
		}
	}

	bool Face::overlapWithinPlanes(const Face& f0, const Face& f1, float tolerance)
	{
		for (int i = 0; i < 2; ++i)
		{
			const Face& face = i == 0 ? f0 : f1;
			const Face& otherFace = i == 0 ? f1 : f0;

			G3D::Plane p0(face.c0, face.c1, face.c3);

			G3D::Vector3 normal;
			float distance;
			p0.getEquation(normal, distance);

			Face overlapOn1 = otherFace.projectOverlapOnMe(face);

			for (int j = 0; j < 4; ++j)
			{
				if (fabs(overlapOn1[j].dot(normal) + distance) > tolerance)
					return false;
			}
		}

		return true;
	}

	bool Face::fuzzyContainsInExtrusion(const G3D::Vector3& point, float tolerance) const
	{
		RBXASSERT(tolerance >= 0.0);

		for (int i = 0; i < 4; ++i)
		{
			const G3D::Vector3& v1 = (*this)[i];
			const G3D::Vector3& v2 = (*this)[(i + 1) % 4];

			if ((v2 - v1).dot(point - v1) < -tolerance)
				return false;
		}

		return true;
	}

	void Face::minMax(const G3D::Vector3& point, const G3D::Vector3& normal, float& min, float& max) const
	{
		min = 1.0e10;
		max = -1.0e10;

		for (int i = 0; i < 4; ++i)
		{
			const G3D::Vector3& v = (*this)[i];
			float temp = (v - point).dot(normal);
			min = G3D::min(min, temp);
			max = G3D::max(max, temp);
		}
	}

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

	bool Face::cornersAligned(const Face& f0, const Face& f1, float tolerance)
	{
		RBXASSERT(tolerance > 0.0);

		float toleranceSquared = tolerance*tolerance;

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

	Face Face::projectOverlapOnMe(const Face& other) const
	{
		G3D::Vector3 normal = getU();
		G3D::Vector3 v2 = getV();

		float minL[2];
		float maxL[2];
		for (int i = 0; i < 2; ++i)
		{
			float f0min, f0max;
			this->minMax(this->c0, normal, f0min, f0max);

			float f1min, f1max;
			other.minMax(this->c0, normal, f1min, f1max);

			minL[i] = G3D::min(f0min, f1min);
			maxL[i] = G3D::max(f0max, f1max);
		}

		return Face(
			(normal * minL[1]) + (v2 * minL[1]) + this->c0,
			(normal * minL[1]) + (v2 * minL[0]) + this->c0,
			(normal * maxL[1]) + (v2 * minL[0]) + this->c0,
			(normal * maxL[1]) + (v2 * minL[1]) + this->c0);
	}

	Face Face::fromExtentsSide(const Extents& e, NormalId faceId)
	{
		Face face;
		e.getFaceCorners(faceId, face.c0, face.c1, face.c2, face.c3);
		return face;
	}

	Face Face::toWorldSpace(const G3D::CoordinateFrame& objectCoord) const
	{
		Face face;
		for (int i = 0; i < 4; ++i)
		{
			face[i] = objectCoord.pointToWorldSpace((*this)[i]);
		}
		return face;
	}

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
