// 2008-06 native RBX::Network::serialize<T> / deserialize<T> generic instances of the Replicator unit
// (004acd30..004ae7d0, inactive). Declarations: native-headers/AppUnit49C_2008/Streaming2008.h (template, body not
// in the header). Bodies are the donor tools/rbxgs/Client/Network/Streaming.h generic ones (read-only): serialize =
// operator<<(stream, property.getValue<T>()); deserialize = T value; operator>>(stream, value); setValue<T>.
// The 2008 deserialize guards the setValue with property.getInstance() (cmp [ecx+4],0 in 004adac0), as the
// BrickColor specialization 004a75b0 does. ConstProperty::getValue<T> / Property::setValue<T> are separate bodies
// (004accd0, 004ad2a0, ...) with the checked dynamic_cast shape of AppUnit49C_2008Streaming.cpp.
#include <boost/thread/once.hpp>   // 00557330 boost::call_once (Boostonce.cpp exact)
#include "AppUnit49C_2008/Streaming2008.h"
#include <BitStream.h>
#include <G3D/CoordinateFrame.h>
#include <G3D/Color3.h>
#include "reflection/property.h"
#include <typeinfo>

namespace RBX
{
	namespace Network
	{
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Color3& value);
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::Color3& value);
	}

	namespace Reflection
	{
		template<typename T>
		T ConstProperty::getValue() const
		{
			const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
			if (typed == NULL)
				throw std::bad_cast();
			return typed->getValue(getInstance());
		}

		template<typename T>
		void Property::setValue(const T& value)
		{
			const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
			if (typed == NULL)
				throw std::bad_cast();
			typed->setValue(getInstance(), value);
		}
	}

	namespace Network
	{
		template<typename T>
		void serialize(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream)
		{
			bitStream << property.getValue<T>();
		}

		template<typename T>
		void deserialize(Reflection::Property& property, RakNet::BitStream& bitStream)
		{
			T value;
			bitStream >> value;
			if (property.getInstance())
				property.setValue<T>(value);
		}

		template void serialize<G3D::Vector3>(const Reflection::ConstProperty&, RakNet::BitStream&);
		template void deserialize<G3D::Vector3>(Reflection::Property&, RakNet::BitStream&);
		template void serialize<G3D::Color3>(const Reflection::ConstProperty&, RakNet::BitStream&);
		template void deserialize<G3D::Color3>(Reflection::Property&, RakNet::BitStream&);
		template void serialize<G3D::CoordinateFrame>(const Reflection::ConstProperty&, RakNet::BitStream&);
		template void deserialize<G3D::CoordinateFrame>(Reflection::Property&, RakNet::BitStream&);
		template void deserialize<float>(Reflection::Property&, RakNet::BitStream&);
		template void serialize<double>(const Reflection::ConstProperty&, RakNet::BitStream&);
		template void deserialize<double>(Reflection::Property&, RakNet::BitStream&);
	}
}

// 004d6f80: translated from its byte-exact mined analog against the 2007 rbxgs donor headers (donor_translate.py); byte-proved standalone
#include <G3D/Vector3.h>

struct CSHA1 {
    char padding[0x270];
    float x, y, z;
    G3D::Vector3 getVector() const;
};

G3D::Vector3 CSHA1::getVector() const
{
    G3D::Vector3 result;
    result.x = x;
    result.y = y;
    result.z = z;
    return result;
}

// 2008-06 native RBX::ViewNew::MeshFactory<Mesh, numMeshes> static caches (inactive): the per-mesh cache constructors
// 004d91f0..004d9560, initCache 004d9750..004d9930, flushCache 004daf50..004db400 and the create / createDecal /
// createTexture / releaseUnused instances 004ec220..004ef7b0 (bodies in ViewNewPartMesh2008/MeshFactoryCache2008.h).
// PBBMesh::create 004edb20 calls the PBBMesh surface constructor 004f4cb0 declared in ViewNew/PBBMesh.h.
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

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0>;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey>,std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,0> >::_Node *>;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh,4>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::DecalKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh,1>::TextureKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;

// INFERRED: sub_0061ce80 (placeholder name for 0061ce80 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <lua.h>
#include <algorithm>
#include "util/Name.h"
#include "LuaBridge2008/LuaBridge2008.h"

namespace RBX
{
	namespace Lua
	{
		int sub_0061ce80(lua_State* L)
		{
			float v[3];
			int nargs = std::min(3, lua_gettop(L));

			for (int i = 0; i < nargs; i++)
				v[i] = tonumberClamped(L, i + 1);

			for (int i = nargs; i < 3; i++)
				v[i] = 0;

			Vector3Bridge::pushVector3(L, G3D::Vector3(v));
			return 1;
		}
	}
}

// 2008-06 native G3DBox (inactive): upstream tools/libs/g3d-6.09/source/G3Dcpp/Box.cpp, verbatim.
#line 1 ".\\G3Dcpp\\Box.cpp"
/**
  @file Box.cpp
  Box class

  @maintainer Morgan McGuire, matrix@graphics3d.com

  @created 2001-06-02
  @edited  2006-02-05
*/

#include "G3D/Box.h"
#include "G3D/debug.h"
#include "G3D/Plane.h"
#include "G3D/AABox.h"
#include "G3D/CoordinateFrame.h"

namespace G3D {

/**
 Sets a field on four vertices.  Used by the constructor.
 */
#define setMany(i0, i1, i2, i3, field, extreme) \
    _corner[i0].field = _corner[i1].field = \
    _corner[i2].field = _corner[i3].field = \
    (extreme).field

Box::Box() {
}


Box::Box(const AABox& b) {
    init(b.low(), b.high());
}

Box::Box(class BinaryInput& b) {
	deserialize(b);	
}


void Box::serialize(class BinaryOutput& b) const {
	int i;
	for (i = 0; i < 8; ++i) {
		_corner[i].serialize(b);
	}

    // Other state can be reconstructed
}


void Box::deserialize(class BinaryInput& b) {
	int i;

    _center = Vector3::zero();
    for (i = 0; i < 8; ++i) {
		_corner[i].deserialize(b);
        _center += _corner[i];
	}

    _center = _center / 8;
    
    // Reconstruct other state from the corners
    _axis[0] = _corner[5] - _corner[4];
    _axis[1] = _corner[7] - _corner[4];
    _axis[2] = _corner[0] - _corner[4];

    for (i = 0; i < 3; ++i) {
        _extent[i] = _axis[i].magnitude();
        _axis[i] /= _extent[i];
    }

    _volume = _extent.x * _extent.y * _extent.z;

    _area = 2 * 
        (_extent.x * _extent.y +
         _extent.y * _extent.z +
         _extent.z * _extent.x);
}


Box::Box(
    const Vector3& min,
    const Vector3& max) {

    init(min.min(max), min.max(max));

}

void Box::init(
    const Vector3& min,
    const Vector3& max) {

    setMany(0, 1, 2, 3, z, max);
    setMany(4, 5, 6, 7, z, min);

    setMany(1, 2, 5, 6, x, max);
    setMany(0, 3, 4, 7, x, min);

    setMany(3, 2, 6, 7, y, max);
    setMany(0, 1, 5, 4, y, min);

    _extent = max - min;

    _axis[0] = Vector3::unitX();
    _axis[1] = Vector3::unitY();
    _axis[2] = Vector3::unitZ();

    _volume = _extent.x * _extent.y * _extent.z;
    _area = 2 * 
        (_extent.x * _extent.y +
         _extent.y * _extent.z +
         _extent.z * _extent.x);

    _center = (max + min) / 2;
}


float Box::volume() const {
    return _volume;
}


float Box::surfaceArea() const {
    return _area;
}


void Box::getLocalFrame(CoordinateFrame& frame) const {

    frame.rotation = Matrix3(
        _axis[0][0], _axis[1][0], _axis[2][0],
        _axis[0][1], _axis[1][1], _axis[2][1],
        _axis[0][2], _axis[1][2], _axis[2][2]);

    frame.translation = _center;
}


CoordinateFrame Box::localFrame() const {
    CoordinateFrame out;
    getLocalFrame(out);
    return out;
}


void Box::getFaceCorners(int f, Vector3& v0, Vector3& v1, Vector3& v2, Vector3& v3) const {
    switch (f) {
    case 0:
        v0 = _corner[0]; v1 = _corner[1]; v2 = _corner[2]; v3 = _corner[3];
        break;

    case 1:
        v0 = _corner[1]; v1 = _corner[5]; v2 = _corner[6]; v3 = _corner[2];
        break;

    case 2:
        v0 = _corner[7]; v1 = _corner[6]; v2 = _corner[5]; v3 = _corner[4];
        break;

    case 3:
        v0 = _corner[2]; v1 = _corner[6]; v2 = _corner[7]; v3 = _corner[3];
        break;

    case 4:
        v0 = _corner[3]; v1 = _corner[7]; v2 = _corner[4]; v3 = _corner[0];
        break;

    case 5:
        v0 = _corner[1]; v1 = _corner[0]; v2 = _corner[4]; v3 = _corner[5];
        break;

    default:
        debugAssert((f >= 0) && (f < 6));
    }
}


bool Box::culledBy(
    const Array<Plane>&		plane,
	int&				    cullingPlaneIndex,
	const uint32			inMask,
	uint32&					outMask) const {

	return culledBy(plane.getCArray(), plane.size(), cullingPlaneIndex, inMask, outMask);
}


bool Box::culledBy(
    const Array<Plane>&		plane,
	int&				    cullingPlaneIndex,
	const uint32			inMask) const {

	return culledBy(plane.getCArray(), plane.size(), cullingPlaneIndex, inMask);
}


int Box::dummy = 0;

bool Box::culledBy(
    const class Plane*  plane,
    int                 numPlanes,
	int&				cullingPlane,
	const uint32		_inMask,
    uint32&             childMask) const {

	uint32 inMask = _inMask;
	assert(numPlanes < 31);

    childMask = 0;

    // See if there is one plane for which all of the
	// vertices are in the negative half space.
    for (int p = 0; p < numPlanes; p++) {

		// Only test planes that are not masked
		if ((inMask & 1) != 0) {
		
			Vector3 corner;

            int numContained = 0;
            int v = 0;

            // We can early-out only if we have found one point on each
            // side of the plane (i.e. if we are straddling).  That
            // occurs when (numContained < v) && (numContained > 0)
			for (v = 0; (v < 8) && ((numContained == v) || (numContained == 0)); ++v) {
                if (plane[p].halfSpaceContains(getCorner(v))) {
                    ++numContained;
                }
			}

			if (numContained == 0) {
				// Plane p culled the box
				cullingPlane = p;

                // The caller should not recurse into the children,
                // since the parent is culled.  If they do recurse,
                // make them only test against this one plane, which
                // will immediately cull the volume.
                childMask = 1 << p;
				return true;

            } else if (numContained < v) {
                // The bounding volume straddled the plane; we have
                // to keep testing against this plane
                childMask |= (1 << p);
            }
		}

        // Move on to the next bit.
		inMask = inMask >> 1;
    }

    // None of the planes could cull this box
	cullingPlane = -1;
    return false;
}


bool Box::culledBy(
    const class Plane*  plane,
    int                 numPlanes,
	int&				cullingPlane,
	const uint32		_inMask) const {

	uint32 inMask = _inMask;
	assert(numPlanes < 31);

    // See if there is one plane for which all of the
	// vertices are in the negative half space.
    for (int p = 0; p < numPlanes; p++) {

		// Only test planes that are not masked
		if ((inMask & 1) != 0) {
		
			bool culled = true;

            int v;

			// Assume this plane culls all points.  See if there is a point
			// not culled by the plane... early out when at least one point
            // is in the positive half space.
			for (v = 0; (v < 8) && culled; ++v) {
                culled = ! plane[p].halfSpaceContains(getCorner(v));
			}

			if (culled) {
				// Plane p culled the box
				cullingPlane = p;

				return true;
            }
		}

        // Move on to the next bit.
		inMask = inMask >> 1;
    }

    // None of the planes could cull this box
	cullingPlane = -1;
    return false;
}


bool Box::contains(
    const Vector3&      point) const {

    // Form axes from three edges, transform the point into that
    // space, and perform 3 interval tests

    Vector3 u = _corner[4] - _corner[0];
    Vector3 v = _corner[3] - _corner[0];
    Vector3 w = _corner[1] - _corner[0];

    Matrix3 M = Matrix3(u.x, v.x, w.x,
                        u.y, v.y, w.y,
                        u.z, v.z, w.z);

    // M^-1 * (point - _corner[0]) = point in unit cube's object space
    // compute the inverse of M
    Vector3 osPoint = M.inverse() * (point - _corner[0]);

    return
        (osPoint.x >= 0) && 
        (osPoint.y >= 0) &&
        (osPoint.z >= 0) &&
        (osPoint.x <= 1) &&
        (osPoint.y <= 1) &&
        (osPoint.z <= 1);
}

#undef setMany


void Box::getRandomSurfacePoint(Vector3& P, Vector3& N) const {
    float aXY = _extent.x * _extent.y;
    float aYZ = _extent.y * _extent.z;
    float aZX = _extent.z * _extent.x;

    float r = (float)random(0, aXY + aYZ + aZX);

    // Choose evenly between positive and negative face planes
    float d = (random(0, 1) < 0.5f) ? -1.0f : 1.0f;

    // The probability of choosing a given face is proportional to
    // its area.
    if (r < aXY) {
        P = _axis[0] * (float)random(-0.5, 0.5) * _extent.x +
            _axis[1] * (float)random(-0.5, 0.5) * _extent.y +
            _center + _axis[2] * d * _extent.z * 0.5f;
        N = _axis[2] * d;
    } else if (r < aYZ) {
        P = _axis[1] * (float)random(-0.5, 0.5) * _extent.y +
            _axis[2] * (float)random(-0.5, 0.5) * _extent.z +
            _center + _axis[0] * d * _extent.x * 0.5f;
        N = _axis[0] * d;
    } else {
        P = _axis[2] * (float)random(-0.5, 0.5) * _extent.z +
            _axis[0] *(float) random(-0.5, 0.5) * _extent.x +
            _center + _axis[1] * d * _extent.y * 0.5f;
        N = _axis[1] * d;
    }
}


Vector3 Box::randomInteriorPoint() const {
    Vector3 sum = _center;

    for (int a = 0; a < 3; ++a) {
        sum += _axis[a] * (float)random(-0.5, 0.5) * _extent[a];
    }

    return sum;
}


void Box::getBounds(class AABox& aabb) const {

    Vector3 lo = _corner[0];
    Vector3 hi = lo;

    for (int v = 1; v < 8; ++v) {
        const Vector3& C = _corner[v];
        lo = lo.min(C);
        hi = hi.max(C);
    }

    aabb = AABox(lo, hi);
}


} // namespace

// 2008-06 native G3DCone (inactive): upstream tools/libs/g3d-6.09/source/G3Dcpp/Cone.cpp, verbatim.
#line 1 ".\\G3Dcpp\\Cone.cpp"
/**
 @file Cone.cpp

 Cone class

 @maintainer Morgan McGuire, matrix@graphics3d.com

 @created 2001-07-09
 @edited  2006-01-29
*/

#include "G3D/platform.h"
#include "G3D/Cone.h"
#include "G3D/Line.h"
#include "G3D/Sphere.h"

namespace G3D {

Cone::Cone(const Vector3 &tip, const Vector3 &direction, float angle) {
    this->tip = tip;
    this->direction = direction.direction();
    this->angle = angle;

    assert(angle >= 0);
    assert(angle <= G3D_PI);
}

/**
 Forms the smallest cone that contains the box.  Undefined if
 the tip is inside or on the box.
 */
Cone::Cone(const Vector3& tip, const Box& box) {
    this->tip = tip;
    this->direction = (box.getCenter() - tip).direction();

    // Find the biggest angle
    float smallestDotProduct = direction.dot((box.corner(0) - tip).direction());

    for (int i = 1; i < 8; ++i) {
        float dp = direction.dot((box.corner(i) - tip).direction());

        assert(dp > 0);

        if (dp < smallestDotProduct) {
            smallestDotProduct = dp;
        }
    }

    angle = acosf(smallestDotProduct);
}


bool Cone::intersects(const Sphere& b) const {
    // If the bounding sphere contains the tip, then
    // they definitely touch.
    if (b.contains(this->tip)) {
        return true;
    }

    // Move the tip backwards, effectively making the cone bigger
    // to account for the radius of the sphere.

    Vector3 tip = this->tip - direction * b.radius / sinf(angle);

    return Cone(tip, direction, angle).contains(b.center);
}


bool Cone::contains(const Vector3& v) const {

    Vector3 d = (v - tip).direction();

    float x = d.dot(direction);

    return (x > 0) && (x >= cosf(angle));
}

}; // namespace

// 2008-06 native G3DCylinder (inactive): upstream tools/libs/g3d-6.09/source/G3Dcpp/Cylinder.cpp, verbatim.
#line 1 ".\\G3Dcpp\\Cylinder.cpp"
/**
 @file Cylinder.cpp
  
 @maintainer Morgan McGuire, matrix@graphics3d.com

 @created 2003-02-07
 @edited  2006-02-18

 Copyright 2000-2006, Morgan McGuire.
 All rights reserved.
 */

#include "G3D/Cylinder.h"
#include "G3D/BinaryInput.h"
#include "G3D/BinaryOutput.h"
#include "G3D/LineSegment.h"

namespace G3D {

Cylinder::Cylinder(class BinaryInput& b) {
	deserialize(b);
}


Cylinder::Cylinder() {
}


Cylinder::Cylinder(const Vector3& _p1, const Vector3& _p2, float _r) 
	: p1(_p1), p2(_p2), mRadius(_r) {
}


void Cylinder::serialize(class BinaryOutput& b) const {
	p1.serialize(b);
	p2.serialize(b);
	b.writeFloat64(mRadius);
}


void Cylinder::deserialize(class BinaryInput& b) {
	p1.deserialize(b);
	p2.deserialize(b);
	mRadius = b.readFloat64();
}


Line Cylinder::getAxis() const {
	return Line::fromTwoPoints(p1, p2);
}


Vector3 Cylinder::getPoint1() const {
	return p1;
}


Vector3 Cylinder::getPoint2() const {
	return p2;
}


float Cylinder::radius() const {
	return mRadius;
}


float Cylinder::volume() const {
	return
		G3D_PI * square(mRadius) * (p1 - p2).magnitude();
}


float Cylinder::area() const {
	return
        // Sides
		(2.0f * G3D_PI * mRadius) * height() +

        // Caps
        2.0f * G3D_PI * square(mRadius);
}

void Cylinder::getBounds(AABox& out) const {
    Vector3 min = p1.min(p2) - (Vector3(1, 1, 1) * mRadius);
    Vector3 max = p1.max(p2) + (Vector3(1, 1, 1) * mRadius);
    out = AABox(min, max);
}

bool Cylinder::contains(const Vector3& p) const { 
    return LineSegment::fromTwoPoints(p1, p2).distanceSquared(p) <= square(mRadius);
}


void Cylinder::getReferenceFrame(CoordinateFrame& cframe) const {
    cframe.translation = center();

    Vector3 Y = (p1 - p2).direction();
    Vector3 X = (abs(Y.dot(Vector3::unitX())) > 0.9) ? Vector3::unitY() : Vector3::unitX();
    Vector3 Z = X.cross(Y).direction();
    X = Y.cross(Z);        
    cframe.rotation.setColumn(0, X);
    cframe.rotation.setColumn(1, Y);
    cframe.rotation.setColumn(2, Z);
}


void Cylinder::getRandomSurfacePoint(Vector3& p, Vector3& N) const {
    float h = height();
    float r = radius();

    // Create a random point on a standard cylinder and then rotate to the global frame.

    // Relative areas (factor of 2PI already taken out)
    float capRelArea  = square(r) / 2.0f;
    float sideRelArea = r * h;

    float r1 = random(0, capRelArea * 2 + sideRelArea);

    if (r1 < capRelArea * 2) {

        // Select a point uniformly at random on a disk
        // @cite http://mathworld.wolfram.com/DiskPointPicking.html
        float a = random(0, G3D_TWO_PI);
        float r2 = sqrt(random(0, 1)) * r;
        p.x = cos(a) * r2;
        p.z = sin(a) * r2;

        N.x = 0;
        N.z = 0;
        if (r1 < capRelArea) {
            // Top
            p.y = h / 2.0f;
            N.y = 1;
        } else {
            // Bottom
            p.y = -h / 2.0f;
            N.y = -1;
        }
    } else {
        // Side
        float a = random(0, G3D_TWO_PI);
        N.x = cos(a);
        N.y = 0;
        N.z = sin(a);
        p.x = N.x * r;
        p.z = N.y * r;
        p.y = random(-h / 2.0f, h / 2.0f);
    }

    // Transform to world space
    CoordinateFrame cframe;
    getReferenceFrame(cframe);
    
    p = cframe.pointToWorldSpace(p);
    N = cframe.normalToWorldSpace(N);
}


Vector3 Cylinder::randomInteriorPoint() const {
    float h = height();
    float r = radius();

    // Create a random point in a standard cylinder and then rotate to the global frame.

    // Select a point uniformly at random on a disk
    // @cite http://mathworld.wolfram.com/DiskPointPicking.html
    float a = random(0, G3D_TWO_PI);
    float r2 = sqrt(random(0, 1)) * r;

    Vector3 p(  cos(a) * r2,
                random(-h / 2.0f, h / 2.0f),
                sin(a) * r2);

    // Transform to world space
    CoordinateFrame cframe;
    getReferenceFrame(cframe);
    
    return cframe.pointToWorldSpace(p);
}

} // namespace

// 2008-06 native G3DMeshBuilder (inactive): upstream tools/libs/g3d-6.09/source/G3Dcpp/MeshBuilder.cpp, verbatim.
#line 1 ".\\G3Dcpp\\MeshBuilder.cpp"
/**
  @file MeshBuilder.cpp

  @maintainer Morgan McGuire, matrix@graphics3d.com

  @created 2002-02-27
  @edited  2005-02-24
 */

#include "G3D/MeshBuilder.h"
#include "G3D/MeshAlg.h"

namespace G3D {

void MeshBuilder::setName(const std::string& n) {
    name = n;
}


void MeshBuilder::commit(std::string& n, Array<int>& indexArray, Array<Vector3>& outvertexArray) {
    n = name;

    // Make the data fit in a unit cube
    centerTriList();

    Array<int> toNew, toOld;

    if (close == MeshBuilder::AUTO_WELD) {
        Array<int> index;
        MeshAlg::createIndexArray(triList.size(), index);
        double minEdgeLen, maxEdgeLen, meanEdgeLen, medianEdgeLen;
        double minFaceArea, maxFaceArea, meanFaceArea, medianFaceArea;
        MeshAlg::computeAreaStatistics(triList, index,
            minEdgeLen, meanEdgeLen, medianEdgeLen, maxEdgeLen,
            minFaceArea, meanFaceArea, medianFaceArea, maxFaceArea);
        close = minEdgeLen * 0.1;
    }

    MeshAlg::computeWeld(triList, outvertexArray, toNew, toOld, close);

    // Construct triangles
    for (int t = 0; t < triList.size(); t += 3) {
        int index[3];

        for (int i = 0; i < 3; ++i) {
           index[i] = toNew[t + i];
        }

        // Throw out zero size triangles
        if ((index[0] != index[1]) &&
            (index[1] != index[2]) &&
            (index[2] != index[0])) {
            indexArray.append(index[0], index[1], index[2]);
        }
    }
}


void MeshBuilder::centerTriList() {
    // Compute the range of the vertices
    Vector3 vmin, vmax;

    computeBounds(vmin, vmax);

    Vector3 diagonal = vmax - vmin;
    double scale = max(max(diagonal.x, diagonal.y), diagonal.z) / 2;
    debugAssert(scale > 0);

    Vector3 translation = vmin + diagonal / 2;

    // Center and scale all vertices in the input list
    int v;

    //Matrix3 rot90 = Matrix3::fromAxisAngle(Vector3::UNIT_Y, toRadians(180)) * Matrix3::fromAxisAngle(Vector3::UNIT_X, toRadians(90));
    for (v = 0; v < triList.size(); ++v) {
        triList[v] = (triList[v] - translation) / scale;
        //triList[v] = rot90 * triList[v];
    }
}


void MeshBuilder::computeBounds(Vector3& min, Vector3& max) {
    min = Vector3::INF3; 
    max = -min;

    int v;
    for (v = 0; v < triList.size(); ++v) {
        min = min.min(triList[v]);
        max = max.max(triList[v]);
    }
}


void MeshBuilder::addTriangle(const Vector3& a, const Vector3& b, const Vector3& c) {
    triList.append(a, b, c);

	if (_twoSided) {
	    triList.append(c, b, a);
	}
}


void MeshBuilder::addQuad(const Vector3& a, const Vector3& b, const Vector3& c, const Vector3& d) {
    addTriangle(a, b, c);
    addTriangle(a, c, d);
}


void MeshBuilder::addTriangle(const Triangle& t) {
	addTriangle(t.vertex(0), t.vertex(1), t.vertex(2));
}

} // namespace

// 2008-06 native G3DPhysicsFrame (inactive): upstream tools/libs/g3d-6.09/source/G3Dcpp/PhysicsFrame.cpp, verbatim.
#line 1 ".\\G3Dcpp\\PhysicsFrame.cpp"
/**
 @file PhysicsFrame.cpp

 @maintainer Morgan McGuire, matrix@graphics3d.com
 
 @created 2002-07-09
 @edited  2006-01-25
*/

#include "G3D/PhysicsFrame.h"

namespace G3D {

PhysicsFrame::PhysicsFrame() {
    translation = Vector3::zero();
    rotation    = Quat();
}


PhysicsFrame::PhysicsFrame(
    const CoordinateFrame& coordinateFrame) {

    translation = coordinateFrame.translation;
    rotation    = Quat(coordinateFrame.rotation);
}


PhysicsFrame PhysicsFrame::operator*(const PhysicsFrame& other) const {
    PhysicsFrame result;

    result.rotation = rotation * other.rotation;
    result.translation = translation + rotation.toRotationMatrix() * other.translation;

    return result;
}


CoordinateFrame PhysicsFrame::toCoordinateFrame() const {
    CoordinateFrame f;
    
    f.translation = translation;
    f.rotation    = rotation.toRotationMatrix();

    return f;
}


PhysicsFrame PhysicsFrame::lerp(
    const PhysicsFrame&     other,
    float                   alpha) const {

    PhysicsFrame result;

    result.translation = translation.lerp(other.translation, alpha);
    result.rotation    = rotation.slerp(other.rotation, alpha);

    return result;
}


PhysicsFrame PhysicsFrame::integrate(
    float                   t,
    const PhysicsFrame&     dx) {

    PhysicsFrame result;

    result.translation = translation + t * dx.translation;
    result.rotation    = rotation * dx.rotation.pow(t); 

    return result;
}


PhysicsFrame PhysicsFrame::integrate(
    float                   t,
    const PhysicsFrame&     dx,
    const PhysicsFrame&     ddx) {

    PhysicsFrame result;

    // TODO: is this correct?
    result.translation = translation + t * dx.translation + t * t * ddx.translation;
    result.rotation    = rotation * dx.rotation.pow(t) * ddx.rotation.pow(t * t);

    return result;
}


void PhysicsFrame::deserialize(class BinaryInput& b) {
    translation.deserialize(b);
    rotation.deserialize(b);
}


void PhysicsFrame::serialize(class BinaryOutput& b) const {
    translation.serialize(b);
    rotation.serialize(b);
}


}; // namespace

// 2008-06 native G3DRay (inactive): upstream tools/libs/g3d-6.09/source/G3Dcpp/Ray.cpp, verbatim.
#line 1 ".\\G3Dcpp\\Ray.cpp"
/**
 @file Ray.cpp 
 
 @maintainer Morgan McGuire, matrix@graphics3d.com
 
 @created 2002-07-12
 @edited  2004-03-19
 */

#include "G3D/Ray.h"
#include "G3D/CollisionDetection.h"

namespace G3D {

Ray::Ray(class BinaryInput& b) {
	deserialize(b);
}


void Ray::serialize(class BinaryOutput& b) const {
	origin.serialize(b);
	direction.serialize(b);
}


void Ray::deserialize(class BinaryInput& b) {
	origin.deserialize(b);
	direction.deserialize(b);
}


Ray Ray::refract(
    const Vector3&  newOrigin,
    const Vector3&  normal,
    float           iInside,
    float           iOutside) const {

    Vector3 D = direction.refractionDirection(normal, iInside, iOutside);
    return Ray::fromOriginAndDirection(
        newOrigin + (direction + normal * (float)sign(direction.dot(normal))) * 0.001f, D);
}


Ray Ray::reflect(
    const Vector3&  newOrigin,
    const Vector3&  normal) const {

    Vector3 D = direction.reflectionDirection(normal);
    return Ray::fromOriginAndDirection(newOrigin + (D + normal) * 0.001f, D);
}


Vector3 Ray::intersection(const Plane& plane) const {
    float d;
    Vector3 normal = plane.normal();
    plane.getEquation(normal, d);
    float rate = direction.dot(normal);

    if (rate >= 0.0f) {
        return Vector3::inf();
    } else {
        float t = -(d + origin.dot(normal)) / rate;

        return origin + direction * t;
    }
}


float Ray::intersectionTime(const class Sphere& sphere) const {
    Vector3 dummy;
    return CollisionDetection::collisionTimeForMovingPointFixedSphere(
            origin, direction, sphere, dummy);
}


float Ray::intersectionTime(const class Plane& plane) const {
    Vector3 dummy;
    return CollisionDetection::collisionTimeForMovingPointFixedPlane(
            origin, direction, plane, dummy);
}


float Ray::intersectionTime(const class Box& box) const {
    Vector3 dummy;
    float time = CollisionDetection::collisionTimeForMovingPointFixedBox(
            origin, direction, box, dummy);

    if ((time == inf()) && (box.contains(origin))) {
        return 0.0f;
    } else {
        return time;
    }
}


float Ray::intersectionTime(const class AABox& box) const {
    Vector3 dummy;
    bool inside;
    float time = CollisionDetection::collisionTimeForMovingPointFixedAABox(
            origin, direction, box, dummy, inside);

    if ((time == inf()) && inside) {
        return 0.0f;
    } else {
        return time;
    }
}

}

// 2008-06 native G3DedgeFeatures (inactive): upstream tools/libs/g3d-6.09/source/GLG3Dcpp/edgeFeatures.cpp, verbatim.
#line 1 ".\\glg3dcpp\\edgeFeatures.cpp"
/**
 @file edgeFeatures.cpp
 
 @maintainer Morgan McGuire, morgan@graphics3d.com
 
 @created 2004-04-20
 @edited  2004-04-25
 */

#include "GLG3D/edgeFeatures.h"
#include "GLG3D/RenderDevice.h"
#include "GLG3D/VAR.h"

namespace G3D {

void drawFeatureEdges(RenderDevice* renderDevice, const PosedModelRef& model, float creaseAngle) {

    float dotThreshold = max(cosf(creaseAngle), 0.0f);

    bool drawCreases = (creaseAngle <= G3D_PI / 2);

    const Vector3 wsEye = renderDevice->getCameraToWorldMatrix().translation;

    const Array<MeshAlg::Edge>&     edgeArray   = model->weldedEdges();
    const Array<Vector3>&           faceNormal  = model->objectSpaceFaceNormals(drawCreases);
    const Array<MeshAlg::Face>&     faceArray   = model->weldedFaces();
    const Array<Vector3>&           vertexArray = model->objectSpaceGeometry().vertexArray;

    // Work in the object space of the model so we don't
    // have to transform the geometry. 
    const CoordinateFrame           cframe      = model->coordinateFrame();
    const Vector3                   eye         = cframe.pointToObjectSpace(wsEye);

    // Compute backfaces
    static Array<bool> backface;
    backface.resize(faceNormal.size(), DONT_SHRINK_UNDERLYING_ARRAY);
    for (int f = faceNormal.size() - 1; f >= 0; --f) {
        // View vector
        const Vector3 V = (eye - vertexArray[faceArray[f].vertexIndex[0]]);
        backface[f] = faceNormal[f].dot(V) < 0;
    }

    // Find contour edges
    static Array<Vector3> cpuVertexArray;
    cpuVertexArray.resize(0, DONT_SHRINK_UNDERLYING_ARRAY);
    for (int e = edgeArray.size() - 1; e >= 0; --e) {
        const MeshAlg::Edge& edge = edgeArray[e];

        const int f0 = edge.faceIndex[0];
        const int f1 = edge.faceIndex[1];

        if (
            // Boundaries:
            (f0 == MeshAlg::Face::NONE) ||
            (f1 == MeshAlg::Face::NONE) ||

            // Contours:
            (backface[f0] ^ backface[f1]) ||

            // Front-face creases:
            (drawCreases &&
             (faceNormal[f0].dot(faceNormal[f1]) <= dotThreshold) && 
             ! (backface[f0] && backface[f1]))) {

            cpuVertexArray.append(
                vertexArray[edge.vertexIndex[0]], 
                vertexArray[edge.vertexIndex[1]]);
        }
    }

    VARAreaRef varArea = VARArea::create(cpuVertexArray.size() * sizeof(Vector3));
    VAR gpuVertexArray(cpuVertexArray, varArea);

    renderDevice->pushState();
        renderDevice->setObjectToWorldMatrix(cframe);
        renderDevice->beginIndexedPrimitives();
            renderDevice->setVertexArray(gpuVertexArray);
            renderDevice->sendSequentialIndices(RenderDevice::LINES, cpuVertexArray.size());
        renderDevice->endIndexedPrimitives();
    renderDevice->popState();
}

}

#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ShootTools.h"

namespace RBX {
PV RocketTool::launch(const UIEvent& event, const G3D::CoordinateFrame& frame) {
    G3D::Vector3 hit;
    G3D::Vector3 forward = getPart(event, 0, hit) ? (hit-frame.translation).direction() : frame.lookVector();
    G3D::CoordinateFrame result;
    result.lookAt(forward);
    G3D::Vector3 position;
    position = forward;
    position *= 5.0f;
    position += frame.translation;
    result.translation = position;
    return PV(result, Velocity::zero());
}
}

#include "util/Units.h"
#include "v8kernel/Constants.h"
#include <math.h>

namespace RBX {
float __cdecl ballisticAngle(float,float,float,float);
PV SlingshotTool::launch(const UIEvent& event,const G3D::CoordinateFrame& frame) {
 float unused1=0,unused2=0;
 G3D::Vector3 hit;
 PartInstance* part=getPart(event,0,hit);
 G3D::Vector3 direction=part?(hit-frame.translation).direction():frame.lookVector();
 G3D::Vector3 position=frame.translation+direction*3.0f;
 if(!part){
  G3D::CoordinateFrame launchFrame(position);
  return PV(launchFrame,Velocity(direction*85.0f,G3D::Vector3::zero()));
 } else {
  G3D::Vector3 delta=hit;delta-=position;
  float height=delta.y;delta.y=0;
  float distance=delta.unitize(0.000001f);
  float angle=ballisticAngle(85.0f,distance,height,Units::kmsAccelerationToRbx(Constants::getKmsGravity()).y);
  delta.y=sinf(angle);
  float c=cosf(angle);
  delta.x*=c;delta.z*=c;
  G3D::CoordinateFrame launchFrame(position);
  return PV(launchFrame,Velocity(delta*85.0f,G3D::Vector3::zero()));
 }
}
int SlingshotTool::getShootSound() { return 6; }
}

#include "axis-vector-negation/G3D/Vector3.h"
#include "G3D/Vector3.h"
#include "G3D/g3dmath.h"
#include "G3D/stringutils.h"
#include "G3D/TextInput.h"
#include "G3D/TextOutput.h"
#include "G3D/Vector3int16.h"
#include "G3D/Matrix3.h"
#include "G3D/Vector2.h"

namespace G3D {
Vector2 Vector3::xy() const  { return Vector2       (x, y); }
}

#include "ActiveDocView.h"
#include "CRobloxDoc.h"

// Original 00405aa0, cdecl; historical function name remains unknown.
extern CRobloxDoc* activeRobloxDoc;
void setActiveDocument(bool active, CRobloxDoc* document)
{
    boost::shared_ptr<RBX::DataModel> previous(activeDocDataModel);
    if (active) {
        activeRobloxDoc = document;
        activeDocDataModel = document->getDataModel();
    } else {
        if (document == activeRobloxDoc) activeRobloxDoc = NULL;
        if (document->getDataModel() == activeDocDataModel) activeDocDataModel.reset();
    }
    if (activeDocDataModel != previous) {
        for (std::set<ActiveDocView*>::iterator it = activeDocViews.begin(); it != activeDocViews.end(); ++it)
            (*it)->update(activeDocDataModel, previous);
    }
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Tree<std::_Tset_traits<ActiveDocView *,std::less<ActiveDocView *>,std::allocator<ActiveDocView *>,0> >;

// INFERRED: two bool globals set from one argument; addresses fixed by link layout
extern "C" bool g_flag_0094065c;
extern "C" bool g_flag_009413c0;

extern "C" void fn_004d71a0(bool value)
{
    g_flag_0094065c = value;
    g_flag_009413c0 = value;
}

// INFERRED: the target is __stdcall with 1 argument (ret 4). It never sets ecx, so ecx
// reaches the callees unchanged; the callees are declared with no arguments so the
// compiler leaves ecx alone.
extern "C" void __cdecl fn_004e68b0(); // PartChunk::invalidateMaterial
extern "C" void __cdecl fn_004e6740(); // PartChunk::invalidateMesh

// INFERRED: the compared values are addresses of unknown globals (likely property descriptors).
extern "C" char g_0097b57c;
extern "C" char g_00975f14;
extern "C" char g_00975ef8;
extern "C" char g_00975f30;
extern "C" char g_00975f68;
extern "C" char g_00975f4c;

extern "C" void __stdcall fn_004e6bc0(const void* type)
{
    if (type == &g_0097b57c)
        goto call_6740;
    if (type == &g_00975f14)
        goto call_68b0;
    if (type == &g_00975ef8)
        goto call_68b0;
    if (type == &g_00975f30)
        goto call_68b0;
    if (type == &g_00975f68)
        goto call_6740;
    if (type == &g_00975f4c)
        goto call_6740;
    return;

call_68b0:
    fn_004e68b0();
    return;

call_6740:
    fn_004e6740();
    return;
}

// 2008-06 native RBX::ViewNew::ViewRbxGfx leaves (inactive; document-swap flags, /O2). Rows: getMeshDetail 004d76d0,
// updateSettings 004db660, getRenderStats 004db6f0 (all three shared with ViewG3D by ICF), invalidateLighting 004d7180;
// getWorkspace 004d7370 (shared with ViewG3D by ICF; dataModel->workspace +0x204 through the committed native
// DataModel.h / Workspace.h). getShadingQuality 0064a390 and updateLighting 0047d410 are ICF-folded with unrelated
// code and recorded as folded. The ctor / dtor (Lighting and workspace connections, mesh-cache flushes), render (its
// 004dab50 lighting helper) and onWorkspaceDescendentAdded need declarations owned elsewhere and are not built.
// suppressSkybox 004d9c90 uses the Lighting2008.h getters and the RenderNew::RenderScene shadowColor (+0x328).
#define NOMINMAX
#include "RenderLib/ViewNew2008.h"
#include "RenderLib/RenderSceneNew2008.h"
#include "v8datamodel/Lighting2008.h"
#include "v8tree/Service.h"

namespace RBX
{
	namespace ViewNew
	{
		float ViewRbxGfx::getShadingQuality() const
		{
			return renderLibScene->getShadingQuality();
		}

		float ViewRbxGfx::getMeshDetail() const
		{
			return renderLibScene->getMeshDetail();
		}

		void ViewRbxGfx::updateSettings(float shadingQuality, float meshDetail, bool shadows, float cameraDistance)
		{
			renderLibScene->setThrottle(shadingQuality, meshDetail, shadows, cameraDistance);
		}

		// 004d9c90: Lighting from ServiceProvider::create<Lighting>() 004b3870 on dataModel (+0x14, null-checked);
		// renderLibScene (+0x8) slot 1 presetLighting(NULL sky, skyParameters +0x130 (copy 004d7020), ambientTop +0x228,
		// ambientBottom +0x234); colorClearValue (+0x14) = clearColor +0x244; then __RTDynamicCast RenderSceneBase
		// 00941194 -> RenderNew::RenderScene 009411c4 and shadowColor (+0x328) = Lighting shadowColor +0x254.
		void ViewRbxGfx::suppressSkybox()
		{
			Lighting* lighting = ServiceProvider::create<Lighting>(static_cast<ServiceProvider*>(dataModel.get()));
			renderLibScene->presetLighting(NULL, lighting->getSkyParameters(),
			                               lighting->getAmbientTop(), lighting->getAmbientBottom());
			renderLibScene->colorClearValue = lighting->getClearColor();
			dynamic_cast<RenderNew::RenderScene*>(renderLibScene.get())->shadowColor = lighting->getShadowColor();
		}

		Instance* ViewRbxGfx::getWorkspace()
		{
			return dataModel->getWorkspace();
		}

		RenderStats& ViewRbxGfx::getRenderStats()
		{
			return renderLibScene->renderStats;
		}

		void ViewRbxGfx::updateLighting()
		{
		}

		void ViewRbxGfx::invalidateLighting(bool updateSkybox)
		{
			lightingValid = false;
			if (updateSkybox)
				skyValid = false;
		}
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::auto_ptr<RBX::RenderBase::RenderSceneBase>;
template class std::deque<G3D::Token,std::allocator<G3D::Token> >;

// 004e9e80: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "ViewNew/PartChunk.h"
#include "v8tree/Instance.h"

typedef boost::_bi::bind_t<void,boost::_mfi::mf1<void,RBX::ViewNew::PartChunk,boost::shared_ptr<RBX::Instance> >,boost::_bi::list2<boost::_bi::value<RBX::ViewNew::PartChunk *>,boost::arg<1> > > F;
template boost::slot<boost::function<void (boost::shared_ptr<RBX::Instance>), std::allocator<void> > >::slot(const F&);

// INFERRED: object layout {void* px; void* pn; sub-object at +8}; arg is a pair of dwords.
struct Pair { int a; int b; };
struct Obj { int px; int pn; };

#include <string>
namespace G3D { class CoordinateFrame; }
namespace RBX {
template<typename T> class StringConverter;
template<>
class StringConverter<G3D::CoordinateFrame> {
public:
    static bool convertToValue(const std::string& text, G3D::CoordinateFrame& value); // 0060a2f0 (body AutoRecover_0060a2f0.cpp: always false)
    static std::string convertToString(const G3D::CoordinateFrame& value);
};
}
extern "C" char g_00826be0_004d8700[];
// INFERRED: convertToValue-clone ctor (body AutoRecover_004d8700.cpp, adapted signature).
extern "C" int __fastcall fn_004d8700(void* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    *(int*)self = 0;
    if (!RBX::StringConverter<G3D::CoordinateFrame>::convertToValue(*reinterpret_cast<const std::string*>(local), *reinterpret_cast<G3D::CoordinateFrame*>(local))) {
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        *(int*)self = ((int)&g_00826be0_004d8700);
        return (int)self;
    }
    *(int*)self = 0;
    return (int)self;
}
#include <new>
// 006a0920: ::operator new(size) (6-byte import thunk jmp [IAT]; ??2@YAPAXI@Z)
// 0041ad40: boost::signals::detail::slot_base::data_t ctor (real header type, placement-new at call site).
#include <boost/shared_ptr.hpp>
// 0041b0f0: boost::shared_ptr<slot_base::data_t>::reset<data_t> (registry pdb mangling).
extern "C" int __fastcall fn_00595840(void* self, int unusedEdx);

extern "C" Obj* __fastcall fn_004d9610(Obj* self, int unusedEdx, Pair* arg)
{
    self->px = 0;
    self->pn = 0;
    fn_004d8700((char*)self + 8, 0, arg->a, arg->b, 0);
    void* d = (void*)::operator new(0x28);
    if (d)
        new (d) boost::signals::detail::slot_base::data_t(); // 0041ad40
    reinterpret_cast<boost::shared_ptr<boost::signals::detail::slot_base::data_t>*>(self)->reset((boost::signals::detail::slot_base::data_t*)d); // 0041b0f0
    fn_00595840(self, 0);
    return self;
}

extern "C" char g_00826df8[];   // INFERRED: unnamed global at 0x00826df8 in the original

// INFERRED: layout of the target object; only the first dword (vtable-like tag) and the pair at +8 are touched.
struct Local_004dba40 {
    int tag;
    int pad;
    int v[2];
};

// (StringConverter<CoordinateFrame> declared above at the fn_004d8700 region.)

extern "C" Local_004dba40* __fastcall fn_004dba40(Local_004dba40* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    *(int*)self = 0;
    if (!RBX::StringConverter<G3D::CoordinateFrame>::convertToValue(*reinterpret_cast<const std::string*>(local), *reinterpret_cast<G3D::CoordinateFrame*>(local))) { // 0060a2f0
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        *(int*)self = ((int)&g_00826df8);
        return self;
    }
    *(int*)self = 0;
    return self;
}

// INFERRED: hash-table iterator (bucket index, node, bucket count, bucket array, end flag); postfix ++ returns old state in *out.
struct HashNode {
    int pad[5];
    HashNode* next; // 0x14
};

struct HashIter {
    int bucket;         // 0x00
    HashNode* node;     // 0x04
    int f8;             // 0x08
    int bucketCount;    // 0x0c
    HashNode** buckets; // 0x10
    union {
        int f14;
        char done;      // 0x14
    };
};

extern "C" HashIter* __fastcall fn_004e6cf0(HashIter* self, int unusedEdx, HashIter* out, int unusedPostfix)
{
    HashIter old = *self;
    *out = old;

    HashNode* n = self->node->next;
    self->node = n;
    while (!n) {
        ++self->bucket;
        if (self->bucket >= self->bucketCount) {
            self->done = 1;
            break;
        }
        n = self->buckets[self->bucket];
        self->node = n;
    }
    return out;
}

#include <intrin.h>

// INFERRED: layout from the disassembly. Only the touched offsets are modeled.
struct SpCountedBase {
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    long useCount;
    long weakCount;
};

struct ViewNewDerived {
    void* vtbl;
    char pad0[0xdc - 4];
    SpCountedBase* pn;
    char connB[0x14];
    char connA[0x14];
};

extern "C" void __fastcall fn_005954b0(void* self, int unusedEdx); // boost::signals::scoped_connection::~scoped_connection
extern "C" void __fastcall fn_004e8250(void* self, int unusedEdx); // RBX::ViewNew::PartChunk::~PartChunk
extern "C" char g_00826f2c[]; // INFERRED: derived-class vtable

extern "C" void __fastcall fn_004e85f0(ViewNewDerived* self, int unusedEdx)
{
    // INFERRED: SEH unwind (states 2..0) comes from member dtors in the original; modeled as plain calls.
    self->vtbl = g_00826f2c;
    fn_005954b0(self->connA, 0);
    fn_005954b0(self->connB, 0);

    SpCountedBase* p = self->pn;
    if (p) {
        if (_InterlockedDecrement(&p->useCount) == 0) {
            p->dispose();
            if (_InterlockedDecrement(&p->weakCount) == 0)
                p->destroy();
        }
    }
    fn_004e8250(self, 0);
}

struct Slot { int a; int b; int c; };
extern "C" void* __stdcall fn_005875e0(void* desc);
struct SpCounted_4e8e70 { virtual void dispose(); virtual void destroy(); long use; long weak; };
struct SharedCount_4e8e70 { SpCounted_4e8e70* pi; };
struct SlotData_4e8e70 { int unk0; int unk4; int unk8; };
struct SlotImpl_4e8e70 { char pad[0x1c]; SlotData_4e8e70* data; };
struct Slot_4e8e70 { SlotImpl_4e8e70* impl; int unk4; char function[1]; };
struct Connection_4e8e70 { int unk0; void* weakPtr; void* weakCnt; bool blocked; };
struct AnyHolder_4e8e70 { virtual void destroyDeleting(int flags); };
#include <boost/shared_ptr.hpp>
// 0042a800: boost::detail::shared_count ctor template<int>(int*) (registry pdb mangling).
// 0047d410: RBX::IRenderable::~IRenderable (registry pdb mangling; the sketch's p, p
// arguments are dropped - the real callee is thiscall with no parameters; IRenderable is
// already declared in this TU).
#include <boost/any.hpp>
// 004b1aa0: boost::any ctor from boost::function<void(float,float)> (registry pdb mangling).
#include <boost/signals/slot.hpp>
// 004915b0: boost::signals::detail::slot_base::get_data() const (boost 1.34 slot.hpp:36, public).
extern "C" Connection_4e8e70* __fastcall fn_0056a900(void* self, int unusedEdx, Connection_4e8e70* ret, void* slotData, void* any, void* group);
// INFERRED: signal connect returning Connection (body AutoRecover_004e8e70.cpp, adapted signature).
extern "C" int __fastcall fn_004e8e70(void* selfPtr, int unusedEdx, void* a1, void* a2, void* a3, int a4)
{
    Connection_4e8e70* ret = (Connection_4e8e70*)a1;
    int* value = (int*)a2;
    Slot_4e8e70* slot = (Slot_4e8e70*)a3;
    SlotData_4e8e70* sd = slot->impl->data;
    if (sd == 0 || sd->unk8 == 0) {
        ret->weakPtr = 0;
        ret->weakCnt = 0;
        ret->blocked = false;
        return (int)ret;
    }
    int* p = (int*)::operator new(4);
    if (p)
        *p = *value;
    SharedCount_4e8e70 sc;
    new (&sc) boost::detail::shared_count(p); // 0042a800
    SharedCount_4e8e70 tmp;
    reinterpret_cast<RBX::IRenderable*>(&tmp)->~IRenderable(); // 0047d410
    struct { void* a; void* b; } anyStore;
    new (&anyStore) boost::any(*reinterpret_cast<boost::function<void (float, float)>*>(slot->function)); // 004b1aa0
    struct { void* p; void* c; } dataPtr;
    new (&dataPtr) boost::shared_ptr<boost::signals::detail::slot_base::data_t>(reinterpret_cast<boost::signals::detail::slot_base*>(slot)->get_data()); // 004915b0
    char group[8];
    Connection_4e8e70* r = fn_0056a900(selfPtr, 0, ret, dataPtr.p, &anyStore, group);
    AnyHolder_4e8e70* h = (AnyHolder_4e8e70*)anyStore.a;
    if (h)
        h->destroyDeleting(1);
    SpCounted_4e8e70* pi = sc.pi;
    if (pi) {
        if (_InterlockedDecrement(&pi->use) == 0) {
            pi->dispose();
            if (_InterlockedDecrement(&pi->weak) == 0)
                pi->destroy();
        }
    }
    return (int)r;
}

// INFERRED: 5875e0 takes one stack arg (no ecx set); remaining 4 pushes feed 4e8e70.
extern "C" Slot* __fastcall fn_004e9020(void* self, int unusedEdx, Slot* out, void* desc, void* a3, void* a4)
{
    volatile int zero = 0;
    (void)zero;
    if (desc) {
        void* sig = fn_005875e0(desc);
        fn_004e8e70((char*)sig + 0x10, 0, out, &a4, a3, 0);
        return out;
    }
    out->b = 0;
    out->c = 0;
    *((char*)out + 0xc) = 0;
    return out;
}

// INFERRED: G3D Table<MeshDirectedEdgeKey, Array<int>>::set. Node layout and
// helper roles are guessed from the disassembly; I did not compile or diff this.

#include <G3D/System.h>
struct HashTable47880 { int pad0; int count; void** buckets; int numBuckets; };
extern "C" void __fastcall fn_004e7880(HashTable47880* self, int unusedEdx, HashTable47880* other);
// 004e6f50: G3D Table Node::clone() chain copy (G3D/Table.h:164 Node::clone; Node layout from
// AutoRecover_004e93b0 Node {hashCode, key, ArrayInt value[16], next}, alloc 0x1c via System::malloc).
struct CloneNode4e6f50 {
    unsigned int hashCode;
    unsigned int key;
    char value[16];
    CloneNode4e6f50* next;
    CloneNode4e6f50* clone() {
        CloneNode4e6f50* nn = (CloneNode4e6f50*)G3D::System::malloc(0x1c); // 00508530
        if (nn) {
            nn->hashCode = hashCode;
            nn->key = key;
            fn_004e7880((HashTable47880*)&nn->value, 0, (HashTable47880*)&value);
            nn->next = next ? next->clone() : 0;
        }
        return nn;
    }
};
extern "C" int __fastcall fn_004e6f50(void* self)
{
    return (int)((CloneNode4e6f50*)self)->clone();
}
extern "C" void __fastcall fn_004e7880(HashTable47880* self, int unusedEdx, HashTable47880* other)
{
    self->count = other->count;
    self->numBuckets = other->numBuckets;
    self->buckets = (void**)G3D::System::alignedMalloc(self->numBuckets * 4, 16); // 00508580
    G3D::System::memset(self->buckets, 0, self->numBuckets * 4); // 00508a30
    for (int i = 0; i < self->numBuckets; ++i) {
        if (other->buckets[i]) {
            self->buckets[i] = (void*)fn_004e6f50(other->buckets[i]);
        }
    }
}
// 006a165b: compiler helper __ehvec_dtor(ptr, size, count, dtor) - expanded to an explicit loop.
namespace G3D { class VertexAndPixelShader; }
// 00502a70: G3D::ReferenceCountedPointer<VertexAndPixelShader>::zeroPointer (registry mangled
// name; defined via qualified destructor call, cf. fn_00540370 recovery in Pair.cpp).
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx)
{
    reinterpret_cast<G3D::ReferenceCountedPointer<G3D::VertexAndPixelShader>*>(self)->~ReferenceCountedPointer();
}
// 00507d00: G3D::System::free; 00507d20: G3D::System::alignedFree (registry mangled names).
struct TableNode4d7e30 { int pad[4]; int value; TableNode4d7e30* next; };
struct Table4d7e30 { int unused0; int _size; TableNode4d7e30** bucket; int numBuckets; };
// INFERRED: hash-table clear-and-deallocate (body AutoRecover_004d7e30.cpp).
extern "C" int __fastcall fn_004d7e30(Table4d7e30* self)
{
    for (int i = 0; i < self->numBuckets; ++i) {
        TableNode4d7e30* node = self->bucket[i];
        while (node) {
            TableNode4d7e30* next = node->next;
            for (int k = 0; k < 1; ++k)
                reinterpret_cast<void(__thiscall*)(void*)>(&fn_00502a70)((char*)&node->value + k * 4); // 006a165b __ehvec_dtor
            G3D::System::free(node); // 00507d00
            node = next;
        }
    }
    G3D::System::alignedFree(self->bucket); // 00507d20
    self->bucket = 0;
    self->numBuckets = 0;
    self->_size = 0;
    return 0;
}
struct Table1648940 { void* vptr; int count; void* buffer; int capacity; };
struct Obj_004e8940 { int field0; int field4; Table1648940 table; int field18; };
extern "C" void* g_00826c0c[];
// INFERRED: container ctor (body AutoRecover_004e8940.cpp), adapted to the sketch signature.
extern "C" int __fastcall fn_004e8940(void* selfPtr, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    Obj_004e8940* self = (Obj_004e8940*)selfPtr;
    Table1648940 src;
    src.vptr = (void*)a2; src.count = a3; src.buffer = (void*)a4; src.capacity = a5;
    self->field4 = 0;
    self->table.vptr = (void*)g_00826c0c;
    self->table.capacity = 10;
    self->table.count = 0;
    self->table.buffer = G3D::System::alignedMalloc(0x28, 0x10); // 00508580
    G3D::System::memset(self->table.buffer, 0, (unsigned)self->table.capacity * 4); // 00508a30
    self->field4 = a1;
    if (&self->table != &src) {
        fn_004d7e30((Table4d7e30*)&self->table);
        fn_004e7880((HashTable47880*)&self->table, 0, (HashTable47880*)&src);
    }
    self->field0 = a6;
    self->field18 = a7;
    src.vptr = (void*)g_00826c0c;
    fn_004d7e30((Table4d7e30*)&src);
    return (int)self;
}
// (fn_004d7e30 defined above)
// 004e5e10: G3D::Table<MeshDirectedEdgeKey, Array<int> >::resize (registry pdb mangling;
// private member in Table.h, so the body is defined locally from Table.h:190 resize logic).
struct ResizeNode4e5e10 {
    unsigned int hashCode;
    unsigned int key;
    char value[16];
    ResizeNode4e5e10* next;
};
struct ResizeTable4e5e10 {
    void* vtbl;
    int count;
    ResizeNode4e5e10** bucket;
    unsigned int numBuckets;
};
extern "C" void __fastcall fn_004e5e10(ResizeTable4e5e10* self, int unusedEdx, int newNumBuckets)
{
    ResizeNode4e5e10** oldBucket = self->bucket;
    self->bucket = (ResizeNode4e5e10**)G3D::System::alignedMalloc(sizeof(ResizeNode4e5e10*) * newNumBuckets, 16);
    G3D::System::memset(self->bucket, 0, sizeof(ResizeNode4e5e10*) * newNumBuckets);
    for (int b = 0; b < (int)self->numBuckets; b++) {
        ResizeNode4e5e10* node = oldBucket[b];
        while (node != 0) {
            ResizeNode4e5e10* nextNode = node->next;
            int i = node->hashCode % newNumBuckets;
            node->next = self->bucket[i];
            self->bucket[i] = node;
            node = nextNode;
        }
    }
    G3D::System::alignedFree(oldBucket);
    self->numBuckets = newNumBuckets;
}

// INFERRED: vtable of the 16-byte Array<int> temporary
extern "C" void* g_00826c0c[];

struct ArrayInt { // INFERRED: 16-byte G3D Array<int> with vtable
    void* vtbl; int a, b, c;
};

struct Node {
    unsigned int hashCode; // INFERRED
    unsigned int key;
    ArrayInt value;
    Node* next;
};

struct EdgeTable {
    void* vtbl;
    int count;
    Node** bucket;
    unsigned int numBuckets;
};

extern "C" void __fastcall fn_004e93b0(EdgeTable* self, int unusedEdx, const unsigned int* key, const ArrayInt* value)
{
    unsigned int hash = *key;
    unsigned int b = hash % self->numBuckets;
    Node* n = self->bucket[b];

    if (n == 0) {
        void* mem = G3D::System::malloc(0x1c);
        Node* nn = 0;
        if (mem) {
            ArrayInt tmp;
            tmp.vtbl = g_00826c0c;
            fn_004e7880((HashTable47880*)&tmp, 0, (HashTable47880*)(int)value);
            nn = (Node*)fn_004e8940(mem, 0, tmp.a, 0, 0, 0, 0, 0, 0);
        }
        self->bucket[b] = nn;
        ++self->count;
        return;
    }

    bool found = false;
    int depth = 1;
    Node* p = n;
    do {
        found = (p->hashCode == hash);
        if (hash == p->hashCode && p->key == hash) {
            if (&p->value != value) {
                fn_004d7e30((Table4d7e30*)&p->value);
                fn_004e7880((HashTable47880*)&p->value, 0, (HashTable47880*)(int)value);
            }
            return;
        }
        p = p->next;
        ++depth;
    } while (p);

    if (!found && depth > 5 && self->numBuckets < (unsigned)(self->count * 20)) {
        fn_004e5e10((ResizeTable4e5e10*)self, 0, self->numBuckets * 2 + 1);
    }
    b = hash % self->numBuckets;
    void* mem = G3D::System::malloc(0x1c);
    Node* nn = 0;
    if (mem) {
        ArrayInt tmp;
        tmp.vtbl = g_00826c0c;
        fn_004e7880((HashTable47880*)&tmp, 0, (HashTable47880*)(int)value);
        nn = (Node*)fn_004e8940(mem, 0, tmp.a, hash, (int)self->bucket[b], 0, 0, 0, 0);
    }
    self->bucket[b] = nn;
    ++self->count;
}

// INFERRED: the CRT header in this toolchain does not declare this, so declare the MSVCR90 import here.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: layouts reconstructed from raw offsets in the disassembly.
struct TreeNode {
    TreeNode* left;    // +0
    TreeNode* parent;  // +4
    TreeNode* right;   // +8
    int data[5];       // +0xc .. +0x1f (key/value storage)
    char color;        // +0x20
    char isnil;        // +0x21
};

struct TreeIter {
    void* proxy;
    TreeNode* node;
};

struct TreeObj {
    void* proxy;       // +0
    int pad4;          // +4
    int comp;          // +8 (comparator, address passed as 'this')
    int pad0c[3];      // +0xc
    TreeNode* head;    // +0x18
    unsigned size;     // +0x1c
};

struct UE { int v; }; // INFERRED layout (name-only for mangling; pair instantiation needs completeness)
struct TreeInsertVec : std::_Tree<std::_Tmap_traits<int, UE, std::less<int>, std::allocator<std::pair<const int, UE> >, false> > {
    iterator insertNodeRaw(bool b, void* n, const std::pair<const int, UE>& v) { return this->_Insert(b, (_Node*)n, v); }
};
// 004e7ad0: std::_Tree<_Tmap_traits<int,UE,...>>::_Insert (registry mangled name, server MATCH).
extern "C" int __fastcall fn_004e6170(void* self, int unusedEdx, const void* a1, const void* a2);
extern "C" TreeIter* __fastcall fn_004e8c40(void* self, int unusedEdx, TreeIter* out, const int* val);
extern "C" void __fastcall fn_004e6270(TreeIter* it);   // const_iterator::_Dec
extern "C" void __fastcall fn_004d7240(TreeIter* it);   // const_iterator::_Inc
extern "C" char __fastcall fn_005ecca0(TreeIter* self, int unusedEdx, TreeIter* other); // iterator ==

extern "C" TreeIter* __fastcall fn_004e9c50(TreeObj* self, int unusedEdx, TreeIter* ret,
                                            void* hintProxy, TreeNode* hintNode, const int* val)
{
    TreeObj* t = self;
    if (t->size == 0) {
        *reinterpret_cast<TreeInsertVec::iterator*>(ret) = reinterpret_cast<TreeInsertVec*>(t)->insertNodeRaw(1 != 0, t->head, *reinterpret_cast<const std::pair<const int, UE>*>(val));
        return ret;
    }

    TreeNode* begin = t->head->left;
    if (!hintProxy || hintProxy != t->proxy)
        _invalid_parameter_noinfo();

    if (hintNode == begin) {
        int a = val[3];
        int b = hintNode->data[3];
        bool less;
        if (a < b)
            less = true;
        else if (a > b)
            less = false;
        else
            less = (const void*)val < (const void*)&hintNode->data[0];
        if (less) {
            *reinterpret_cast<TreeInsertVec::iterator*>(ret) = reinterpret_cast<TreeInsertVec*>(t)->insertNodeRaw(1 != 0, hintNode, *reinterpret_cast<const std::pair<const int, UE>*>(val));
            return ret;
        }
    } else {
        TreeNode* head = t->head;
        if (!hintProxy || hintProxy != t->proxy)
            _invalid_parameter_noinfo();

        if (hintNode == head) {
            TreeNode* last = t->head->right;
            if (fn_004e6170(&t->comp, 0, &last->data[0], val) & 0xff) {
                *reinterpret_cast<TreeInsertVec::iterator*>(ret) = reinterpret_cast<TreeInsertVec*>(t)->insertNodeRaw(0 != 0, last, *reinterpret_cast<const std::pair<const int, UE>*>(val));
                return ret;
            }
        } else {
            bool tryNext = true;
            if (fn_004e6170(&t->comp, 0, val, &hintNode->data[0]) & 0xff) {
                TreeIter it;
                it.proxy = hintProxy;
                it.node = hintNode;
                fn_004e6270(&it);
                TreeNode* prev = it.node;
                if (fn_004e6170(&t->comp, 0, &prev->data[0], val) & 0xff) {
                    if (prev->right->isnil)
                        *reinterpret_cast<TreeInsertVec::iterator*>(ret) = reinterpret_cast<TreeInsertVec*>(t)->insertNodeRaw(0 != 0, prev, *reinterpret_cast<const std::pair<const int, UE>*>(val));
                    else
                        *reinterpret_cast<TreeInsertVec::iterator*>(ret) = reinterpret_cast<TreeInsertVec*>(t)->insertNodeRaw(1 != 0, hintNode, *reinterpret_cast<const std::pair<const int, UE>*>(val));
                    return ret;
                }
                tryNext = true;
            }
            if (tryNext && (fn_004e6170(&t->comp, 0, &hintNode->data[0], val) & 0xff)) {
                TreeIter its[2];
                its[0].proxy = hintProxy;
                its[0].node = hintNode;
                its[1].proxy = t->proxy;
                its[1].node = t->head;
                fn_004d7240(&its[0]);
                char atEnd = fn_005ecca0(&its[0], 0, &its[1]);
                TreeNode* next = its[0].node;
                if (atEnd || (fn_004e6170(&t->comp, 0, val, &next->data[0]) & 0xff)) {
                    if (hintNode->right->isnil)
                        *reinterpret_cast<TreeInsertVec::iterator*>(ret) = reinterpret_cast<TreeInsertVec*>(t)->insertNodeRaw(0 != 0, hintNode, *reinterpret_cast<const std::pair<const int, UE>*>(val));
                    else
                        *reinterpret_cast<TreeInsertVec::iterator*>(ret) = reinterpret_cast<TreeInsertVec*>(t)->insertNodeRaw(1 != 0, next, *reinterpret_cast<const std::pair<const int, UE>*>(val));
                    return ret;
                }
            }
        }
    }

    TreeIter tmp;
    TreeIter* r = fn_004e8c40(t, 0, &tmp, val);
    ret->proxy = r->proxy;
    ret->node = r->node;
    return ret;
}

extern "C" char g_00826ea8[];   // INFERRED: unnamed global at 0x00826ea8 in the original

// INFERRED: object layout is a vptr at +0 and a two-dword payload at +8.
struct Local_004e9e80 {
    int dummy;
};

// (convertToValue declared above at the fn_004dba40 region.)

extern "C" Local_004e9e80* __fastcall fn_004e9e80(Local_004e9e80* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    *(int*)self = 0;
    if (!RBX::StringConverter<G3D::CoordinateFrame>::convertToValue(*reinterpret_cast<const std::string*>(local), *reinterpret_cast<G3D::CoordinateFrame*>(local))) { // 0060a2f0
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        *(int*)self = ((int)&g_00826ea8);
        return self;
    }
    *(int*)self = 0;
    return self;
}

// INFERRED: best-effort draft. Types and the registry layout are guessed from the disassembly. It has not been compiled or diffed.

extern "C" {
int __fastcall fn_00563090(void* mutex, int unusedEdx);
int __fastcall fn_005630e0(void* mutex, int unusedEdx);
int __fastcall fn_004e9070(void* self, int unusedEdx, int a1, int a2);
int __fastcall fn_004d7dc0(void* self, int unusedEdx);
int __fastcall fn_004e5c70(void* self, int unusedEdx, int a1);
int __fastcall fn_004e7450(void* self, int unusedEdx, int a1, int a2);
int __fastcall fn_004e5c10(void* self, int unusedEdx, int a1);
int __fastcall fn_004f4cb0(void* self, int unusedEdx, int a1, int a2);
// 006a0920: ::operator new(size) (6-byte import thunk jmp [IAT]; ??2@YAPAXI@Z)
int fn_004ec220(void);
void fn_004d9750(void);
int __cdecl fn_00515780(int lo, int hi);
void __fastcall fn_00598fa0(void* slot, int unusedEdx, void* p);
void __fastcall fn_0045ad90(void* self, int unusedEdx);
}

struct RegNode {
    unsigned key0;
    unsigned key1;
    char pad[0x10];
    RegNode* next;
};

struct Registry {
    char pad0[8];
    RegNode** buckets;
    unsigned bucketCount;
    char mutex[0x4c];
    int counter;
};

extern long g_registryOnce;
extern Registry* g_registry;

extern "C" void* fn_004edb20(int a0, unsigned key)
{
    Registry* r = g_registry;
    boost::call_once(fn_004d9750, g_registryOnce);
    fn_00563090(r->mutex, 0);

    void* result = 0;
    RegNode* n = r->buckets[key % r->bucketCount];
    while (n) {
        if (n->key0 == key && n->key1 == key)
            break;
        n = n->next;
    }
    if (!n) {
        void* mem = G3D::System::alignedMalloc(0x28, 0x10);
        G3D::System::memset(mem, 0, 0x28);
        fn_004e9070(r, 0, 0, 0);
        fn_004d7dc0(0, 0);
    }

    n = r->buckets[key % r->bucketCount];
    while (n) {
        if (n->key0 == key && n->key1 == key)
            break;
        n = n->next;
    }
    void* sub = (char*)n + 8;
    if (!fn_004e5c70(sub, 0, a0)) {
        fn_004e7450(sub, 0, a0, 0);
    }
    int arr = fn_004e5c10(sub, 0, a0);
    int idx = fn_00515780(0, 3);
    void** slot = (void**)(arr + idx * 4);
    if (!*slot) {
        int mem = (int)::operator new(0x8c); // 006a0920
        int obj = mem ? fn_004f4cb0((void*)mem, 0, a0, key) : 0;
        fn_00598fa0(slot, 0, (void*)obj);
        result = (void*)obj;
        r->counter++;
        if (r->counter % 100 == 0)
            fn_004ec220();
    } else {
        result = *slot;
    }
    fn_005630e0(r->mutex, 0);
    return result;
}

void RBX::ViewNew::ViewRbxGfx::render(G3D::RenderDevice* rd)
{
    // INFERRED: Ogre context passes through the common render-device ABI.
    updateLighting(reinterpret_cast<Ogre::VisualEngine*>(rd));
    renderLibScene->render(rd, dataModel->getWorkspace()->getGCamera());
}
