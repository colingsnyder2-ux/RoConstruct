// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
//    004a0c90). INFERRED: shape = findSig(source) then (*instance)(a, b, c), mirroring SignalDescImpl<2>::fire.
#include "reflection/signal.h"
#include "reflection/property.h"
#include "v8tree/Instance.h"
#include <string>

using namespace RBX;
using namespace RBX::Reflection;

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

extern "C" void __fastcall fire3_004a0f00(TSignalDesc<Sig3>* self, int unusedEdx, SignalSource* source, std::string a, int b, std::string c)
{
	static_cast<Fire3Access*>(self)->fire3(source, a, b, c);
}

template void SignalDescImpl<2, void(std::string, bool)>::fire(SignalSource*, std::string, bool);
