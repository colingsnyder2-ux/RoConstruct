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
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {
template <class Key, class Value>
void Table<Key, Value>::freeMemory() {
    for (int b = 0; b < (int)numBuckets; ++b) {
        Node* node = bucket[b];
        while (node != NULL) {
            Node* n = node->next;
            node->destroy();
            node = n;
        }
    }
    System::alignedFree(bucket);
    bucket = NULL;
    numBuckets = 0;
    _size = 0;
}
}
template class G3D::Table<RBX::View::RenderSurfaceTypes,G3D::Table<G3D::Vector3,RBX::View::MeshFactory<RBX::View::SphereMesh,1>::Variations> >;
