// Signal.cpp
// Per-object signal instances, looked up or created by signal descriptor.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/object.h"
#include "G3D/Vector3.h"
#include "reflection/signal.inl"

namespace RBX
{
	namespace Reflection
	{
		SignalDescriptor::SignalDescriptor(ClassDescriptor& classDescriptor, const char* name)
		    : MemberDescriptor(classDescriptor, name, "Signals"),
		      signalCreatedHook(NULL),
		      signature()
		{
			classDescriptor.SignalContainer::declare(this);
		}

		// Returns the source's instance of this signal, or null if none was created.
		SignalInstance* SignalDescriptor::findSignalInstance(const SignalSource* source) const
		{
			if (!source)
				return NULL;
			if (!source->signals)
				return NULL;
			std::map<const SignalDescriptor*, boost::shared_ptr<SignalInstance> >::const_iterator iter =
			    source->signals->find(this);
			if (iter == source->signals->end())
				return NULL;
			return iter->second.get();
		}

		// Returns the source's instance of this signal, creating the map and entry as needed.
		boost::shared_ptr<SignalInstance> SignalDescriptor::getSignalInstance(SignalSource& source) const
		{
			if (!source.signals)
			{
				source.signals.reset(new std::map<const SignalDescriptor*, boost::shared_ptr<SignalInstance> >);
			}
			else
			{
				std::map<const SignalDescriptor*, boost::shared_ptr<SignalInstance> >::iterator iter =
				    source.signals->find(this);
				if (iter != source.signals->end())
					return iter->second;
			}
			boost::shared_ptr<SignalInstance> signalInstance(newSignalInstance(source));
			(*source.signals)[this] = signalInstance;
			if (signalCreatedHook)
				signalCreatedHook(&source);
			return signalInstance;
		}

		boost::shared_ptr<SignalInstance> Signal::getSignalInstance() const
		{
			return descriptor->getSignalInstance(*instance);
		}

		SignalInstance::~SignalInstance() {}

		SignalSource::~SignalSource() {}

		void SignalSource::disconnect_all_slots()
		{
			signals.reset();
		}

		GenericSlotWrapper::~GenericSlotWrapper() {}

		template<class S>
		SignalDescImpl<0, S>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* wrapper) : wrapper(wrapper)
		{
		}

		template<class S>
		void SignalDescImpl<0, S>::GenericSlotAdapter::operator()()
		{
			GenericSlotWrapper* slot = wrapper.get();
			std::vector<boost::any> args;
			slot->execute(args);
		}

		template<class S>
		boost::signals::connection SignalDescImpl<0, S>::connectGeneric(
		    SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
		{
			return static_cast<typename TSignalDesc<S>::TSignalInstance*>(instance)->connect(
			    GenericSlotAdapter(wrapper), pos);
		}

		template class SignalDescImpl<0, void()>;
		template class SignalDescImpl<2, void(std::string, bool)>;
	}
}
