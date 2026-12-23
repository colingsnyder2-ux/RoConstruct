// =============================================================================
// ViewNewPartMesh.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/ViewNewPartMesh.cpp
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

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,
    1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,
    1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,
    1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,
    1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,
    4>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,
    4>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,
    1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,
    1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,
    1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,
    1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,
    1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,
    1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,
    1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,
    1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,
    1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,
    1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,
    1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,
    1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,
    4>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,
    4>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,
    1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,
    1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,
    1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,
    1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,
    1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,
    1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,
    1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,
    1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,
    1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,
    1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,
    1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,
    1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey const ,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,
    1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
