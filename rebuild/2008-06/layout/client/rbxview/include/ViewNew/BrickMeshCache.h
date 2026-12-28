// BrickMeshCache.h
// Declares Lookup, Variations, BrickMesh.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "ViewNew/BrickMesh.h"
#include "ViewNew/QuadVolume.h"
#include "v8datamodel/BrickColor.h"
#include <boost/thread/recursive_mutex.hpp>
#include <boost/thread/once.hpp>
#include <map>
#include <vector>

struct Lookup
{
	G3D::Vector3 size;                                // +0x00
	RBX::ViewNew::RenderSurfaceTypes surfaceTypes;    // +0x0c
	RBX::BrickColor color;                            // +0x10

	bool operator<(const Lookup& other) const;
};

struct Variations
{
	int count;                                                       // +0x00
	G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> meshes[4];   // +0x04

	Variations()
		: count(0)
	{
	}
};

namespace RBX
{
	namespace ViewNew
	{
		struct BrickMesh::Cache
		{
			std::map<Lookup, Variations> meshes;   // +0x00
			boost::recursive_mutex mutex;          // +0x20
			int count;                             // +0x2c

			Cache()                                // 004e5300
				: count(0)
			{
			}
		};

		void buildShadowBox(const G3D::Vector3& halfSize, std::vector<G3D::Vector3>& vertices, std::vector<unsigned short>& indices); // 004e3570
	}
}
