// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"
#include "v8datamodel/DataModel.h"
#include "script/ScriptContext.h"
#include "v8datamodel/Stats.h"
#include "v8datamodel/Selection.h"
// INFERRED: boost::signals::detail::signal_base_impl::empty() (named_slot_map at this+8):
// true when no slot is still connected. The iterator is a checked-iterator
// wrapper (0x1c bytes), laid out from the disassembly.
#include "CRenderSettings.h"
#include <new>
#include <string>
#include <stdlib.h>
#include "CRobloxView.h"
#include "v8datamodel/Clothing.h"
#include "util/Object.h"
#include "util/Object.inl"
#include "v8datamodel/Value.h"
#include "reflection/Metadata.h"
#include <vector>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "v8tree/Instance.h"
#include "v8datamodel/ModelInstance.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"
#include "G3D/CoordinateFrame.h"

struct SlotConnection
{
	char pad[8];
	int connected;
};

struct SlotNode
{
	char pad[0xc];
	SlotConnection* con;
};

struct NamedSlotMapIterator
{
	void* container; // +0x00
	void* node;      // +0x04
	void* pad[2];
	void* slotsCont; // +0x10
	void* slotsNode; // +0x14
	void* pad2[2];
};

extern "C" NamedSlotMapIterator* __fastcall fn_00571380(void* map, int unusedEdx, NamedSlotMapIterator* out);
extern "C" NamedSlotMapIterator* __fastcall fn_005713b0(void* map, int unusedEdx, NamedSlotMapIterator* out);
extern "C" void __fastcall fn_0040aaa0(NamedSlotMapIterator* it, int unusedEdx);

extern "C" bool __fastcall fn_0056ab90(char* self, int unusedEdx)
{
	void* map = self + 8;
	NamedSlotMapIterator it;
	NamedSlotMapIterator endIt;
	fn_00571380(map, 0, &it);
	for (;;)
	{
		NamedSlotMapIterator* e = fn_005713b0(map, 0, &endIt);
		if (it.node == e->node)
			return true;
		SlotNode* n = (SlotNode*)it.slotsNode;
		if (n->con && n->con->connected != 0)
			return false;
		fn_0040aaa0(&it, 0);
	}
}

struct
    SlotList; // INFERRED: boost::signals connection_slot_pair std::list, sentinel head at +0, extra node pointer at +0x14

extern "C" void __fastcall fn_0056a870(SlotList* self, int unusedEdx); // list::clear

struct SlotList
{
	void* head; // +0x00 sentinel node
	int pad[4];
	void* extra; // +0x14
	~SlotList();
};

// INFERRED: std::list destructor; the SEH frame (state 0) in the original is not reproduced here
SlotList::~SlotList()
{
	fn_0056a870(this, 0);
	::operator delete(extra);
	extra = 0;
	::operator delete(head);
}

extern "C" void __fastcall fn_0056ac60(SlotList* self, int unusedEdx)
{
	self->~SlotList();
}

// INFERRED: layout from the disassembly. Offset 0 holds a pointer to a 4-byte
// heap cell that stores the owner's `this`. A std::list-like container sits at
// +0x10 (empty allocator slot, then head at +0x14, size at +0x18). The bytes in
// +4..+0x10 are not touched by this function.
struct Fn571540Obj
{
	void** owner_cell;  // +0x00
	int unused[3];      // +0x04..+0x0F
	int list_alloc;     // +0x10 (empty allocator slot)
	void* list_head;    // +0x14
	unsigned list_size; // +0x18
};

// INFERRED: operator new-like allocator; the disassembly pushes one argument (4)
// and pops 4 bytes, so it is declared with one parameter here.

extern "C" void* __fastcall fn_00570d40(void* self, int unusedEdx);

extern "C" Fn571540Obj* __fastcall fn_00571540(Fn571540Obj* self, int unusedEdx)
{
	void** cell = (void**)::operator new(4);
	if (cell)
		*cell = self;
	self->owner_cell = cell;

	self->list_head = fn_00570d40(self, 0);
	self->list_size = 0;
	return self;
}

// INFERRED: the disassembly pushes four stack args and the caller cleans up
// (add esp,0x10) without loading ecx for the call, so fn_005a09d0 is declared
// __cdecl here rather than the __fastcall form suggested in the task.
extern "C" int __cdecl fn_005a09d0(int a1, int a2, int a3, int a4);

// INFERRED: unknown global at 0x94b7c8 (probably a vtable); the target stores its address.
extern "C" char g_0094b7c8[];

// INFERRED: this target's own name is unknown, so it uses the fn_<address> convention.
extern "C" void __cdecl fn_005a1220(int a, int b, int c)
{
	if (c != 3)
	{
		char zero = 0;
		fn_005a09d0(a, b, c, *(int*)&zero);
		return;
	}
	*(int*)b = (int)g_0094b7c8;
}

extern "C" int __fastcall fn_004490c0(void* self, int unusedEdx, float a1);
extern "C" int __fastcall fn_00448fd0(void* self, int unusedEdx, float a1);
extern "C" int __fastcall fn_00448f40(void* self, int unusedEdx, float a1);

// INFERRED: globals at fixed addresses
extern const char* g_defaultString; // 0x9317fc
extern const float g_floatConst;    // 0x8163a4

// INFERRED: interface object with virtual at slot 3 (+0xc)
struct IDispatcher
{
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3(void* obj, const std::string& s);
};

extern IDispatcher* g_dispatcher; // 0x96d52c

extern "C" void __fastcall fn_004492d0(void* self, int unusedEdx, bool force)
{
	if (!force)
	{
		const std::string& cur = *reinterpret_cast<std::string*>(reinterpret_cast<char*>(self) + 0x158);
		if (!(cur != g_defaultString))
			return;
	}

	fn_004490c0(self, 0, g_floatConst);
	((CRenderSettings*)self)->setMinMeshDetail(g_floatConst);
	fn_004490c0(self, 0, g_floatConst);
	fn_00448fd0(self, 0, g_floatConst);
	fn_00448f40(self, 0, g_floatConst);
	fn_00448fd0(self, 0, g_floatConst);

	std::string s(g_defaultString);
	void* sub = self ? reinterpret_cast<char*>(self) + 0x14 : 0;
	g_dispatcher->slot3(sub, s);
}

// INFERRED: this is boost::shared_ptr<Script>::create-style code (Creatable<Instance>::create<Script>(arg)).
// It returns its hidden result pointer in eax.
extern "C" int __fastcall fn_0045f340(void* self, int unusedEdx, int a1);
// INFERRED: shared_ptr<Script>(Script*, Creatable<Instance>::Deleter) ctor; the Deleter is passed as one dword.
extern "C" void* __fastcall fn_0045c0f0(void* self, int unusedEdx, void* p, int deleter);

extern "C" void* fn_0045f730(void* result, int arg)
{
	// INFERRED: Deleter holds a bool flag, initially false
	int deleter = 0;
	void* mem = malloc(0x178);
	void* obj = 0;
	if (mem)
	{
		fn_0045f340(mem, 0, arg);
		obj = mem;
	}
	fn_0045c0f0(result, 0, obj, deleter);
	return result;
}

extern "C" void __fastcall fn_006a107c(CRobloxWnd* self, int unusedEdx);

// INFERRED: protected members exposed through a derived accessor so the free function can call them
struct CRobloxWndAccess : CRobloxWnd
{
	using CRobloxWnd::swapBuffers;
	using CRobloxWnd::shutdownGraphics;
};

// INFERRED: objects at +0xb4/+0xb8 have a virtual deleting destructor (vtable slot 0, push 1)
struct Fn45fd80Owned
{
	virtual ~Fn45fd80Owned() {}
};

extern "C" void __fastcall fn_0045fd80(CRobloxWnd* self, int unusedEdx)
{
	char* p = (char*)self;
	CRobloxWndAccess* acc = static_cast<CRobloxWndAccess*>(self);
	acc->swapBuffers();
	self->setDataModel(0);
	if (*(int*)(p + 0x5c) == 2)
	{
		acc->shutdownGraphics();
		fn_006a107c(self, 0);
		return;
	}
	if (*(int*)(p + 0xb8) != 0)
	{
		Fn45fd80Owned* a = *(Fn45fd80Owned**)(p + 0xb4);
		if (a)
			delete a;
		*(int*)(p + 0xb4) = 0;
		Fn45fd80Owned* b = *(Fn45fd80Owned**)(p + 0xb8);
		if (b)
			delete b;
	}
	fn_006a107c(self, 0);
}

// INFERRED: Script ctor (0x5c9f70) is thiscall with one stack arg; shared_ptr<Script,Deleter> ctor (0x5c92e0) is thiscall (ptr, deleter).
extern "C" void __fastcall fn_005c9f70(void* self, int unusedEdx, void* arg);
extern "C" void __fastcall fn_005c92e0(void* self, int unusedEdx, void* ptr, int deleter);

// INFERRED: sret-style factory returning boost::shared_ptr<RBX::Script> via hidden first arg
extern "C" void* fn_005ca1c0(void* ret, void* arg)
{
	int deleter = 0;
	void* p = malloc(0x160);
	if (p)
		fn_005c9f70(p, 0, arg);
	fn_005c92e0(ret, 0, p, deleter);
	return ret;
}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Pants, RBX::Clothing, RBX::sPants>::Creator::create()
    const;

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ObjectValue, RBX::Instance,
    RBX::sObjectValue>::Creator::create() const;

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Reflection::Metadata::Member,
    RBX::Reflection::Metadata::Item, RBX::Reflection::Metadata::sMember>::Creator::create() const;

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Reflection::Metadata::Properties,
    RBX::Reflection::Metadata::Members, RBX::Reflection::Metadata::sProperties>::Creator::create() const;

template boost::shared_ptr<RBX::Instance> const& std::vector<boost::shared_ptr<RBX::Instance>,
    std::allocator<boost::shared_ptr<RBX::Instance> > >::at(unsigned int) const;

namespace boost
{
	template<class Target, class Source>
	Target polymorphic_cast(Source* x)
	{
		Target tmp = dynamic_cast<Target>(x);
		if (tmp == 0)
			throw std::bad_cast("bad cast");
		return tmp;
	}

	template RBX::ModelInstance* polymorphic_cast<RBX::ModelInstance*, RBX::Reflection::DescribedBase>(
	    RBX::Reflection::DescribedBase*);
}

typedef RBX::Reflection::SignalDescImpl<1, void(G3D::CoordinateFrame)>::GenericSlotAdapter F;

typedef RBX::Creatable<RBX::Instance>::Deleter D_;
template<class T> boost::shared_ptr<T> mk_(T* s) { return boost::shared_ptr<T>(s, D_()); }
#define MK(T, N) boost::shared_ptr<T> mkA##N(T* s) { return mk_<T>(s); } boost::shared_ptr<T> mkB##N(T* s) { return mk_<T>(s); } boost::shared_ptr<T> mkC##N(T* s) { return mk_<T>(s); }
MK(RBX::ScriptContext, 1)
MK(RBX::Stats::TypedStatsItem<bool>, 2)
MK(RBX::FilteredSelection<RBX::Instance>, 3)

struct sp_counted_base
{
	virtual void dispose() = 0; // vtbl+0 (dispose)
	virtual void destroy() = 0; // vtbl+4
	virtual void unused() = 0;  // vtbl+8
	int use_count;              // +4
	int weak_count;             // +8
};

struct SlotData
{
	int pad0;
	int pad1;
	int connectionState; // +8, tested for non-zero
};

struct SlotBase
{
	int pad[7];
	SlotData* data; // +0x1c
};

struct SignalImpl;

struct Connection
{
	int pad0;
	int p1;             // +4
	int p2;             // +8
	unsigned char flag; // +0xc
};

struct AnyHolder
{
	struct Vt
	{
		void(__fastcall* dtor)(AnyHolder*, int, int);
	};

	Vt* vt;
};

struct Owner
{
	SignalImpl* signal; // [this]
};

struct SharedCount
{
	int* px;
	sp_counted_base* pn;
};

// INFERRED: the disassembly pushes a single stack argument (4) and cleans it
// up with "add esp, 4", so this is really an allocator, i.e. operator new.
// The brief's declaration of this callee as a __fastcall helper with 7 args
// does not match the call site.

extern "C" void __cdecl fn_0047d410(SharedCount* a, int* b, int* c);
extern "C" void __fastcall fn_004d7d50(void* self, int unusedEdx, void* func);
extern "C" void __fastcall fn_004915b0(SlotBase* self, int unusedEdx, void* outSharedPtr, void* a);
extern "C" void __fastcall fn_0056a900(SignalImpl* self, int unusedEdx, void* ret, void* slotData, void* any);

extern "C" Connection* __fastcall fn_004d81c0(
    Owner* self, int unusedEdx, Connection* ret, int* value, SlotBase* slot, void* unused4)
{
	SlotData* d = slot->data;
	if (!d || d->connectionState == 0)
	{
		ret->p1 = 0;
		ret->p2 = 0;
		ret->flag = 0;
		return ret;
	}

	int* p = (int*)::operator new(4);
	if (p)
		*p = *value;

	SharedCount sc;
	::new (&sc) boost::detail::shared_count((int*)(p));
	SharedCount tmp;
	fn_0047d410(&tmp, p, p);

	AnyHolder* any = 0;
	fn_004d7d50(&any, 0, (char*)slot + 8);

	struct
	{
		void* a;
		void* b;
	} sharedData;

	fn_004915b0(slot, 0, &sharedData, &sharedData);

	fn_0056a900(self->signal, 0, ret, sharedData.a, &sc);

	if (any)
		any->vt->dtor(any, 0, 1);

	sp_counted_base* pn = sc.pn;
	if (pn)
	{
		if (--pn->use_count == 0)
		{
			pn->dispose();
			if (--pn->weak_count == 0)
				pn->unused();
		}
	}
	return ret;
}
