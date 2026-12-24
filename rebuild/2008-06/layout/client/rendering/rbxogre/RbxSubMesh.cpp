// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "OgreRbx/RbxSubMesh2008.h"
#include <OgreEdgeListBuilder.h>
#include "OgreRbx/GeometryCreate2008.h"

namespace Ogre
{
	RbxSubMesh::RbxSubMesh() : rbxFlag(false), edgeData(0), bounds() {}

	RbxSubMesh::~RbxSubMesh()
	{
		delete edgeData;
	}

	void RbxSubMesh::prepareEdges()
	{
		if (!rbxFlag)
		{
			vertexData->prepareForShadowVolume();
			rbxFlag = true;
			EdgeListBuilder builder;
			builder.addVertexData(vertexData);
			builder.addIndexData(indexData, 0, operationType);
			edgeData = builder.build();
		}
	}
}

template void std::_Tree<std::_Tmap_traits<Ogre::RbxSubMesh*, std::string, std::less<Ogre::RbxSubMesh*>,
    std::allocator<std::pair<Ogre::RbxSubMesh* const, std::string> >,
    0> >::_Erase(std::_Tree_nod<std::_Tmap_traits<Ogre::RbxSubMesh*, std::string, std::less<Ogre::RbxSubMesh*>,
        std::allocator<std::pair<Ogre::RbxSubMesh* const, std::string> >, 0> >::_Node*);
