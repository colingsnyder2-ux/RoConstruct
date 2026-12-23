// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/SphereMesh.h"
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/HeadMesh.h"
#include "ViewNew/WedgeMesh.h"
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNewPartMesh2008/MeshFactoryCache2008.h"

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
