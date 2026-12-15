// Recovered 2008 SignalDescImpl connect forwarding for currently referenced arities.
#include "reflection/signal.h"

namespace RBX
{
	namespace Reflection
	{
		template<typename S>
		SignalDescImpl<0, S>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* wrapper)
			: wrapper(wrapper)
		{
		}

		template<typename S>
		void SignalDescImpl<0, S>::GenericSlotAdapter::operator()()
		{
			std::vector<boost::any> args;
			wrapper->execute(args);
		}

		template<typename S>
		SignalDescImpl<1, S>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* wrapper)
			: wrapper(wrapper)
		{
		}

		template<typename S>
		boost::signals::connection SignalDescImpl<0, S>::connectGeneric(
			SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
		{
			return static_cast<typename TSignalDesc<S>::TSignalInstance*>(instance)->connect(GenericSlotAdapter(wrapper), pos);
		}

		template<typename S>
		boost::signals::connection SignalDescImpl<1, S>::connectGeneric(
			SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
		{
			return static_cast<typename TSignalDesc<S>::TSignalInstance*>(instance)->connect(GenericSlotAdapter(wrapper), pos);
		}

		// Arity 2: same definitions as native-classes/AppUnit480_2008PlayerTemplates.cpp (00494860 family).
		template<typename S>
		SignalDescImpl<2, S>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* wrapper)
			: wrapper(wrapper)
		{
		}

		template<typename S>
		void SignalDescImpl<2, S>::GenericSlotAdapter::operator()(
			typename boost::function_traits<S>::arg1_type a, typename boost::function_traits<S>::arg2_type b)
		{
			std::vector<boost::any> args(2);
			args[0] = a;
			args[1] = b;
			wrapper->execute(args);
		}

		template<typename S>
		boost::signals::connection SignalDescImpl<2, S>::connectGeneric(
			SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
		{
			return static_cast<typename TSignalDesc<S>::TSignalInstance*>(instance)->connect(GenericSlotAdapter(wrapper), pos);
		}

		template boost::signals::connection SignalDescImpl<2, void(std::string, bool)>::connectGeneric(
			SignalInstance*, GenericSlotWrapper*, boost::signals::connect_position) const;

		template boost::signals::connection SignalDescImpl<0, void()>::connectGeneric(
			SignalInstance*, GenericSlotWrapper*, boost::signals::connect_position) const;
		template boost::signals::connection SignalDescImpl<1, void(float)>::connectGeneric(
			SignalInstance*, GenericSlotWrapper*, boost::signals::connect_position) const;
		template SignalDescImpl<0, void()>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper*);
		template void SignalDescImpl<0, void()>::GenericSlotAdapter::operator()();
		template SignalDescImpl<1, void(float)>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper*);
		template void SignalDescImpl<1, void(float)>::GenericSlotAdapter::operator()(float);
	}
}
