// 2008-06 BoundFuncDesc<RBX::Instance,boost::shared_ptr<RBX::Instance>(std::string,bool),2> ctor at 00559cb0 and
// BoundFuncDesc<RBX::DataModel,std::string(std::string,bool),2> ctor at 00579360 (both 177 bytes, ret 0x1c).
// Owner class + declarations recovered from the binary (vftable slots, RTTI, link order); ctor bodies are the
// // INFERRED: out-of-line definitions declared in reflection/reflection.h (never defined here).
// Explicit class instantiation emits the constructor; no hand-written bodies here.
#include "Network/Peer2008.h"
#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "v8datamodel/DataModel.h"
#include "v8tree/Service.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Selection.h"
#include "util/ContentProvider.h"
#include <boost/shared_ptr.hpp>
#include <string>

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

// 004ca450: real name from the identity registry; body byte-proved against the native headers (named lane)

namespace boost {
namespace _bi {

template boost::shared_ptr<const RBX::Instance>
list1<boost::arg<1> >::operator()<
	boost::shared_ptr<const RBX::Instance>,
	boost::shared_ptr<RBX::Instance> (__cdecl*)(RBX::Instance*),
	list1<RBX::Instance*&> >(
		type<boost::shared_ptr<const RBX::Instance> >,
		boost::shared_ptr<RBX::Instance> (__cdecl*&)(RBX::Instance*),
		list1<RBX::Instance*&>&,
		long);

}
}

// INFERRED: sub_00491ea0 (placeholder name for 00491ea0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/Name.h"

namespace RBX {
Instance* sub_00491ea0(Instance* p) {
    while (p) {
        if (ServiceProvider* q = dynamic_cast<ServiceProvider*>(p)) return q->find<Instance>();
        p = p->getParent();
    }
    return 0;
}
}

// INFERRED: sub_00491ef0 (placeholder name for 00491ef0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)

namespace RBX {

class ControllerService;

ControllerService* sub_00491ef0(Instance* p)
{
    while (p) {
        if (ServiceProvider* q = dynamic_cast<ServiceProvider*>(p))
            return q->find<ControllerService>();
        p = p->getParent();
    }
    return 0;
}

}

// 00559f50: explicit instantiation of the class the body at 00559f50 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Instance,class boost::shared_ptr<class RBX::Instance> __cdecl(void),0>;

// 0055a0c0: explicit instantiation of the class the body at 0055a0c0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::BoundFuncDesc<class RBX::Instance,void __cdecl(void),0>;

namespace RBX
{
	boost::shared_ptr<Instance> ServiceProvider::findServiceByClassName(const Name& className) const
	{
		std::map<const Name*, boost::shared_ptr<Instance> >::const_iterator it = serviceMap.find(&className);
		if (it != serviceMap.end())
			return it->second;

		return boost::shared_ptr<Instance>();
	}
}
