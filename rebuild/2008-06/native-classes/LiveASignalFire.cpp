// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/signal-any-direct
// Live-undef providers for signal fires referenced by Replicator::OnReceive 004b.. / Client::OnReceive 004a1070.
//  * SignalDescImpl<2, void(string,bool)>::fire(SignalSource*, string, bool) (Replicator::event_Disconnection raise).
//  * the arity-3 fire 004a0f00 (Client::event_ConnectionFailed: string, int, string). native-headers/reflection/signal.h has no
//    arity-3 SignalDescImpl, so it is a free __fastcall function over TSignalDesc's protected findSig (same signal3 call as
//    004a0c90). INFERRED: shape = findSig(source) then (*instance)(a, b, c), mirroring SignalDescImpl<2>::fire.
#include "reflection/signal.h"
#include "reflection/property.h"
#include "v8tree/Instance.h"
#include <string>

using namespace RBX;
using namespace RBX::Reflection;

template void SignalDescImpl<2, void(std::string, bool)>::fire(SignalSource*, std::string, bool);

namespace
{
	typedef void Sig3(std::string, int, std::string);
	struct Fire3Access : public TSignalDesc<Sig3>
	{
		void fire3(SignalSource* source, std::string a, int b, std::string c) const
		{
			TSignalInstance* instance = findSig(source);
			if (instance)
				(*instance)(a, b, c);
		}
	};
}

// 004a0f00
extern "C" void __fastcall fire3_004a0f00(TSignalDesc<Sig3>* self, int unusedEdx, SignalSource* source, std::string a, int b, std::string c)
{
	static_cast<Fire3Access*>(self)->fire3(source, a, b, c);
}
