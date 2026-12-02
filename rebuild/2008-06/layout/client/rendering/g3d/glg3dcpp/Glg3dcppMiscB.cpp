// =============================================================================
// Draw__DrawSelectionBox.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/Draw__DrawSelectionBox.cpp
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
#include "util/Math.h"

namespace RBX
{
	void Draw::spokes(float radius, float axis, Adorn* adorn)
	{
		float halfAxis = axis * 0.51f;
		float subRadius = radius * 0.7f;

		for (int i = 0; i < 2; i++)
		{
			float x = (i == 0) ? halfAxis : -halfAxis;
			float ccw = i ? -1.0f : 1.0f;

			for (int j = 0; j < 2; j++)
			{
				float y = (j == 0) ? subRadius : 0.1f;
				float z = (j == 0) ? 0.1f : subRadius;

				adorn->quad(
					G3D::Vector3(x, y * ccw, z),
					G3D::Vector3(x, -y * ccw, z),
					G3D::Vector3(x, -y * ccw, -z),
					G3D::Vector3(x, y * ccw, -z),
					G3D::Color4(0.5f, 0.5f, 0.5f, 1.0f));
			}
		}
	}

	void Draw::constraint(const Part& part, Adorn* adorn, int face, const G3D::Color3& controllerColor)
	{
		SurfaceType surfaceType = part.surfaceType[face];

		G3D::Vector3 halfSize = part.gridSize * 0.5f;

		const G3D::Matrix3& rot = Math::getAxisRotationMatrix(face);

		G3D::Vector3 relativeTranslation;

		int axis = face % 3;
		float posNeg = (face > 2) ? -1.0f : 1.0f;

		relativeTranslation[axis] = halfSize[axis] * posNeg;

		G3D::CoordinateFrame translation(rot, relativeTranslation);
		G3D::CoordinateFrame newObject = part.coordinateFrame * translation;

		adorn->setObjectToWorldMatrix(newObject);
		adorn->cylinderAlongX(0.2f, 1.0f, G3D::Color3::yellow(), G3D::Color4::clear());

		// INFERRED: ROTATE_V = 7, ROTATE_P = 8 from 00676d9e (cmp ebx,7 / cmp ebx,8) and the donor util/SurfaceType.h order;
		if (surfaceType == 7 || surfaceType == 8)
		{
			adorn->cylinderAlongX(0.4f, 0.25f, controllerColor, G3D::Color4::clear());
		}
	}

	const G3D::Color3& Draw::selectColor()
	{
		static G3D::Color3 c(0.1f, 0.6f, 1.0f);
		return c;
	}

	void Draw::selectionBox(const Part& part, Adorn* adorn, const G3D::Color4& selectColor)
	{
		adorn->setObjectToWorldMatrix(part.coordinateFrame);

		G3D::Vector3 halfSize = part.gridSize * 0.5;

		const float offset = 0.15f;

		for (int ix = 0; ix < 3; ix++)
		{
			int iy = (ix + 1) % 3;
			int iz = (ix + 2) % 3;

			for (int d2 = -1; d2 < 2; d2 += 2)
			{
				for (int d3 = -1; d3 < 2; d3 += 2)
				{
					G3D::Vector3 p0;
					G3D::Vector3 p1;

					p0[ix] = -halfSize[ix] - offset;
					p0[iy] = d2 * halfSize[iy] - offset;
					p0[iz] = d3 * halfSize[iz] - offset;

					p1[ix] = halfSize[ix] + offset;
					p1[iy] = d2 * halfSize[iy] + offset;
					p1[iz] = d3 * halfSize[iz] + offset;

					adorn->box(G3D::AABox(p0, p1), selectColor, G3D::Color4::clear());
				}
			}
		}
	}

	void Draw::selectionBox(const Part& part, Adorn* adorn, SelectState selectState)
	{
		Draw::selectionBox(part, adorn, (selectState == SELECT_NORMAL) ? Draw::selectColor() : G3D::Color3::orange());
	}
}
