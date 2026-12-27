// Math.cpp
// Math helpers for vectors, matrices, angles, rays, quaternions and fuzzy comparison.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
#undef _RELEASEASSERT
#include "util/Math.h"
#include "util/Debug.h"
#include "util/Quaternion.h"
#include "RenderLib/SceneManager2008.h"
#define LODWORD(x) (*(DWORD*)(&x))

namespace RBX
{
	bool Math::isDenormal(float f) // 005dd7b0
	{
		return (LODWORD(f) & 0x7F800000) == 0 && (LODWORD(f) & 0x7FFFFF) != 0;
	}

	bool Math::isNanInfDenorm(float f) // 005dd7d0
	{
		return f == std::numeric_limits<float>::infinity() || f == -std::numeric_limits<float>::infinity() ||
		       f == std::numeric_limits<float>::quiet_NaN() || f == std::numeric_limits<float>::signaling_NaN();
	}

	bool Math::isNanInfDenormVector3(const G3D::Vector3& v) // 005dd860
	{
		return Math::isNanInfDenorm(v.x) || Math::isNanInfDenorm(v.y) || Math::isNanInfDenorm(v.z);
	}

	// 005dd820
	static bool isInvalid(float f)
	{
		return Math::isNanInfDenorm(f) || Math::isDenormal(f);
	}

	bool Math::isInvalidVector3(const G3D::Vector3& v) // 005dd8b0
	{
		return isInvalid(v.x) || isInvalid(v.y) || isInvalid(v.z);
	}

	// Zeroes any denormal components and reports whether it changed anything.
	bool Math::fixDenorm(G3D::Vector3& v) // 005dd940
	{
		bool fixed = false;

		float x = v.x;
		if (Math::isDenormal(x))
		{
			v.x = 0;
			fixed = true;
		}

		float y = v.y;
		if (Math::isDenormal(y))
		{
			v.y = 0;
			fixed = true;
		}

		float z = v.z;
		if (Math::isDenormal(z))
		{
			v.z = 0;
			fixed = true;
		}

		return fixed;
	}

	// True if the camera frame's rotation and position values are within sane limits.
	bool Math::legalCameraCoord(const G3D::CoordinateFrame& c) // 005dd9b0
	{
		int i = 0;
		const float* transMatArr = (const float*)c.translation;
		const float* rotMatArr = (const float*)c.rotation;
		for (; i < 3; i++, transMatArr++, rotMatArr += 4)
		{
			float rotValue = *rotMatArr;
			for (int j = 0; j < 3; j++)
			{
				if (!(rotValue > -1.2f && rotValue < 1.2f))
					return false;
			}
			float transValue = *transMatArr;
			if (!(transValue > -1000000.0f && transValue < 1000000.0f))
				return false;
		}
		return true;
	}

	const float& segSizeRadians()
	{
		static float ssr = Math::twoPi() / 256;
		return ssr;
	}

	float Math::rotationFromByte(unsigned char byteAngle) // 005dda30
	{
		float byteAngleFloat = byteAngle;
		return byteAngleFloat * segSizeRadians() - pi();
	}

	// Shifts an inertia tensor from the centre of mass to another point.
	G3D::Matrix3 Math::getIWorldAtPoint(const G3D::Vector3& cofmPos, const G3D::Vector3& worldPos,
	    const G3D::Matrix3& iWorldAtCofm, float mass) // 005dda70
	{
		G3D::Vector3 delta = worldPos - cofmPos;
		float deltaXSquared = delta.x * delta.x;
		float deltaYSquared = delta.y * delta.y;
		float deltaZSquared = delta.z * delta.z;
		float deltaYX = delta.y * delta.x;
		float deltaZX = delta.z * delta.x;
		float deltaZY = delta.z * delta.y;

		return iWorldAtCofm + mass * G3D::Matrix3(deltaZSquared + deltaYSquared, -deltaYX, -deltaZX, -deltaYX,
		                                 deltaZSquared + deltaXSquared, -deltaZY, -deltaZX, -deltaZY,
		                                 deltaYSquared + deltaXSquared);
	}

	G3D::Matrix3 Math::momentToObjectSpace(const G3D::Matrix3& iWorld, const G3D::Matrix3& bodyRotation) // 005ddb30
	{
		return bodyRotation.transpose() * iWorld * bodyRotation;
	}

	G3D::Matrix3 Math::momentToWorldSpace(const G3D::Matrix3& iBody, const G3D::Matrix3& bodyRotation) // 005ddb70
	{
		return (bodyRotation * iBody) * bodyRotation.transpose();
	}

	G3D::Vector3 Math::toDiagonal(const G3D::Matrix3& m) // 005ddbb0
	{
		return G3D::Vector3(m[0][0], m[1][1], m[2][2]);
	}

	G3D::Matrix3 Math::fromDiagonal(const G3D::Vector3& v) // 005ddbd0
	{
		return G3D::Matrix3(v.x, 0, 0, 0, v.y, 0, 0, 0, v.z);
	}

	// True if every matrix entry is 0, 1 or -1.
	bool Math::isAxisAligned(const G3D::Matrix3& matrix) // 005ddc20
	{
		for (int i = 0; i < 3; ++i)
		{
			for (int j = 0; j < 3; ++j)
			{
				float f = matrix[i][j];
				if (f != 0 && f != 1 && f != -1)
					return false;
			}
		}

		return true;
	}

	int Math::getOrientId(const G3D::Matrix3& matrix) // 005ddc90
	{
		NormalId ColumnNormId = Vector3ToNormalId(matrix.getColumn(0));
		return Vector3ToNormalId(matrix.getColumn(1)) + 6 * ColumnNormId;
	}

	// Builds an axis-aligned rotation matrix from an orientation id.
	void Math::idToMatrix3(int orientId, G3D::Matrix3& matrix) // 005ddce0
	{
		NormalId norm1 = intToNormalId(orientId / 6);
		NormalId norm2 = intToNormalId(orientId % 6);
		G3D::Vector3 norm1Vec3 = normalIdToVector3(norm1);
		G3D::Vector3 norm2Vec3 = normalIdToVector3(norm2);
		G3D::Vector3 cross = norm1Vec3.cross(norm2Vec3);
		matrix.setColumn(0, norm1Vec3);
		matrix.setColumn(1, norm2Vec3);
		matrix.setColumn(2, cross);
	}

	// Turns a frame slightly about its vertical axis.
	void Math::rotateAboutYLocal(G3D::CoordinateFrame& frame, float amount) // 005df0c0
	{
		G3D::Vector3 look = frame.lookVector();
		G3D::Vector3 side(look.z, look.y, -look.x);
		frame.lookAt(frame.translation + (look + amount * side));
	}

	void Math::rotateAboutYGlobal(G3D::CoordinateFrame& frame, float radians) // 005df140
	{
		G3D::Matrix3 rotation = G3D::Matrix3::fromAxisAngle(G3D::Vector3::unitY(), radians);
		frame.rotation = rotation * frame.rotation;
	}

	// Rotates a matrix about the Z axis.
	G3D::Matrix3 Math::rotateAboutZ(const G3D::Matrix3& matrix, float radians) // 005dddc0
	{
		G3D::Matrix3 m(G3D::Matrix3::identity());
		float sinR = sin(radians);
		float cosR = cos(radians);

		m.setColumn(0, G3D::Vector3(cosR, sinR, 0));
		m.setColumn(1, G3D::Vector3(-sinR, cosR, 0));

		return matrix * m;
	}

	// Snaps a rotation matrix to the closest set of world axes.
	G3D::Matrix3 Math::snapToAxes(const G3D::Matrix3& align) // 005dde50
	{
		G3D::Matrix3 dots;
		float best = 0.0f;
		int bestRow = -1;
		int bestColumn = -1;

		for (int i = 0; i < 3; i++)
		{
			G3D::Vector3 column = align.getColumn(i);
			for (int j = 0; j < 3; j++)
			{
				float product = G3D::Matrix3::identity().getColumn(j).dot(column);
				dots[i][j] = product;
				if (fabs(product) > fabs(best))
				{
					bestRow = i;
					bestColumn = j;
					best = product;
				}
			}
		}

		G3D::Vector3 bestAxis = G3D::Matrix3::identity().getColumn(bestColumn);
		if (best < 0.0f)
		{
			bestAxis *= -1.0f;
		}

		int secondRow = -1;
		int secondColumn = -1;
		float secondBest = 0.0f;

		for (int i = 0; i < 3; i++)
		{
			if (i != bestRow)
			{
				for (int j = 0; j < 3; j++)
				{
					if (j != bestColumn)
					{
						if (fabs(dots[i][j]) > fabs(secondBest))
						{
							secondBest = dots[i][j];
							secondRow = i;
							secondColumn = j;
						}
					}
				}
			}
		}

		G3D::Vector3 secondAxis = G3D::Matrix3::identity().getColumn(secondColumn);
		if (secondBest < 0.0f)
		{
			secondAxis *= -1.0f;
		}

		int thirdRow = 3 - secondRow - bestRow;
		int thirdColumn = 3 - secondColumn - bestColumn;
		G3D::Vector3 thirdAxis = G3D::Matrix3::identity().getColumn(thirdColumn);
		if (dots[thirdRow][thirdColumn] < 0.0f)
		{
			thirdAxis *= -1.0f;
		}

		G3D::Matrix3 result;
		result.setColumn(bestRow, bestAxis);
		result.setColumn(secondRow, secondAxis);
		result.setColumn(thirdRow, thirdAxis);
		return result;
	}

	G3D::Vector3 Math::iRoundVector3(const G3D::Vector3& point) // 005de090
	{
		return G3D::Vector3(Math::iRound(point.x), Math::iRound(point.y), Math::iRound(point.z));
	}

	// Returns the angle of a 2D vector from the X axis, from 0 to two pi.
	float Math::angleToE0(const G3D::Vector2& v) // 005de0f0
	{
		G3D::Vector2 copy(v);
		copy.unitize();

		float f = acos(copy.x);
		if (copy.y < 0)
			return 2 * pi() - f; // 0x40c90fdb at 0083db44 (2 * pi()), not twoPi() 0x40c90fda
		return f;
	}

	// Returns the angle between two unit vectors, clamped against rounding.
	float Math::angle(const G3D::Vector3& v0, const G3D::Vector3& v1) // 005de140
	{
		float f = v0.z * v1.z + v0.y * v1.y + v0.x * v1.x;
		if (f >= 1)
			return 0;
		if (f <= -1)
			return pi();
		return acos(f);
	}

	// 005de190 has no evidence name; elevationAngle is the util/Math.h float(const Vector3&) member whose body fits
	// (asin of y, clamped to +-pi/2 with float constants 0081e374 / 0081e370; callers 005cc083 / 005cc8d9)
	float Math::elevationAngle(const G3D::Vector3& v) // 005de190
	{
		if (v.y >= 1)
			return piHalf();
		if (v.y <= -1)
			return -piHalf();
		return asin(v.y);
	}

	// Compares two vectors component by component within a tolerance.
	bool Math::fuzzyEq(const G3D::Vector3& v0, const G3D::Vector3& v1, float epsilon) // 005de1d0
	{
		for (int i = 0; i < 3; i++)
		{
			if (!Math::fuzzyEq(v0[i], v1[i], epsilon))
				return false;
		}

		return true;
	}

	// Compares two matrices entry by entry within a tolerance.
	bool Math::fuzzyEq(const G3D::Matrix3& m0, const G3D::Matrix3& m1, float epsilon) // 005de230
	{
		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				if (!Math::fuzzyEq(m0[i][j], m1[i][j], epsilon))
					return false;
			}
		}

		return true;
	}

	// Compares two coordinate frames with separate position and rotation tolerances.
	bool Math::fuzzyEq(
	    const G3D::CoordinateFrame& c0, const G3D::CoordinateFrame& c1, float epsT, float epsR) // 005de2a0
	{
		bool tRes = Math::fuzzyEq(c0.translation, c1.translation, epsT);
		if (!tRes)
			return false;

		bool rRes = Math::fuzzyEq(c0.rotation, c1.rotation, epsR);
		return rRes ? true : false;
	}

	// Compares two floats with a tolerance relative to their size.
	bool Math::fuzzyEq(float f0, float f1, float epsilon) // inlined into 005de1d0 / 005de230
	{
		float num1 = fabs(f0) + 1;
		float num2 = fabs(f0 - f1);

		return (f0 == f1 || num2 <= num1 * epsilon);
	}

	// Returns the axis permutation and signs of one rotation that best match a target rotation.
	G3D::Matrix3 Math::alignAxesClosest(const G3D::Matrix3& align, const G3D::Matrix3& target) // 005de2f0
	{
		float dots[3][3];
		int maxI = -1, maxJ = -1;
		float maxDot = 0.0f;

		for (int i = 0; i < 3; i++)
		{
			G3D::Vector3 aAxis = align.getColumn(i);
			for (int j = 0; j < 3; j++)
			{
				G3D::Vector3 tAxis = target.getColumn(j);
				float atDot = aAxis.dot(tAxis);
				dots[i][j] = atDot;

				if (fabs(atDot) > fabs(maxDot))
				{
					maxI = i;
					maxJ = j;
					maxDot = atDot;
				}
			}
		}

		float mult = (maxDot >= 0.0f) ? 1.0f : -1.0f;
		G3D::Vector3 bestV = align.getColumn(maxI) * mult;

		float maxDot1 = 0.0f;
		int maxI1 = -1, maxJ1 = -1;

		for (int i = 0; i < 3; i++)
		{
			if (i != maxI)
				for (int j = 0; j < 3; j++)
				{
					if (j != maxJ && fabs(dots[i][j]) > fabs(maxDot1))
					{
						maxDot1 = dots[i][j];
						maxI1 = i;
						maxJ1 = j;
					}
				}
		}

		float mult1 = (maxDot1 >= 0.0f) ? 1.0f : -1.0f;
		G3D::Vector3 secondV = align.getColumn(maxI1) * mult1;

		int maxI2 = (3 - maxI1) - maxI;
		int maxJ2 = (3 - maxJ1) - maxJ;

		float maxDot2 = dots[maxI2][maxJ2];
		float mult2 = (maxDot2 >= 0.0f) ? 1.0f : -1.0f;

		G3D::Vector3 thirdV = align.getColumn(maxI2) * mult2;

		G3D::Matrix3 result;
		result.setColumn(maxJ, bestV);
		result.setColumn(maxJ1, secondV);
		result.setColumn(maxJ2, thirdV);

		return result;
	}

	// Returns which face of an object points closest to a world direction.
	NormalId Math::getClosestObjectNormalId(const G3D::Vector3& worldV, const G3D::Matrix3& objectR) // 005de560
	{
		G3D::Vector3 worldObjMul = worldV * objectR;
		float absX = fabs(worldObjMul.x);
		float absY = fabs(worldObjMul.y);
		float absZ = fabs(worldObjMul.z);
		if (absX > absY)
		{
			if (absX > absZ)
			{
				return worldObjMul.x > 0 ? NORM_X : NORM_X_NEG;
			}
			else
			{
				return worldObjMul.z > 0 ? NORM_Z : NORM_Z_NEG;
			}
		}
		else if (absY > absZ)
		{
			return worldObjMul.y > 0 ? NORM_Y : NORM_Y_NEG;
		}
		return worldObjMul.z > 0 ? NORM_Z : NORM_Z_NEG;
	}

	G3D::Vector3 Math::vector3Abs(const G3D::Vector3& v) // 005de630
	{
		return G3D::Vector3(fabs(v.x), fabs(v.y), fabs(v.z));
	}

	float Math::getHeading(const G3D::Vector3& look) // 005de650
	{
		return atan2(-look.x, -look.z);
	}

	// Returns the pitch angle of a look vector, clamped at straight up and down.
	float Math::getElevation(const G3D::Vector3& look)
	{
		if (look.y >= 1.0f)
			return (float)G3D_HALF_PI;
		if (look.y <= -1.0f)
			return (float)-G3D_HALF_PI;
		return asin(look.y);
	}

	// INFERRED: inlined below without the range checks of getElevation.
	static inline float elevationOf(const G3D::Vector3& look)
	{
		return asin(look.y);
	}

	// Extracts heading and elevation angles from a frame's look vector.
	void Math::getHeadingElevation(const G3D::CoordinateFrame& c, float& heading, float& elevation) // 005de660
	{
		G3D::Vector3 lookVector = c.getLookVector();

		heading = Math::getHeading(lookVector);
		elevation = elevationOf(lookVector);
	}

	// Aims a frame using heading and elevation angles.
	void Math::setHeadingElevation(G3D::CoordinateFrame& c, float heading, float elevation) // 005de6c0
	{
		float Y = sin(elevation);
		float unk = sqrtf(1 - Y * Y);
		float X = -(sin(heading) * unk);
		float Z = -(unk * cos(heading));
		c.lookAt(c.translation + G3D::Vector3(X, Y, Z).direction());
	}

	// Rotates a matrix about Y by a number of quarter turns.
	void Math::rotateMatrixAboutY90(G3D::Matrix3& matrix, int times) // 005de740
	{
		static G3D::Matrix3 y90(0, 0, 1, 0, 1, 0, -1, 0, 0);

		for (int i = 0; i < times; ++i)
		{
			matrix = y90 * matrix;
		}
	}

	const G3D::Matrix3& Math::matrixRotateY() // 005de800
	{
		static G3D::Matrix3 rotateY(0, 0, 1, 0, 1, 0, -1, 0, 0);
		return rotateY;
	}

	const G3D::Matrix3& Math::matrixTiltZ() // 005de890
	{
		static G3D::Matrix3 tiltZ(0, 1, 0, -1, 0, 0, 0, 0, 1);
		return tiltZ;
	}

	const G3D::Matrix3& Math::matrixTiltNegativeZ() // 005de910
	{
		static G3D::Matrix3 tiltNegativeZ(0, -1, 0, 1, 0, 0, 0, 0, 1);
		return tiltNegativeZ;
	}

	// jump table 005dea48: quadrants 0 / 2 build the X tilts, 1 / 3 copy matrixTiltZ 005de890 / matrixTiltNegativeZ
	// 005de910, default G3D::Matrix3::identity()
	const G3D::Matrix3 Math::matrixTiltQuadrant(int quadrant) // 005de990
	{
		switch (quadrant)
		{
		case 0:
			return G3D::Matrix3(1, 0, 0, 0, 0, -1, 0, 1, 0);
		case 1:
			return matrixTiltZ();
		case 2:
			return G3D::Matrix3(1, 0, 0, 0, 0, 1, 0, -1, 0);
		case 3:
			return matrixTiltNegativeZ();
		default:
			return G3D::Matrix3::identity();
		}
	}

	// floor((heading + 9pi/4) * 4 / 2pi) % 4: constants 7.0685835f (0x40e231d6, 2 * pi() + pi() / 4) 0083db50, 4.0f 00826e6c, 1/2pi (double) 0083db48
	int Math::toYAxisQuadrant(const G3D::CoordinateFrame& c) // 005dea60
	{
		float heading = getHeading(c.lookVector());
		return (int)floor((heading + 2 * Math::pi() + Math::pi() / 4) * 4 / G3D::twoPi()) % 4;
	}

	// Returns the focus frame levelled so it keeps only its heading.
	G3D::CoordinateFrame Math::getFocusSpace(const G3D::CoordinateFrame& focus) // 005dec60
	{
		G3D::Vector3 look = focus.lookVector();
		float heading = Math::getHeading(look);

		// 005deca1 calls the Matrix3 copy 00513220 and copies +0x24..+0x2c inline: the CoordinateFrame copy constructor
		G3D::CoordinateFrame cf(focus);
		Math::setHeadingElevation(cf, heading, 0);
		return cf;
	}

	// Quantises an angle in radians to a single byte.
	G3D::uint8 rotationToByteBase(float angle) // 005dece0
	{
		RBXASSERT(angle <= Math::pi());
		RBXASSERT(angle >= -Math::pi());

		float result = (angle + Math::pi()) / segSizeRadians();
		int resInt = G3D::iRound(result);

		RBXASSERT(resInt >= -1);
		RBXASSERT(resInt <= 256);

		resInt = std::max(0, resInt);
		resInt = std::min(255, resInt);

		G3D::uint8 byte = (G3D::uint8)resInt;

		RBXASSERT(byte <= 255);

		return byte;
	}

	G3D::uint8 Math::rotationToByte(float angle) // 005ded60
	{
		return rotationToByteBase(Math::radWrap(angle));
	}

	G3D::Vector3 Math::toGrid(const G3D::Vector3& v, const G3D::Vector3& grid) // 005dee10
	{
		G3D::Vector3 units = v / grid;
		return grid * Math::iRoundVector3(units);
	}

	G3D::Vector3 Math::toGrid(const G3D::Vector3& v, float grid) // 005dee90
	{
		return Math::toGrid(v, G3D::Vector3(grid, grid, grid));
	}

	G3D::CoordinateFrame Math::snapToGrid(const G3D::CoordinateFrame& snap, float grid) // 005deed0
	{
		return G3D::CoordinateFrame(Math::snapToAxes(snap.rotation), Math::toGrid(snap.translation, grid));
	}

	G3D::CoordinateFrame Math::snapToGrid(const G3D::CoordinateFrame& snap, const G3D::Vector3& grid) // 005def40
	{
		return G3D::CoordinateFrame(Math::snapToAxes(snap.rotation), Math::toGrid(snap.translation, grid));
	}

	// True if each axis of one matrix lines up with some axis of the other within a tolerance.
	bool Math::fuzzyAxisAligned(const G3D::Matrix3& m0, const G3D::Matrix3& m1, float radTolerance) // 005defa0
	{
		G3D::Vector3 vectors[3] = {G3D::Vector3(), G3D::Vector3(), G3D::Vector3()};

		for (int i = 0; i < 3; i++)
		{
			vectors[i] = m1.getColumn(i);
		}

		for (int i = 0; i < 3; i++)
		{
			G3D::Vector3 m0Column = m0.getColumn(i);
			G3D::Vector3* vector = vectors;
			int count = 0;
			while (count < 3)
			{
				G3D::Vector3 cross = m0Column.cross(*vector);
				if (sqrtf(cross.z * cross.z + cross.y * cross.y + cross.x * cross.x) < radTolerance)
					break;
				count++;
				vector++;
				if (count >= 3)
					return false;
			}
		}
		return true;
	}

	bool Math::isOrthonormal(const G3D::Matrix3& m)
	{
		return m.isOrthonormal();
	}

	// Re-orthonormalises a matrix only if it has drifted, returning whether it did.
	bool Math::orthonormalizeIfNecessary(G3D::Matrix3& m) // 005df0a0
	{
		if (!Math::isOrthonormal(m))
		{
			m.orthonormalize();
			return true;
		}

		return false;
	}

	// Returns the vector's components sorted in ascending order.
	G3D::Vector3 Math::sortVector3(const G3D::Vector3& v) // 005df1b0
	{
		G3D::Vector3 result = v;

		if (result.z < result.y)
		{
			std::swap(result.z, result.y);
		}

		if (result.y < result.x)
		{
			std::swap(result.y, result.x);
		}

		if (result.z < result.y)
		{
			std::swap(result.z, result.y);
		}

		return result;
	}

	float Math::maxAxisLength(const G3D::Vector3& v) // 005df220
	{
		G3D::Vector3 vAbs = G3D::Vector3(fabs(v.x), fabs(v.y), fabs(v.z));
		return std::max(vAbs.x, std::max(vAbs.y, vAbs.z));
	}

	// Intersects a ray with a plane, returning false and infinity when it misses.
	bool Math::intersectRayPlane(const G3D::Ray& ray, const G3D::Plane& plane, G3D::Vector3& hit) // 005df380
	{
		float dotProd = ray.direction.dot(plane.normal());
		if (plane.halfSpaceContains(ray.origin))
		{
			if (!(dotProd < 0.0f))
			{
				hit = G3D::Vector3::inf();
				return false;
			}
		}
		else if (!(dotProd > 0.0f))
		{
			hit = G3D::Vector3::inf();
			return false;
		}
		G3D::Line myLine = G3D::Line::fromPointAndDirection(ray.origin, ray.direction);
		hit = myLine.intersection(plane);
		return true;
	}

	// Returns the point on one ray closest to another ray.
	G3D::Vector3 Math::closestPointOnRay(const G3D::Ray& pointOnRay, const G3D::Ray& otherRay)
	{
		G3D::Vector3 pa = pointOnRay.origin;
		G3D::Vector3 pPlane = otherRay.origin;
		G3D::Vector3 ua = pointOnRay.direction;
		G3D::Vector3 ub = otherRay.direction;
		G3D::Vector3 p = pPlane - pa;
		float uaub = ua.dot(ub);
		float q1 = ua.dot(p);
		float q2 = -ub.dot(p);
		float d = 1 - uaub * uaub;
		if (d > 1e-5)
		{
			float alpha = (q1 + uaub * q2) / d;
			return pa + alpha * ua;
		}
		return pa;
	}

	// Returns the fixed rotation matrix for a face id.
	const G3D::Matrix3& Math::getAxisRotationMatrix(int face)
	{
		static G3D::Matrix3 y = G3D::Matrix3::fromEulerAnglesXYZ(0, 0, G3D::halfPi());
		static G3D::Matrix3 z = G3D::Matrix3::fromEulerAnglesXYZ(0, G3D::halfPi(), 0);
		static G3D::Matrix3 y_neg = G3D::Matrix3(y);
		static G3D::Matrix3 z_neg = G3D::Matrix3(z);

		switch (face)
		{
		case 0:
			return G3D::Matrix3::identity();
		case 1:
			return y;
		case 2:
			return z;
		case 4:
			return y_neg;
		case 5:
			return z_neg;
		default:
			return G3D::Matrix3::identity();
		}
	}

	// 005cbec0: -pi [0083a318] / pi [0081e378] range test, then floor((rad + pi) * (1 / twoPi) [0083a314]) rounded by
	float Math::radWrap(float rad)
	{
		if (rad >= -pi() && rad < pi())
			return rad;

		float rot = 1 / twoPi();
		float f = floor((rad + pi()) * rot);
		return rad - Math::iRound(f) * twoPi();
	}
}

#pragma float_control(precise, off)
#pragma intrinsic(fabs, sqrt, atan)

namespace RBX
{
	// Returns the launch angle needed to hit a target at a distance and height, or 45 degrees.
	float __cdecl ballisticAngle(float speed, float distance, float height, float gravity)
	{
		double g = fabs(gravity);
		double disc = speed * speed * speed * speed - (distance * distance * g + 2.0 * (speed * speed) * height) * g;
		if (disc <= 0.0)
			return 0.7853981852531433f;
		double root = sqrt(disc);
		double v2 = speed * speed;
		double upper = atan((root + v2) / (distance * g));
		speed = (float)upper;
		double lower = atan((v2 - root) / (g * distance));
		gravity = (float)lower;
		const float* result = lower < upper ? &gravity : &speed;
		return *result;
	}

	// Copies all four quaternion components.
	Quaternion& Quaternion::operator=(const Quaternion& other) // 005dd550
	{
		this->w = other.w;
		this->x = other.x;
		this->y = other.y;
		this->z = other.z;
		return *this;
	}

	// Builds a quaternion from a rotation matrix.
	Quaternion::Quaternion(const G3D::Matrix3& rot) // 005dd570
	{
		float fTrace = rot[0][0] + rot[1][1] + rot[2][2];
		float fRoot;

		if (fTrace > 0.0f)
		{
			fRoot = sqrt(fTrace + 1);
			this->w = 0.5f * fRoot;
			fRoot = 0.5f / fRoot;
			this->x = (rot[2][1] - rot[1][2]) * fRoot;
			this->y = (rot[0][2] - rot[2][0]) * fRoot;
			this->z = (rot[1][0] - rot[0][1]) * fRoot;
		}
		else
		{
			if (rot[0][0] > rot[1][1] && rot[0][0] > rot[2][2])
			{
				fRoot = -sqrt(1.0f + rot[0][0] - rot[1][1] - rot[2][2]);
				this->x = 0.5f * fRoot;
				fRoot = 0.5f / fRoot;
				this->y = (rot[1][0] + rot[0][1]) * fRoot;
				this->z = (rot[2][0] + rot[0][2]) * fRoot;
				this->w = (rot[2][1] - rot[1][2]) * fRoot;
			}
			else
			{
				if (rot[1][1] > rot[2][2])
				{
					fRoot = -sqrt(1.0f + rot[1][1] - rot[0][0] - rot[2][2]);
					this->y = 0.5f * fRoot;
					fRoot = 0.5f / fRoot;
					this->x = (rot[1][0] + rot[0][1]) * fRoot;
					this->z = (rot[2][1] + rot[1][2]) * fRoot;
					this->w = (rot[0][2] - rot[2][0]) * fRoot;
				}
				else
				{
					fRoot = -sqrt(1.0f + rot[2][2] - rot[0][0] - rot[1][1]);
					this->z = 0.5f * fRoot;
					fRoot = 0.5f / fRoot;
					this->x = (rot[2][0] + rot[0][2]) * fRoot;
					this->y = (rot[2][1] + rot[1][2]) * fRoot;
					this->w = (rot[1][0] - rot[0][1]) * fRoot;
				}
			}
		}
	}

	// Writes the quaternion as a rotation matrix.
	void Quaternion::toRotationMatrix(G3D::Matrix3& rot) const // 005dd6d0
	{
		float fTx = 2.0f * this->x;
		float fTy = 2.0f * this->y;
		float fTz = 2.0f * this->z;
		float fTxx = fTx * this->x;
		float fTxy = fTy * this->x;
		float fTxz = fTz * this->x;
		float fTwx = fTx * this->w;
		float fTwy = fTy * this->w;
		float fTwz = fTz * this->w;
		float fTyy = fTy * this->y;
		float fTyz = fTz * this->y;
		float fTzz = fTz * this->z;

		rot[0][0] = 1.0 - (fTyy + fTzz);
		rot[0][1] = fTxy - fTwz;
		rot[0][2] = fTxz + fTwy;
		rot[1][0] = fTxy + fTwz;
		rot[1][1] = 1.0 - (fTxx + fTzz);
		rot[1][2] = fTyz - fTwx;
		rot[2][0] = fTxz - fTwy;
		rot[2][1] = fTyz + fTwx;
		rot[2][2] = 1.0 - (fTxx + fTyy);
	}

	// INFERRED: returns the largest of |x|, |y|, |z|, |w|; body derived from the 2008-06 binary.

	float Quaternion::maxComponent() const
	{
		return std::max(std::max(fabs(x), fabs(y)), std::max(fabs(z), fabs(w)));
	}
}

#pragma float_control(precise, on, push)

namespace RBX
{
	namespace RenderBase
	{
		// True if every matrix entry is finite.
		static bool isFinite(const G3D::Matrix3& m)
		{
			for (int i = 0; i < 3; ++i)
			{
				for (int j = 0; j < 3; ++j)
				{
					if (!G3D::isFinite(m[i][j]))
					{
						return false;
					}
				}
			}

			return true;
		}

		// True if the vector is finite and not absurdly large.
		static bool isReasonable(const G3D::Vector3& v)
		{
			if (!v.isFinite())
			{
				return false;
			}

			for (int i = 0; i < 3; ++i)
			{
				if (G3D::abs(v[i]) > 1e10)
				{
					return false;
				}
			}

			return true;
		}

		static bool isReasonable(const G3D::CoordinateFrame& cframe)
		{
			return isReasonable(cframe.translation) && isFinite(cframe.rotation);
		}

		// Queues a quad chunk for aggregation if it is valid and not already queued or aggregated.
		void AggregatingSceneManager::Bucket::addToQueue(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			if (chunk->aggregate.createStrongPtr().notNull())
			{
				return;
			}

			if (chunk->getMesh().isNull())
			{
				return;
			}

			if (chunk->getMesh()->detailLevel(1.0f)->primitive != G3D::RenderDevice::QUADS)
			{
				return;
			}

			if (!isReasonable(chunk->cframe()))
			{
				return;
			}

			if (std::find(queue.begin(), queue.end(), chunk) != queue.end())
			{
				return;
			}

			queue.push_back(chunk);
		}
	}
}
#pragma float_control(pop)
