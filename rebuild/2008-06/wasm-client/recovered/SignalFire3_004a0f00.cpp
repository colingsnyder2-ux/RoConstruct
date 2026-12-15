// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_onrecv
// 2008-06 Client::event_ConnectionFailed support. 004a0f00: the out-of-line arity-3 fire, SignalDescImpl<3, void(std::string, int, std::string)>::fire
// (thiscall, ret 0x40), raised by Client::OnReceive 004a1070 (event_ConnectionFailed 00970bb4). The scratch header
// _scratch_onrecv/reflection/signal.h declares it; LiveASignalFire.cpp only provides an MSVC __fastcall alias.
// Body read from the target: findSignalInstance(source) 0056b620; if found, copy both strings and call the
// boost::signal at +0x10 (004a0c90) with (a, b, c): the same shape as the 0/1/2-argument fire bodies in signal.h.
#include "reflection/signal.h"
#include "Network/Client2008.h"
#include <string>

namespace RBX
{
	namespace Reflection
	{
		template<int ArgCount, typename CallbackSignature>
		void SignalDescImpl<ArgCount, CallbackSignature>::fire(SignalSource* source,
			typename boost::function_traits<CallbackSignature>::arg1_type arg1,
			typename boost::function_traits<CallbackSignature>::arg2_type arg2,
			typename boost::function_traits<CallbackSignature>::arg3_type arg3)
		{
			typename TSignalDesc<CallbackSignature>::TSignalInstance* instance = this->findSig(source);
			if (instance)
				(*instance)(arg1, arg2, arg3);
		}

		// GenericSlotAdapter (RTTI SignalDescImpl<3, void(std::string,int,std::string)>::GenericSlotAdapter, 004a0900) and
		// connectGeneric: the arity-2 shape of SignalDescImplBrowserCompat.cpp with a third boxed argument.
		template<int ArgCount, typename S>
		SignalDescImpl<ArgCount, S>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* wrapper)
			: wrapper(wrapper)
		{
		}

		template<int ArgCount, typename S>
		void SignalDescImpl<ArgCount, S>::GenericSlotAdapter::operator()(typename boost::function_traits<S>::arg1_type a,
			typename boost::function_traits<S>::arg2_type b, typename boost::function_traits<S>::arg3_type c)
		{
			std::vector<boost::any> args(3);
			args[0] = a;
			args[1] = b;
			args[2] = c;
			wrapper->execute(args);
		}

		template<int ArgCount, typename S>
		boost::signals::connection SignalDescImpl<ArgCount, S>::connectGeneric(
			SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
		{
			return static_cast<typename TSignalDesc<S>::TSignalInstance*>(instance)->connect(GenericSlotAdapter(wrapper), pos);
		}

		template class SignalDescImpl<3, void(std::string, int, std::string)>;
	}
}

// 00970bb4: Client::event_ConnectionFailed. INFERRED argument names from the .rdata strings that follow
// "ConnectionRejected"/"peer": "ConnectionFailed", "code", "reason" (peer reused).
RBX::Reflection::SignalDesc<RBX::Network::Client, void(std::string, int, std::string)>
	RBX::Network::Client::event_ConnectionFailed("ConnectionFailed", "peer", "code", "reason");
