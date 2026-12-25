// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/ICameraOwner.h"
#include "v8datamodel/PartInstance.h"
#include "util/TextureId.h"
#include "CRenderSettings.h"
#include "v8datamodel/GlobalSettings.inl"
#include "v8datamodel/Selection.h"
#include "AuthoringSettings.h"
#include "Network/Client2008.h"
#include "Network/Server2008.h"
#include "v8datamodel/Message.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/Value.h"
#include "Network/Player.h"

namespace RBX
{
	void ICameraOwner::getCameraIgnorePrimitives(std::vector<const Primitive*>& primitives)
	{
		for (size_t i = 0; i < cameraIgnoreParts.size(); i++)
		{
			if (!cameraIgnoreParts[i].expired())
			{
				PartInstance* part = cameraIgnoreParts[i].lock().get();
				Primitive* prim = part->getPrimitive();

				primitives.push_back(prim);
			}
		}
	}

	void ICameraOwner::setCameraIgnoreParts(PartInstance* _set)
	{
		std::vector<PartInstance*> temp;
		temp.push_back(_set);

		setCameraIgnoreParts(temp);
	}

	void ICameraOwner::setCameraIgnoreParts(const std::vector<PartInstance*>& _set)
	{
		cameraIgnoreParts.clear();

		for (size_t i = 0; i < _set.size(); i++)
		{
			PartInstance* part = _set[i];
			boost::weak_ptr<PartInstance> ptr = shared_from(part);

			cameraIgnoreParts.push_back(ptr);
		}
	}
}

// ---- merged from TextureIdValueConvert.cpp ----
namespace RBX
{
	namespace Reflection
	{
		template<>
		TextureId& Value::convert<TextureId>()
		{
			if (isType<std::string>())
			{
				value = TextureId(boost::any_cast<std::string>(value));
				_type = &Type::singleton<ContentId>();
			}
			return genericConvert<TextureId>();
		}
	}
}

// ---- merged from CRenderSettingsDescribed.cpp ----
namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	DescribedCreatable<Class, DerivedClass, ClassName>::DescribedCreatable()
	{
	}

	template DescribedCreatable<CRenderSettings, GlobalSettings::Item, sRenderSettings>::DescribedCreatable();
}

template CRenderSettings& RBX::GlobalSettingsItem<CRenderSettings, sRenderSettings>::singleton();

// ---- merged from FactoryProductCreatorsNames.cpp ----
namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	const Name& FactoryProduct<Class, DerivedClass, ClassName>::className()
	{
		return Name::declare<ClassName>();
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::Creator::Creator()
	{
		getCreators()[&className()] = this;
		isConstructed = 666;
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::Creator::~Creator()
	{
		getCreators().erase(&className());
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	const typename FactoryProduct<Class, DerivedClass, ClassName>::Creator
	    FactoryProduct<Class, DerivedClass, ClassName>::creator;
}

#define CREATOR(C, D, N) template const RBX::ICreator& RBX::FactoryProduct<C, D, N>::getCreator();
CREATOR(RBX::RunService, RBX::Instance, RBX::sRunService)
CREATOR(RBX::Selection, RBX::Instance, RBX::sSelection)
CREATOR(AuthoringSettings, RBX::GlobalSettings::Item, sAuthoringSettings)
CREATOR(RBX::Network::Client, RBX::Network::Peer, RBX::Network::sClient)
CREATOR(RBX::Network::Server, RBX::Network::Peer, RBX::Network::sServer)
CREATOR(RBX::Hint, RBX::Message, RBX::sHint)
CREATOR(RBX::Snap, RBX::JointInstance, RBX::sSnap)
CREATOR(RBX::Weld, RBX::JointInstance, RBX::sWeld)
CREATOR(RBX::Glue, RBX::JointInstance, RBX::sGlue)
CREATOR(RBX::Rotate, RBX::JointInstance, RBX::sRotate)
CREATOR(RBX::RotateP, RBX::JointInstance, RBX::sRotateP)
CREATOR(RBX::RotateV, RBX::JointInstance, RBX::sRotateV)
CREATOR(RBX::Sparkles, RBX::Instance, RBX::sSparkles)
CREATOR(RBX::Vector3Value, RBX::Instance, RBX::sVector3Value)
CREATOR(RBX::Color3Value, RBX::Instance, RBX::sColor3Value)
template const RBX::Name& RBX::Name::declare<RBX::sHint>(); // callDoDeclare<sHint> 004a1b60 (jmp doDeclare 004a16f0)

namespace RBX
{
	template const ICreator& FactoryProduct<Network::Player, Instance, Network::sPlayer>::getCreator();
}
