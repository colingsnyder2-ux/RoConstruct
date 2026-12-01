// INFERRED: sub_005be8a0 (placeholder name for 005be8a0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/Name.h"
#include "util/Utilities.h"

namespace RBX {

std::string sub_005be8a0(const short* values)
{
    std::string result = StringConverter<int>::convertToString(static_cast<int>(values[0]));
    result += ", ";
    result += StringConverter<int>::convertToString(static_cast<int>(values[1]));
    return result;
}

}

// 2008-06 native ReflectionTypedProperties2008 (inactive): TypedPropertyDescriptor<T> members for the remaining value
// types (std::string, TextureId, ContentId, double), same shape as SoundTypedProperties.cpp / G3DTypedProperties2008.cpp.
#include "util/TextureId.h"
#include "reflection/type.h"
#include "reflection/property.h"
#include <string>

namespace RBX { namespace Reflection {
template<class T> bool TypedPropertyDescriptor<T>::isWriteOnly() const { return getset->isWriteOnly(); }
template<class T> void TypedPropertyDescriptor<T>::getVariant(const DescribedBase* instance, Value& value) const { value = getset->getValue(instance); }
template<class T> void TypedPropertyDescriptor<T>::setVariant(DescribedBase* instance, const Value& value) const { getset->setValue(instance, value.get<T>()); }
#define INSTANTIATE(T) template bool TypedPropertyDescriptor<T>::isWriteOnly() const; template void TypedPropertyDescriptor<T>::getVariant(const DescribedBase*,Value&) const; template void TypedPropertyDescriptor<T>::setVariant(DescribedBase*,const Value&) const;
INSTANTIATE(std::string)
INSTANTIATE(TextureId)
INSTANTIATE(ContentId)
INSTANTIATE(double)
#undef INSTANTIATE
}}

// 0056e080 ??$static_pointer_cast@VDescribedBase@Reflection@RBX@@VInstance@3@@boost@@YA?AV?$shared_ptr@VDescribedBase@Ref: explicit template instantiation (generic_templates.py, function form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "reflection/Metadata.h"
#include "v8tree/Instance.h"
#include "util/Object.h"

template boost::shared_ptr<RBX::Reflection::DescribedBase> boost::static_pointer_cast<RBX::Reflection::DescribedBase,RBX::Instance>(boost::shared_ptr<RBX::Instance> const &);

// 2008-06 native TypedPropertyDescriptor<T> explicit specializations (readValue / writeValue / getStringValue /
// setStringValue) for bool, int, float, std::string, Vector2int16, Vector3 and SoundId (inactive). Names from the
// identity registry; bodies byte-proved by the named lane (native_placeholder_llm.py --named).
#include "v8xml/XmlElement.h"
#include "util/Sound.h"

// 0056e6e0
namespace RBX {
namespace Reflection {

template<>
void TypedPropertyDescriptor<bool>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
    if (!element->isXsiNil())
    {
        bool value;
        if (element->getValue(value))
            getset->setValue(instance, value);
    }
}

}
}

// 0056e310
namespace RBX {
namespace Reflection {

template<>
std::string TypedPropertyDescriptor<G3D::Vector3>::getStringValue(const DescribedBase* instance) const
{
    return StringConverter<G3D::Vector3>::convertToString(getValue(instance));
}

} // namespace Reflection
} // namespace RBX

// 005b8150
namespace RBX {
namespace Reflection {

template<>
void TypedPropertyDescriptor<RBX::Soundscape::SoundId>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
    if (!element->isXsiNil())
    {
        RBX::Soundscape::SoundId value;
        if (element->getValue(value))
        {
            RBX::Soundscape::SoundId copy(value);
            setValue(instance, copy);
        }
    }
}

}
}

// 0056e1c0
namespace RBX {
namespace Reflection {

template<>
bool TypedPropertyDescriptor<float>::setStringValue(DescribedBase* instance, const std::string& text) const
{
    float value;
    if (StringConverter<float>::convertToValue(text, value))
    {
        getset->setValue(instance, value);
        return true;
    }
    return false;
}

}
}

// 0056e550
namespace RBX {
namespace Reflection {

bool TypedPropertyDescriptor<G3D::Vector2int16>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	G3D::Vector2int16 value(0, 0);
	if (StringConverter<G3D::Vector2int16>::convertToValue(text, value))
	{
		getset->setValue(instance, value);
		return true;
	}
	return false;
}

}
}

// 0056e3a0
namespace RBX {
namespace Reflection {

template<>
void TypedPropertyDescriptor<G3D::Vector2int16>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		const XmlElement* xElement = element->findFirstChildByTag(tag_X);
		const XmlElement* yElement = element->findFirstChildByTag(tag_Y);
		int x;
		int y;
		xElement->getValue(x);
		yElement->getValue(y);
		setValue(instance, G3D::Vector2int16((G3D::int16)x, (G3D::int16)y));
	}
}

}
}

// 0056e0c0
namespace RBX {
namespace Reflection {

template<>
std::string TypedPropertyDescriptor<std::string>::getStringValue(const DescribedBase* object) const
{
	return getValue(object);
}

}
}

// 0056e430
namespace RBX {
namespace Reflection {

template<>
void TypedPropertyDescriptor<G3D::Vector2int16>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	XmlElement* x = element->addChild(tag_X);
	XmlElement* y = element->addChild(tag_Y);
	G3D::Vector2int16 value = getValue(instance);
	x->setValue((int)value.x);
	y->setValue((int)value.y);
}

}
}

// 0056e7e0
namespace RBX {
namespace Reflection {

template<>
void TypedPropertyDescriptor<int>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
    if (!element->isXsiNil())
    {
        int value;
        if (element->getValue(value))
            getset->setValue(instance, value);
    }
}

}
}

// 0056e900
namespace RBX {
namespace Reflection {

template<>
void TypedPropertyDescriptor<G3D::Vector3>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	XmlElement* x = element->addChild(tag_X);
	XmlElement* y = element->addChild(tag_Y);
	XmlElement* z = element->addChild(tag_Z);
	G3D::Vector3 value = getValue(instance);
	x->setValue(value.x);
	y->setValue(value.y);
	z->setValue(value.z);
}

}
}

// 2008-06 BoundFuncDesc<RBX::Instance,boost::shared_ptr<RBX::Instance>(std::string,bool),2> ctor at 00559cb0 and
// BoundFuncDesc<RBX::DataModel,std::string(std::string,bool),2> ctor at 00579360 (both 177 bytes, ret 0x1c).
// Owner class + declarations recovered from the binary (vftable slots, RTTI, link order); ctor bodies are the
// // INFERRED: out-of-line definitions declared in reflection/reflection.h (never defined here).
// Explicit class instantiation emits the constructor; no hand-written bodies here.
#include "Network/Peer2008.h"
#include "reflection/reflection.h"
#include "v8datamodel/DataModel.h"
#include "v8tree/Service.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Selection.h"
#include "util/ContentProvider.h"

namespace RBX
{
	namespace Reflection
	{
		template class BoundFuncDesc<RBX::Instance, boost::shared_ptr<RBX::Instance>(std::string, bool), 2>;
		template class BoundFuncDesc<RBX::DataModel, std::string(std::string, bool), 2>;

		// 00572fa0 call<shared_ptr<Instance> > (177 B, ret 0xc) and 00573060 execute: the descriptor type of the donor
		// v8tree/Service.cpp statics ServiceProvider::func_service ("service") and func_GetService ("GetService"),
		// both bound to ServiceProvider::findServiceByClassNameString(std::string). Identity: registry decorated names
		// ??$call@...$?$BoundFuncDesc@VServiceProvider@RBX@@...$00@...ABEXPAVServiceProvider@2@AAVValue@12@1@Z and
		// ?execute@?$BoundFuncDesc@VServiceProvider@RBX@@...; both sit at the end of the Service.cpp object
		// (005726a0..00573130). 00572fa0 calls Value::convert<std::string> 0056f0b0, the member pointer at +0x38/+0x3c,
		// then Value::set<shared_ptr<Instance> > (Type::singleton 0056cae0, any assign 0048dd00).
		template class BoundFuncDesc<RBX::ServiceProvider, boost::shared_ptr<RBX::Instance>(std::string), 1>;

		// N=0 Instance descriptors: RTTI 00943fc0 BoundFuncDesc<Instance, shared_ptr<Instance>(), 0> and 00944030
		// BoundFuncDesc<Instance, void(), 0> (vtables 0082d7d0 / 0082d7dc). 0055a130 execute (84 B, beside 00559cb0 in
		// the Instance object) is the void() one. The shared_ptr<Instance>() execute/call bodies are byte-identical to
		// several registry candidates (0055a060 / 0055a200 and call 004b3fa0 / 00559fc0 / 005d6750): COMDAT-twin
		// identity, registry proposal only.
		template class BoundFuncDesc<RBX::Instance, boost::shared_ptr<RBX::Instance>(), 0>;
		template class BoundFuncDesc<RBX::Instance, void(), 0>;

		// N=1 descriptors whose 159-byte constructors the registry misnames as BoundFuncDesc<Lighting, void(double), 1>
		// (18 addresses share that one decorated name). Each constructor's vtable store names the real class through
		// its RTTI complete-object locator (vtable-4 -> type descriptor):
		//   004b4240 vtable 00824ccc .?AV?$BoundFuncDesc@VPeer@Network@RBX@@$$A6AX_N@Z$00@...
		//   0055a260 vtable 0082d7f4 BoundFuncDesc<Instance, bool(shared_ptr<Instance>), 1> (instantiated in
		//            BoundFuncDescCallTemplates2008.cpp / BoundFuncDescTemplates2008.cpp, not repeated here)
		//   00567fe0 vtable 0082eed4 BoundFuncDesc<Selection, void(shared_ptr<const Instances>), 1>
		//   00572f00 vtable 0082f810 BoundFuncDesc<ServiceProvider, shared_ptr<Instance>(std::string), 1> (above)
		//   00578fa0 vtable 0083005c BoundFuncDesc<DataModel, shared_ptr<const Instances>(ContentId), 1>
		//   005791d0 vtable 00830068 BoundFuncDesc<DataModel, void(ContentId), 1>
		//   005799f0 vtable 00830098 BoundFuncDesc<DataModel, void(std::string), 1>
		//   0058ad20 vtable 0083190c BoundFuncDesc<ChangeHistoryService, void(bool), 1>
		//   0058aea0 vtable 00831918 BoundFuncDesc<ChangeHistoryService, void(std::string), 1>
		// Each constructor calls its class's classDescriptor (Peer 0049ea10, Selection 005671a0, DataModel 005788c0,
		// ChangeHistoryService 0058a2a0) before FunctionDescriptor's constructor 00595790.
		template class BoundFuncDesc<RBX::Network::Peer, void(bool), 1>;
		template class BoundFuncDesc<RBX::Selection, void(boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > >), 1>;
		template class BoundFuncDesc<RBX::DataModel, boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > >(RBX::ContentId), 1>;
		template class BoundFuncDesc<RBX::DataModel, void(RBX::ContentId), 1>;
		template class BoundFuncDesc<RBX::DataModel, void(std::string), 1>;
		template class BoundFuncDesc<RBX::ChangeHistoryService, void(bool), 1>;
		template class BoundFuncDesc<RBX::ChangeHistoryService, void(std::string), 1>;
	}
}

// 2008-06 native RBX::Network::Client::connect 004a0a70 (inactive). The Client unit is NetworkClientServer2008Client.cpp;
// this body is kept in its own unit. Declaration in native-headers/Network/Client2008.h. Shape after the donor
// tools/rbxgs Client/Network/Client.cpp Client::connect and the server-verified mined analog src/2008-06/004a0a70.cpp;
// callees read from the target: operator!=(string, const char*) "localhost" 0082316c, find_first_of("192.168", 0, 7)
// 00823164, Security::Context::current 00493760 / requirePermission 00489810 (" connect to an extranet game" 00823144),
// SocketDescriptor(unsigned short, const char*) 004a97e0, rakPeer slot 1 Startup / slot 9 Connect with API::version
// 00970b8c, runtime_error 00409d50, StandardOut::print "Connecting to %s:%d" 008230f4, updateNetworkSimulator 004ae950.
#include "Network/Client2008.h"
#include "Network/API.h"
#include "security/SecurityContext.h"
#include "util/standardout.h"
#include <stdexcept>

namespace RBX
{
	namespace Network
	{
		// 004a0a70
		void Client::connect(std::string server, int serverPort, int clientPort, int threadSleepTime)
		{
			if (server != "localhost" && server.find_first_of("192.168", 0, 7) != 0)
			{
				// INFERRED: the 2008 Security::Permissions value 4 (pushed as the permission argument of
				// requirePermission 00489810); the available SecurityContext.h only names None and Administrator.
				Security::Context::current().requirePermission((Security::Permissions)4, " connect to an extranet game");
			}

			SocketDescriptor socketDescriptor(clientPort, "");
			if (!rakPeer->Startup(1, threadSleepTime, &socketDescriptor, 1))
				throw std::runtime_error("Failed to start network client");

			if (!rakPeer->Connect(server.c_str(), serverPort, API::version.c_str(), (int)API::version.size(), 0))
				throw std::runtime_error("Failed to connect to server");

			StandardOut::singleton()->print(MESSAGE_INFO, "Connecting to %s:%d", server.c_str(), serverPort);

			updateNetworkSimulator();
		}
	}
}
