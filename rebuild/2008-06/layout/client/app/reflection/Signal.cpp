// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/object.h"
#include "reflection/signal.h"
#include "G3D/Vector3.h"
#include <intrin.h>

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
	}
}

typedef RBX::Reflection::SignalDescImpl<1, void(G3D::Vector3)>::GenericSlotAdapter F;

// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF)
void c2770_FunctorInst_00638e60_1(F g)
{
	boost::function1<void, G3D::Vector3, std::allocator<void> > f(g);
}

// Reconstruction of boost::signal1<void, shared_ptr<Instance>, ...>::connect(const slot_type&, connect_position).
// No native headers were available to include, so this file uses file-local layout structs.
// The stack layout could not be fully resolved from the disassembly, so several parts are guesses (marked INFERRED).

// boost::any::any(const boost::function<void(float,float)>&) in the symbol; used here for the slot function
// slot_base::get_data() const -> shared_ptr<data_t>
// signal_base_impl::connect_slot(...)

// INFERRED: this looks like a boost::function functor manager for an 8-byte,
// trivially copyable functor stored in the function buffer.
// op 0 = clone, 1 = destroy (no-op), 2 = check type, 3 = get type.

// INFERRED: the type_info object at 0x00940b90 is referenced as an external symbol.
extern "C" const std::type_info ti_00940b90;

struct fn_buf_004d77b0
{
	union {
		struct
		{
			unsigned int a;
			unsigned int b;
		} data;

		const std::type_info* type;
		const void* obj_ptr;
	};
};

extern "C" void fn_004d77b0(const fn_buf_004d77b0* in, fn_buf_004d77b0* out, int op)
{
	if (op == 3)
	{
		out->type = &ti_00940b90;
		return;
	}
	if (op == 0)
	{
		if (out)
		{
			out->data.a = in->data.a;
			out->data.b = in->data.b;
		}
		return;
	}
	if (op == 1)
		return;
	// check type
	bool same = (*out->type == ti_00940b90);
	out->obj_ptr = same ? (const void*)in : (const void*)0;
}

// INFERRED: fn_006a0920 is an allocator (operator new style); only the size is pushed.

namespace RBX
{
	namespace Reflection
	{
		GenericSlotWrapper::~GenericSlotWrapper() {}
	}
}

#pragma float_control(precise, on, push)
#define Connection Connection_00595370
#define SharedCount SharedCount_00595370
#define CountBase CountBase_00595370

struct CountBase
{
	virtual void unused();
	virtual void dispose();
	virtual void destroy();
	long use_count;
	long weak_count;
};

struct SharedCount
{
	CountBase* pi;

	~SharedCount()
	{
		CountBase* p = pi;
		if (p)
		{
			if (_InterlockedDecrement(&p->use_count) == 0)
			{
				p->dispose();
				if (_InterlockedDecrement(&p->weak_count) == 0)
					p->destroy();
			}
		}
	}
};

struct Connection
{
	int reserved[2]; // INFERRED: 8 bytes before the count (offset of count is 8 in the exe)
	SharedCount count;
	bool controlling;
	void disconnect();
	~Connection();
};

Connection::~Connection()
{
	if (controlling)
		disconnect();
}
#pragma float_control(pop)

// same shape (INFERRED: execute() with an empty vector<any>; no exe address for these instances, no byte proof).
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
