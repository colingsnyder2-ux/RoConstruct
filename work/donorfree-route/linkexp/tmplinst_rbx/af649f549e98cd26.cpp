#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "ViewNew/MeshFactory.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNew/RenderBaseMesh.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::View::MeshFactory<RBX::View::PBBMesh,4>::TextureKey,G3D::ReferenceCountedPointer<RBX::Render::Mesh>,std::less<RBX::View::MeshFactory<RBX::View::PBBMesh,4>::TextureKey>,std::allocator<std::pair<RBX::View::MeshFactory<RBX::View::PBBMesh,4>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::Render::Mesh> > >,0> >::_Node>;
