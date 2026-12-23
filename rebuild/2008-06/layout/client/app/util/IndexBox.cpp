// =============================================================================
// IndexBox.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/IndexBox.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "leaves2008/IndexBox2008.h"

namespace RBX
{
	const float IndexBox::INDEXBOX_FACE_TO_NORMAL[6][3] =
	{
		{  1.0f,  0.0f,  0.0f },
		{  0.0f,  1.0f,  0.0f },
		{  0.0f,  0.0f,  1.0f },
		{ -1.0f,  0.0f,  0.0f },
		{  0.0f, -1.0f,  0.0f },
		{  0.0f,  0.0f, -1.0f }
	};

	const int IndexBox::INDEXBOX_FACE_TO_VERTEX[6][4] =
	{
		{ 1, 0, 2, 3 },
		{ 0, 1, 5, 4 },
		{ 0, 4, 6, 2 },
		{ 4, 5, 7, 6 },
		{ 2, 6, 7, 3 },
		{ 1, 3, 7, 5 }
	};

	const int IndexBox::INDEXBOX_EDGE_TO_VERTEX_AND_NORMALS[12][4] =
	{
		{ 0, 2, 0, 2 },
		{ 2, 3, 0, 4 },
		{ 3, 1, 0, 5 },
		{ 1, 0, 0, 1 },
		{ 0, 4, 2, 1 },
		{ 2, 6, 4, 2 },
		{ 3, 7, 5, 4 },
		{ 1, 5, 1, 5 },
		{ 6, 4, 3, 2 },
		{ 4, 5, 3, 1 },
		{ 5, 7, 3, 5 },
		{ 7, 6, 3, 4 }
	};

	const int IndexBox::INDEXBOX_FACE_EDGE_TO_NORMAL[6][4] =
	{
		{ 1, 2, 4, 5 },
		{ 0, 5, 3, 2 },
		{ 1, 3, 4, 0 },
		{ 1, 5, 4, 2 },
		{ 2, 3, 5, 0 },
		{ 0, 4, 3, 1 }
	};

	IndexBox::IndexBox(const G3D::Vector3& min, const G3D::Vector3& max)
	{
		corner[0].x = corner[1].x = corner[2].x = corner[3].x = max.x;
		corner[4].x = corner[5].x = corner[6].x = corner[7].x = min.x;

		corner[0].y = corner[1].y = corner[4].y = corner[5].y = max.y;
		corner[2].y = corner[3].y = corner[6].y = corner[7].y = min.y;

		corner[0].z = corner[2].z = corner[4].z = corner[6].z = max.z;
		corner[1].z = corner[3].z = corner[5].z = corner[7].z = min.z;
	}

	void IndexBox::getFaceCorners(int f, G3D::Vector3& v0, G3D::Vector3& v1, G3D::Vector3& v2, G3D::Vector3& v3) const
	{
		v0 = corner[INDEXBOX_FACE_TO_VERTEX[f][0]];
		v1 = corner[INDEXBOX_FACE_TO_VERTEX[f][1]];
		v2 = corner[INDEXBOX_FACE_TO_VERTEX[f][2]];
		v3 = corner[INDEXBOX_FACE_TO_VERTEX[f][3]];
	}
}
