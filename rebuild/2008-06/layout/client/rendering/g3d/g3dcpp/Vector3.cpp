// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/signals/connection.hpp>
#include "util/GuidRegistry.h"
#include <boost/thread/once.hpp> // 00557330 boost::call_once (Boostonce.cpp exact)
#include "AppUnit49C_2008/Streaming2008.h"
#include <BitStream.h>
#include <G3D/CoordinateFrame.h>
#include <G3D/Color3.h>
#include "reflection/property.h"
#include <typeinfo>
#include <G3D/Vector3.h>
#include "ViewNew/SphereMesh.h"
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/HeadMesh.h"
#include "ViewNew/WedgeMesh.h"
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNewPartMesh2008/MeshFactoryCache2008.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ShootTools.h"
#include "util/Units.h"
#include "v8kernel/Constants.h"
#include <math.h>
#include "axis-vector-negation/G3D/Vector3.h"
#include "G3D/g3dmath.h"
#include "G3D/stringutils.h"
#include "G3D/TextInput.h"
#include "G3D/TextOutput.h"
#include "G3D/Vector3int16.h"
#include "G3D/Matrix3.h"
#include "G3D/Vector2.h"
#include "ActiveDocView.h"
#include "CRobloxDoc.h"
#include "RenderLib/ViewNew2008.h"
#include "RenderLib/RenderSceneNew2008.h"
#include "v8datamodel/Lighting2008.h"
#include "v8tree/Service.h"
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "ViewNew/PartChunk.h"
#include "v8tree/Instance.h"
#include <new>
#include <intrin.h>
#include <boost/any.hpp>
#include <G3D/System.h>

struct CSHA1
{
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

// INFERRED: two bool globals set from one argument; addresses fixed by link layout
extern "C" bool g_flag_0094065c;

namespace RBX
{
	namespace ViewNew
	{
		extern bool useBevels;
	}
}

extern "C" void fn_004d71a0(bool value)
{
	g_flag_0094065c = value;
	RBX::ViewNew::useBevels = value;
}

// 004e9e80: boost machinery instantiated for the functor whose typeid the binary names here

typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::ViewNew::PartChunk, boost::shared_ptr<RBX::Instance> >,
    boost::_bi::list2<boost::_bi::value<RBX::ViewNew::PartChunk*>, boost::arg<1> > >
    F;

template class std::_Tree<
    std::_Tset_traits<ActiveDocView*, std::less<ActiveDocView*>, std::allocator<ActiveDocView*>, 0> >;
template class std::auto_ptr<RBX::RenderBase::RenderSceneBase>;
template class std::deque<G3D::Token, std::allocator<G3D::Token> >;
template boost::slot<boost::function<void(boost::shared_ptr<RBX::Instance>), std::allocator<void> > >::slot(const F&);
typedef G3D::Vector3 (G3D::Vector3::*VectorSubtract)(const G3D::Vector3&) const;
VectorSubtract keepVectorSubtract = &G3D::Vector3::operator-;

namespace G3D
{
	typedef Vector3 (Vector3::*VectorSubtract)(const Vector3&) const;
	VectorSubtract keepVectorSubtract = &Vector3::operator-;
}
