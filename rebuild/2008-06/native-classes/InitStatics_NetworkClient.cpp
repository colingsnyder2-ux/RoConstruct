// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 Network/Client.cpp reflection static: dynamic initializer 007f1ba0 ("Disconnect", "blockDuration", default 3000,
// security 1; constructor by RTTI BoundFuncDesc<Network::Client, void(int), 1>).  Object name from the 2007 donor
// Network/Client.cpp (f_disconnect); the default argument and the security value are the 2008 initializer's.
#include "Network/Client2008.h"
#include "reflection/reflection.h"
namespace RBX {
	namespace Reflection {
		// BoundFuncDesc<C, F, 1> constructor with a default: reflection/reflection.h declares it without a body (same
		// definition as native-classes/AppUnit4A0ClientDescriptors.cpp and AppLeaves2008DHTMLWindow.cpp).
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 1>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 1>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			typename BoundFuncDesc<Class, Function, 1>::Arg1 default1,
			Security security)
			: FuncDesc<Class>(name, security),
			  function(function),
			  default1(default1)
		{
			declareSignature(arg1Name);
		}
	}
}
static RBX::Reflection::BoundFuncDesc<RBX::Network::Client, void(int), 1> f_disconnect(&RBX::Network::Client::disconnect, "Disconnect", "blockDuration", 3000, RBX::Reflection::FunctionDescriptor::AnyCaller);   // 00970cb0

// 00970c48 Client::event_ConnectionAccepted (dynamic initializer 007f1bd0: "ConnectionAccepted" 00823244,
// "peer" 00823258, "replicator" 00823260; SignalDesc ctor 004a0020; atexit 007fbb70).
RBX::Reflection::SignalDesc<RBX::Network::Client, void(std::string, boost::shared_ptr<RBX::Instance>)> RBX::Network::Client::event_ConnectionAccepted("ConnectionAccepted", "peer", "replicator");

// 00970c7c Client::event_ConnectionRejected (dynamic initializer 007f1c00: "ConnectionRejected" 0082326c, "peer" 00823258;
// SignalDesc ctor 004a02e0; atexit 007fbae0).
RBX::Reflection::SignalDesc<RBX::Network::Client, void(std::string)> RBX::Network::Client::event_ConnectionRejected("ConnectionRejected", "peer");
