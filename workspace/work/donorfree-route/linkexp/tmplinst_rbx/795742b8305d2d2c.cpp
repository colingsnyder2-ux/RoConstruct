#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "ViewNew/QuadVolume.h"
#include "OgreRbxEntityImports/OgreVector3.h"
#include "ViewNew/MeshFactory.h"
#include "ViewNew/SphereMesh.h"
#include "ViewNewBrickBuild2008/BrickMeshCache2008.h"
#include "reflection/member.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class G3D::Table<RBX::View::RenderSurfaceTypes,G3D::Table<G3D::Vector3,RBX::View::MeshFactory<RBX::View::SphereMesh,4>::Variations> >::Iterator;
