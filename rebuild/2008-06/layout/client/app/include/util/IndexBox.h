// IndexBox.h
// Declares IndexBox.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <G3D/Vector3.h>

struct NativeLeaves2008Layout;

namespace RBX
{
	class IndexBox
	{
		friend struct ::NativeLeaves2008Layout;

	private:
		G3D::Vector3 corner[8];        // +0x04

	public:
		static const float INDEXBOX_FACE_TO_NORMAL[6][3];
		static const int INDEXBOX_FACE_TO_VERTEX[6][4];
		static const int INDEXBOX_EDGE_TO_VERTEX_AND_NORMALS[12][4];
		static const int INDEXBOX_FACE_EDGE_TO_NORMAL[6][4];

	public:
		IndexBox(const G3D::Vector3& min, const G3D::Vector3& max);   // 007bbed0
		virtual ~IndexBox()                                          // 0066f8d0 (??_G 0066f8e0)
		{
		}

		void getFaceCorners(int f, G3D::Vector3& v0, G3D::Vector3& v1, G3D::Vector3& v2, G3D::Vector3& v3) const;   // 007bbe30
	};
}
