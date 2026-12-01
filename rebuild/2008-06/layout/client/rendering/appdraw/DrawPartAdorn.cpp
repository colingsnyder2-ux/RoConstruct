// =============================================================================
// draw__DrawPartAdorn.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/appdraw/draw__DrawPartAdorn.cpp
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

#include "AppDraw/Draw.h"
#include "AppDraw/DrawAdorn.h"
#include "AppDraw/HitTest.h"
#include "util/Math.h"

namespace RBX
{
	void Draw::adornSurfaces(const Part& part, Adorn* adorn, const G3D::Color3& controllerColor)
	{
		for (int i = 0; i < 6; i++)
		{
			SurfaceType type = part.surfaceType[i];
			// INFERRED: ROTATE = 6, ROTATE_P = 8 from 006770c7 (add eax,-6; cmp eax,2; ja) and the donor
			if (type >= 6 && type <= 8)
			{
				Draw::constraint(part, adorn, i, controllerColor);
			}
		}
	}

	void Draw::partAdorn(const Part& part, Adorn* adorn, const G3D::Color3& controllerColor)
	{
		adornSurfaces(part, adorn, controllerColor);

		if (part.type == Part::CYLINDER_PART)
		{
			adorn->setObjectToWorldMatrix(part.coordinateFrame);

			G3D::Vector3 bleh = part.gridSize;
			spokes(bleh.z * 0.5, bleh.x, adorn);
		}
	}

	bool HitTest::hitTest(const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		switch (part.type)
		{
			case Part::BALL_PART:
				return hitTestBall(part, rayInPartCoords, hitPointInPartCoords, gridToReal);

			case Part::BLOCK_PART:
				return hitTestBox(part, rayInPartCoords, hitPointInPartCoords, gridToReal);

			case Part::CYLINDER_PART:
				return hitTestCylinder(part, rayInPartCoords, hitPointInPartCoords, gridToReal);
		}

		return false;
	}

	void DrawAdorn::cylinder(Adorn* adorn, const G3D::CoordinateFrame& worldC, int axis, float length, float radius, const G3D::Color3& color)
	{
		const G3D::Matrix3& axisRotation = Math::getAxisRotationMatrix(axis);
		G3D::CoordinateFrame rotatedWorldC(worldC.rotation * axisRotation, worldC.translation);

		adorn->setObjectToWorldMatrix(rotatedWorldC);
		adorn->cylinderAlongX(radius, length, color, G3D::Color4::clear());
	}

	void DrawAdorn::surfaceBorder(Adorn* adorn, const G3D::Vector3& halfRealSize, float highlight, int surfaceId, const G3D::Color4& color)
	{
		int cX = surfaceId % 3;

		int polarity = (surfaceId < 3) ? 1 : -1;
		float direction = polarity * halfRealSize[cX];

		G3D::Vector3 p0;
		G3D::Vector3 p1;

		p0[cX] = direction - highlight;
		p1[cX] = direction + highlight;

		int cY = (cX + 1) % 3;
		int cZ = (cX + 2) % 3;

		for (int i = 0; i < 2; i++)
		{
			int c2 = i ? cY : cZ;
			int c3 = i ? cZ : cY;

			for (int polarity = -1; polarity <= 1; polarity += 2)
			{
				p0[c2] = polarity * halfRealSize[c2] - highlight;
				p1[c2] = polarity * halfRealSize[c2] + highlight;

				p0[c3] = -halfRealSize[c3] - highlight;
				p1[c3] = halfRealSize[c3] + highlight;

				adorn->box(G3D::AABox(p0, p1), color, G3D::Color4::clear());
			}
		}
	}
}
