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

template class std::_Tree<std::_Tmap_traits<const RBX::Reflection::SignalDescriptor*,
    boost::shared_ptr<RBX::Reflection::SignalInstance>, std::less<const RBX::Reflection::SignalDescriptor*>,
    std::allocator<std::pair<const RBX::Reflection::SignalDescriptor* const,
        boost::shared_ptr<RBX::Reflection::SignalInstance> > >,
    false> >;

typedef RBX::Reflection::SignalDescImpl<1, void(G3D::Vector3)>::GenericSlotAdapter F;

// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF)
void c2770_FunctorInst_00638e60_1(F g)
{
	boost::function1<void, G3D::Vector3, std::allocator<void> > f(g);
}

// INFERRED: layout from disassembly; vector of dwords at +0x10/+0x14, iteration-state pointer at +0x1c
struct IterState
{
	unsigned index;
	unsigned count;
	void* saved;
};

struct Obj40a530
{
	char pad0[0x10];
	int* begin;
	int* end;
	char pad18[4];
	IterState* iter;
};

extern "C" char g_0080ba94[];
extern "C" char g_0080baa4[];
extern "C" char g_0080bab4[];
extern "C" char g_0080bac4[];
extern "C" char g_0080bad4[];
extern "C" char g_0080bae4[];
extern "C" char g_0080baf4[];
extern "C" char g_0080bafc[];
extern "C" char g_0080bb04[];
extern "C" char g_0080bb14[];

// INFERRED: object with vtable-like pointer slots at 0x00,0x10,0x14,0x20,0x24,0x44,0x64,0x84,0xa4,0xc4;
// file-local layout, matches the server-verified analog.
struct Local_0040a6c0
{
	char pad0[0x10];
	void* p10;
	void* p14;
	char pad18[0x8];
	void* p20;
	void* p24;
	char pad28[0x1c];
	void* p44;
	char pad48[0x1c];
	void* p64;
	char pad68[0x1c];
	void* p84;
	char pad88[0x1c];
	void* pa4;
	char pada8[0x1c];
	void* pc4;
};

// INFERRED: original is __thiscall (ecx = this) but the target ends in a plain jmp with no stack args;
// __fastcall self-in-ecx is the cdecl-compatible form the checker requires.
extern "C" int g_0096c39c;

// Reconstruction of boost::signal1<void, shared_ptr<Instance>, ...>::connect(const slot_type&, connect_position).
// No native headers were available to include, so this file uses file-local layout structs.
// The stack layout could not be fully resolved from the disassembly, so several parts are guesses (marked INFERRED).

// INFERRED: layout of the slot's shared data block (data_t); +0x1c -> object with a flag at +8.
struct SlotActiveInfo
{
	int pad0;
	int pad1;
	int connectedFlag; // +8
};

struct SlotData
{
	char pad[0x1c];
	SlotActiveInfo* active; // +0x1c
};

// INFERRED: slot = slot_base (shared_ptr<data_t>) followed by the boost::function at +8
struct SlotType
{
	SlotData* data;  // +0
	void* dataCount; // +4
	int function;    // +8: boost::function<void(shared_ptr<Instance>)>
};

// INFERRED: result connection written at +4/+8/+0xc of the first stack argument
struct ConnectionRet
{
	int pad;
	void* px;
	void* pn;
	bool controlling;
};
// INFERRED: signal object whose first member is the impl pointer
struct SignalImpl;

struct SignalType
{
	SignalImpl* impl;
};

struct SharedPtrPair
{
	void* px;
	void* pn;
};

struct AnyHolder
{ // boost::any
	void* content;
};

struct StoredGroup
{ // INFERRED: 3 dwords zeroed (group_key: enum + optional<int>)
	int a;
	int b;
	int c;
};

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
