// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// same shape (INFERRED: execute() with an empty vector<any>; no exe address for these instances, no byte proof).
#include "reflection/signal.h"
#include <string>
#include <vector>
#include "reflection/signal.inl"

namespace RBX
{
	namespace Reflection
	{
		template<class S>
		SignalDescImpl<0, S>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* wrapper) : wrapper(wrapper)
		{
		}

		template<class S>
		void SignalDescImpl<0, S>::GenericSlotAdapter::operator()()
		{
			std::vector<boost::any> args(0);
			wrapper->execute(args);
		}

		template<class S>
		boost::signals::connection SignalDescImpl<0, S>::connectGeneric(
		    SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
		{
			return static_cast<typename TSignalDesc<S>::TSignalInstance*>(instance)->connect(
			    GenericSlotAdapter(wrapper), pos);
		}

		template class SignalDescImpl<0, void()>;
		template class SignalDescImpl<1, void(float)>;
		template class SignalDescImpl<2, void(std::string, bool)>;

	}
}
