// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/SphereMesh.h"
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/HeadMesh.h"
#include "ViewNew/WedgeMesh.h"
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNewPartMesh2008/MeshFactoryCache2008.h"
#include <winsock2.h>
#include "util/NativeContentProvider.h"
#include "ViewNew/PartChunk.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Clothing.h"
#include "humanoid/Humanoid2008.h"
#include "ViewNew/BrickMesh.h"
#include "ViewNew/FileMesh.h"
#include <cmath>
#include "ViewNew/QuadVolume.h"
#include "RenderLib/Material2008.h"

namespace RBX
{
	namespace ViewNew
	{
		template class MeshFactory<SphereMesh, 1>;
		template class MeshFactory<CylinderAlongXMesh, 1>;
		template class MeshFactory<HeadMesh, 1>;
		template class MeshFactory<WedgeMesh, 1>;
		template class MeshFactory<TorsoMesh, 1>;
		template class MeshFactory<PBBMesh, 4>;
	}
}

template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<
    RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey, G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<
    RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey, G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<
    std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#define NATIVE_HUMANOID2008_DONOR_CONNECTOR

// Pending guard: define to compile the parked draft once blockers 1-5 above are resolved in their owning headers.

namespace RBX
{
	namespace ViewNew
	{
		LevelBuilder::LevelBuilder(G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& level, G3D::Vector3 size,
		    RenderSurfaceTypes surfaceTypes)
		    : halfSize(size * 0.5f),
		      surfaceTypes(surfaceTypes),
		      level(level),
		      textureScale(2.0f, 2.0f)
		{
		}

		void LevelBuilder::build(Purpose purpose)
		{
			buildTop(purpose);
			buildBottom(purpose);
			buildLeft(purpose);
			buildRight(purpose);
			buildFront(purpose);
			buildBack(purpose);
		}

		void LevelBuilder::appendQuadFromVertexIndices(unsigned int a, unsigned int b, unsigned int c)
		{
			switch (level->primitive)
			{
			case G3D::RenderDevice::TRIANGLES:
				level->indexArray.append(RenderBase::Mesh::allocVertex(a, 1), RenderBase::Mesh::allocVertex(b, 1),
				    RenderBase::Mesh::allocVertex(c, 1));
				break;
			case G3D::RenderDevice::QUADS:
				level->indexArray.append(RenderBase::Mesh::allocVertex(a, 1), RenderBase::Mesh::allocVertex(a, 1),
				    RenderBase::Mesh::allocVertex(b, 1), RenderBase::Mesh::allocVertex(c, 1));
				break;
			}
		}

		void LevelBuilder::appendQuadFromVertexIndices(unsigned int a, unsigned int b, unsigned int c, unsigned int d)
		{
			switch (level->primitive)
			{
			case G3D::RenderDevice::TRIANGLES:
				level->indexArray.append(RenderBase::Mesh::allocVertex(a, 1), RenderBase::Mesh::allocVertex(b, 1),
				    RenderBase::Mesh::allocVertex(c, 1));
				level->indexArray.append(RenderBase::Mesh::allocVertex(c, 1), RenderBase::Mesh::allocVertex(d, 1),
				    RenderBase::Mesh::allocVertex(a, 1));
				break;
			case G3D::RenderDevice::QUADS:
				level->indexArray.append(RenderBase::Mesh::allocVertex(a, 1), RenderBase::Mesh::allocVertex(b, 1),
				    RenderBase::Mesh::allocVertex(c, 1), RenderBase::Mesh::allocVertex(d, 1));
				break;
			}
		}

		void LevelBuilder::appendQuadFromIndexArray(int a, int b, int c)
		{
			appendQuadFromVertexIndices(level->indexArray[a], level->indexArray[b], level->indexArray[c]);
		}

		void LevelBuilder::appendQuadFromIndexArray(int a, int b, int c, int d)
		{
			appendQuadFromVertexIndices(
			    level->indexArray[a], level->indexArray[b], level->indexArray[c], level->indexArray[d]);
		}
	}
}

template class G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh::Level>;

namespace RBX
{
	namespace ViewNew
	{
		void LevelBuilder::buildFace(NormalId normalId, Purpose purpose)
		{
			switch (normalId)
			{
			case NORM_X:
				buildRight(purpose);
				break;
			case NORM_Y:
				buildTop(purpose);
				break;
			case NORM_Z:
				buildBack(purpose);
				break;
			case NORM_X_NEG:
				buildLeft(purpose);
				break;
			case NORM_Y_NEG:
				buildBottom(purpose);
				break;
			case NORM_Z_NEG:
				buildFront(purpose);
				break;
			}
		}
	}
}

namespace RBX
{
	namespace ViewNew
	{
		Decal::~Decal() {}

		Texture::~Texture() {}
	}
}
