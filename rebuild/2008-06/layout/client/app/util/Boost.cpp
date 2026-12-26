// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include <boost/thread/tss.hpp>
#include "util/standardout.h"
#include <boost/bind.hpp>
#include <boost/iostreams/copy.hpp>
#include <boost/thread/mutex.hpp>
#include <string>
#include "script/ScriptContext.h"
#include "v8datamodel/Selection.h"
#include "CRenderSettings.h"
#include "CRobloxView.h"
#include "v8datamodel/Clothing.h"
#include "util/Object.inl"
#include "v8datamodel/Value.h"
#include "reflection/Metadata.h"
#include "v8datamodel/ModelInstance.h"
#include <mbctype.h>

namespace RBX
{
	namespace boost_detail
	{
		boost::thread_specific_ptr<std::string>* foo;
		boost::once_flag once_init_foo = BOOST_ONCE_INIT;

		void init_foo()
		{
			static boost::thread_specific_ptr<std::string> value;
			foo = &value;
		}
	}

	// 00596e60
	const char* get_thread_name()
	{
		static const char* none = "rbx_thread";

		boost::call_once(&boost_detail::init_foo, boost_detail::once_init_foo);
		std::string* name = boost_detail::foo->get();
		return name ? name->c_str() : none;
	}

	void set_thread_name(const char* name); // 00596db0 (ReflectionDescriptors.cpp)

	class ThreadPrioritySetter
	{
	private:
		const int old;
		bool success;

	public:
		ThreadPrioritySetter(int priority)
		    : old(GetThreadPriority(GetCurrentThread())),
		      success(SetThreadPriority(GetCurrentThread(), priority) == TRUE)
		{
		}

		// 00595ae0 ??1ThreadPrioritySetter@RBX@@QAE@XZ (registry)
		~ThreadPrioritySetter()
		{
			if (success)
				SetThreadPriority(GetCurrentThread(), old);
		}
	};

	// 00596ea0: identity from its neighbours (set_thread_name 00596db0, background_function 00597110 binds it), the
	// GetThreadPriority / SetThreadPriority pair and the catch string 00832320 "Crashed via C++ exception in
	// thread_function:". INFERRED: the 2008 signature adds the thread priority (ebp+0x28, after the by-value name);
	// ReflectionDescriptors.cpp declares the matching background_function(threadfunc, name, priority).
	void run_in_background(const boost::function0<void>& threadfunc, std::string name, int priority)
	{
		try
		{
			set_thread_name(name.c_str());

			{
				ThreadPrioritySetter set(priority);
				threadfunc();
			}
		}
		catch (std::exception& ex)
		{
			StandardOut::singleton()->print(MESSAGE_ERROR, "Crashed via C++ exception in thread_function:", ex.what());
		}
	}
}

typedef boost::_bi::bind_t<void, void(__cdecl*)(const boost::function0<void>&, RBX::MessageType, bool),
    boost::_bi::list3<boost::_bi::value<boost::function0<void> >, boost::_bi::value<RBX::MessageType>,
        boost::_bi::value<bool> > >
    PrintExceptionBind;

// 00577650

// 0057b760 function0<void>::function0<PrintExceptionBind>(PrintExceptionBind, int): new 0x38, _Construct 00577b20,
// stores vtable 008302ec (ret 0x3c = the by-value bind_t plus the enable_if int).
// INFERRED: explicit instantiation of the SFINAE-constrained constructor is rejected by cl 15.00 (C2770), so it is
// emitted by use; inline_depth(0) keeps it out of line like the original.
#pragma inline_depth(0)

void rbxMakePrintExceptionFn(boost::function0<void>* out, PrintExceptionBind b)
{
	new (out) boost::function0<void>(b);
}

// 00577970 boost::bind(&StandardOut::print_exception, function0<void>, MessageType, bool), called with 005696f0.
template PrintExceptionBind boost::bind<void, const boost::function0<void>&, RBX::MessageType, bool,
    boost::function0<void>, RBX::MessageType, bool>(
    void(__cdecl*)(const boost::function0<void>&, RBX::MessageType, bool), boost::function0<void>, RBX::MessageType,
    bool);

// The other asynchronous DataModel helper 0057be10 wraps a two-string bind of a std::string(std::string, std::string)
// function in function0<std::string>: the stored functor is 0x3c bytes (function pointer + two std::string values).
typedef boost::_bi::bind_t<std::string, std::string(__cdecl*)(std::string, std::string),
    boost::_bi::list2<boost::_bi::value<std::string>, boost::_bi::value<std::string> > >
    StringPairBind;

// 00577ae0
void rbxMakeStringPairFn(boost::function0<std::string>* out, StringPairBind b)
{
	new (out) boost::function0<std::string>(b);
}

#pragma inline_depth()

// INFERRED: the disassembly reads two stack arguments and ends in a plain `ret`,
// so this is cdecl (void* dest, const void* src), not the __thiscall the header
// claims. It looks like a placement copy-construct of a list/bind node.
// INFERRED: the node layout is a dword, 4 bytes of padding, then a
// boost::bind storage2 member at +8, plus one trailing dword at storage+0x40.

struct NodeStorage
{
	char bytes[0x44];
};

struct BindNode
{
	int first;
	int pad;
	NodeStorage storage;
};

extern "C" void __fastcall fn_005962d0(NodeStorage* self, int unusedEdx, const NodeStorage* src);

extern "C" void fn_00596a50(BindNode* dest, const BindNode* src)
{
	if (dest)
	{
		dest->first = src->first;
		fn_005962d0(&dest->storage, 0, &src->storage);
		*(int*)(dest->storage.bytes + 0x40) = *(const int*)(src->storage.bytes + 0x40);
	}
}

// INFERRED: layout from the disassembly. +0 callback, +8 payload, +0x28 std::string, +0x48 int.
struct fn_00596400_Node;
typedef void(__cdecl* fn_00596400_Callback)(void* payload, std::string name, int value);

struct fn_00596400_Node
{
	fn_00596400_Callback callback;
	char pad04[4];
	char payload[0x20];
	std::string name;
	int value;
};

extern "C" void fn_00596400(fn_00596400_Node** arg)
{
	fn_00596400_Node* n = *arg;
	n->callback(n->payload, n->name, n->value);
}

template class boost::function1<void, std::basic_string<char, std::char_traits<char>, std::allocator<char> >*,
    std::allocator<boost::function_base> >;
template struct boost::detail::function::void_function_obj_invoker0<PrintExceptionBind, void>;
template struct boost::detail::function::functor_manager<PrintExceptionBind, std::allocator<boost::function_base> >;
template struct boost::detail::function::functor_manager<StringPairBind, std::allocator<boost::function_base> >;

// ---- merged from ThreadName.cpp ----
namespace RBX
{
	namespace boost_detail
	{
		extern boost::thread_specific_ptr<std::string>* foo;
		extern boost::once_flag once_init_foo;
		void init_foo();
	}
}

extern const char* defaultThreadName;

const char* currentThreadName()
{
	boost::call_once(&RBX::boost_detail::init_foo, RBX::boost_detail::once_init_foo);
	std::string* name = RBX::boost_detail::foo->get();
	return name ? name->c_str() : defaultThreadName;
}

template class boost::thread_specific_ptr<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >;

const char* defaultThreadName = "rbx_thread";

template std::streamsize boost::iostreams::detail::copy_impl(
    boost::reference_wrapper<std::istream>, boost::reference_wrapper<std::ostream>, std::streamsize);

boost::mutex& __cdecl moo2()
{
	static boost::mutex m;
	return m;
}

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
extern "C" int __fastcall fn_00679120(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

// INFERRED: std::vector<float>-like with a dword at 0 (proxy/allocator) and begin/last/end at +0xc/+0x10/+0x14
struct FloatVec
{
	int proxy;
	int pad[2];
	float* first;
	float* last;
	float* end;
};

extern "C" void __fastcall fn_00679920(FloatVec* self, int unusedEdx, const float* val)
{
	int cap = self->first ? (int)(self->end - self->first) : 0;
	if ((int)(self->last - self->first) < cap)
	{
		*self->last++ = *val;
		return;
	}
	int out[2];
	fn_00679120(self, 0, (int)out, self->proxy, (int)self->last, (int)val);
}

// INFERRED: globals at 0x97db4c (result) / 0x97db50 (initialized flag); GUIDs at 0x81e448 / 0x81e458.
extern void* g_cachedResult;
extern bool g_cachedInit;
extern const CLSID g_clsid;
extern const IID g_iid;

// INFERRED: COM interface, only vtable slots 0x48, 0x5c and Release(2) are used.
struct IUnknownLike
{
	void** vtbl;
};

extern "C" void* fn_00678510()
{
	if (!g_cachedInit)
	{
		IUnknownLike* obj = 0;
		void* out = 0;
		CoInitialize(0);
		if (CoCreateInstance(g_clsid, 0, CLSCTX_INPROC_SERVER, g_iid, (void**)&obj) >= 0)
		{
			((HRESULT(__stdcall*)(IUnknownLike*, int))obj->vtbl[0x48 / 4])(obj, 0);
			DWORD flags = 0x10004000;
			if (((HRESULT(__stdcall*)(IUnknownLike*, DWORD*, void**, void**))obj->vtbl[0x5c / 4])(
			        obj, &flags, &g_cachedResult, &out) < 0)
			{
				g_cachedResult = 0;
				out = 0;
			}
			((ULONG(__stdcall*)(IUnknownLike*))obj->vtbl[8 / 4])(obj);
		}
		CoUninitialize();
		g_cachedInit = true;
	}
	return g_cachedResult;
}

// INFERRED: std::__adjust_heap shape (sift down to leaf, then push-heap via fn_00678660)
extern "C" void fn_00678660(float* first, int hole, int top, float value);

extern "C" void fn_00678780(float* first, int hole, int len, float value)
{
	int top = hole;
	int child = 2 * hole + 2;
	while (child < len)
	{
		if (first[child - 1] > first[child])
			--child;
		first[hole] = first[child];
		hole = child;
		child = 2 * child + 2;
	}
	if (child == len)
	{
		first[hole] = first[len - 1];
		hole = len - 1;
	}
	fn_00678660(first, hole, top, value);
}

// INFERRED: red-black tree node layout of a std::map<std::string, T> (MSVC 2008 release).
struct MapNode
{
	MapNode* left;   // +0x00
	MapNode* parent; // +0x04
	MapNode* right;  // +0x08
	std::string key; // +0x0c
	char pad[0x7d - 0x0c - sizeof(std::string)];
	char isnil; // +0x7d
};

// INFERRED: owner class holds the map's head node pointer at +0x18
struct MapOwner
{
	char pad[0x18];
	MapNode* head;
};

// lower_bound on a string-keyed map; returns head node if not found
extern "C" MapNode* __fastcall fn_00678830(MapOwner* self, int unusedEdx, const std::string& key)
{
	MapNode* result = self->head;
	MapNode* node = result->parent;
	while (!node->isnil)
	{
		if (node->key < key)
		{
			node = node->right;
		}
		else
		{
			result = node;
			node = node->left;
		}
	}
	return result;
}

// INFERRED: this is an MSVC 2008 std::_Sort introsort loop on 4-byte elements.
// The disassembly pushes 3 args and pops them with add esp,0xc, so it is plain cdecl.

struct SortPair
{
	int* first;
	int* second;
};

// _Unguarded_partition(pair* out, first, last)
extern "C" int fn_006789e0(SortPair* out, int* first, int* last);
// _Insertion_sort-like helper (first, last, 0)
extern "C" int fn_00678950(int* first, int* last, int zero);
// make_heap-like helper (first, last, 0, 0)
extern "C" int fn_00678910(int* first, int* last, int a3, int a4);
// sort_heap-like helper (first, last)
extern "C" int fn_00678d70(int* first, int* last);

extern "C" void fn_006791e0(int* first, int* last, int ideal)
{
	while ((last - first) > 32)
	{
		if (ideal <= 0)
		{
			if ((last - first) > 1)
				fn_00678910(first, last, 0, 0);
			fn_00678d70(first, last);
			return;
		}

		SortPair mid;
		fn_006789e0(&mid, first, last);

		ideal /= 2;
		ideal += ideal / 2;

		if ((mid.first - first) < (last - mid.second))
		{
			fn_006791e0(first, mid.first, ideal);
			first = mid.second;
		}
		else
		{
			fn_006791e0(mid.second, last, ideal);
			last = mid.first;
		}
	}

	if ((last - first) > 1)
		fn_00678950(first, last, 0);
}

extern "C" int __fastcall fn_006790b0(void* self, int unusedEdx, int a1, int a2);

struct Node
{
	Node* owner;
};

struct Obj
{
	Node* node;
};

// INFERRED: __thiscall ctor, one stack arg forwarded to fn_006790b0 with a 0.0f float; node alloc size 4 with back pointer
extern "C" Obj* __fastcall fn_006798b0(Obj* self, int unusedEdx, int arg1)
{
	Node* n = (Node*)::operator new(4);
	if (n)
		n->owner = (Node*)self;
	self->node = n;
	float zero = 0.0f;
	fn_006790b0(self, 0, arg1, (int)&zero);
	return self;
}

// Draft file for RBX::World member functions

namespace RBX
{
	// TODO: Add function definitions here

} // namespace RBX
#pragma float_control(pop)

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: boost::signals::detail::signal_base_impl::empty() (named_slot_map at this+8):
// true when no slot is still connected. The iterator is a checked-iterator
// wrapper (0x1c bytes), laid out from the disassembly.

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
#pragma float_control(pop)

extern "C" long __cdecl _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long __cdecl _InterlockedDecrement(volatile long*);
#pragma intrinsic(_InterlockedDecrement)

struct Control
{
	virtual ~Control();
	virtual void dispose() = 0;
	virtual void destroy() = 0;
	volatile long strong;
	volatile long weak;
	void release();
};

struct Object
{
	void set(void*);
};

struct Shared
{
	Object* pointer;
	Control* control;

	~Shared()
	{
		if (control)
			control->release();
	}

	Object* get() const { return pointer; }
};

inline void Control::release()
{
	if (_InterlockedDecrement(&strong) == 0)
	{
		dispose();
		if (_InterlockedDecrement(&weak) == 0)
			destroy();
	}
}

struct Lock
{
	void acquire();
	void release();
};

struct Guard
{
	Lock* lock;
	bool acquired;

	Guard(Lock* p) : lock(p)
	{
		lock->acquire();
		acquired = true;
	}

	~Guard()
	{
		if (acquired)
			lock->release();
	}
};

Shared __cdecl create();
Shared __cdecl factory();

void* __cdecl f()
{
	Guard guard(reinterpret_cast<Lock*>(0x00974aa0));
	if (*reinterpret_cast<void**>(0x0096dd10) == 0)
	{
		Shared object = create();
		object.pointer->set(factory().get());
	}
	return *reinterpret_cast<void**>(0x0096dd10);
}

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// util/http.cpp; it is MFC library code. Names/layout INFERRED from the body.

struct Fn007bca0bModuleState
{
	char pad0[0x14];
	unsigned char mbEnabled;
	char pad1[0x44 - 0x15];
	int codePage;
};

Fn007bca0bModuleState* __stdcall Fn007bca0bGetModuleState(); // 006a0926 AfxGetModuleState (static thunk, direct call)

int __stdcall Fn007bca0bSetCodePage(int enabled, int codePage)
{
	Fn007bca0bModuleState* state = Fn007bca0bGetModuleState();
	state->mbEnabled = enabled;
	state->codePage = codePage;
	if (!enabled)
		_setmbcp(_MB_CP_ANSI);
	return 1;
}
#pragma float_control(pop)

struct String;
typedef void(__thiscall* DestroyStringFunction)(String*);

// __fastcall(ecx=this, edx unused) has the same register/stack contract as a one-argument __thiscall with no stack args
static void __fastcall destroyStringImpl(String* s, int)
{
	reinterpret_cast<std::string*>(s)->~basic_string();
}

DestroyStringFunction destroyString = (DestroyStringFunction)destroyStringImpl;

// ---- merged from BoostThreadStartup.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/detail/config.hpp>

#include <boost/thread/thread.hpp>
#include <boost/thread/xtime.hpp>
#include <boost/thread/condition.hpp>
#include <cassert>

#if defined(BOOST_HAS_WINTHREADS)
#include <windows.h>
#if !defined(BOOST_NO_THREADEX)
#include <process.h>
#endif
#elif defined(BOOST_HAS_MPTASKS)
#include <DriverServices.h>

#include "init.hpp"
#include "safe.hpp"
#endif

#include "timeconv.inl"

#if defined(BOOST_HAS_WINTHREADS)
#include "boost/thread/detail/tss_hooks.hpp"
#endif

namespace
{
#if defined(BOOST_HAS_WINTHREADS) && defined(BOOST_NO_THREADEX)
	// Windows CE doesn't define _beginthreadex

	struct ThreadProxyData
	{
		typedef unsigned(__stdcall* func)(void*);
		func start_address_;
		void* arglist_;

		ThreadProxyData(func start_address, void* arglist) : start_address_(start_address), arglist_(arglist) {}
	};

	DWORD WINAPI ThreadProxy(LPVOID args)
	{
		ThreadProxyData* data = reinterpret_cast<ThreadProxyData*>(args);
		DWORD ret = data->start_address_(data->arglist_);
		delete data;
		return ret;
	}

	inline unsigned _beginthreadex(void* security, unsigned stack_size, unsigned(__stdcall* start_address)(void*),
	    void* arglist, unsigned initflag, unsigned* thrdaddr)
	{
		DWORD threadID;
		HANDLE hthread = CreateThread(static_cast<LPSECURITY_ATTRIBUTES>(security), stack_size, ThreadProxy,
		    new ThreadProxyData(start_address, arglist), initflag, &threadID);
		if (hthread != 0)
			*thrdaddr = threadID;
		return reinterpret_cast<unsigned>(hthread);
	}
#endif

	class thread_param
	{
	public:
		thread_param(const boost::function0<void>& threadfunc) : m_threadfunc(threadfunc), m_started(false) {}

		void wait()
		{
			boost::mutex::scoped_lock scoped_lock(m_mutex);
			while (!m_started)
				m_condition.wait(scoped_lock);
		}

		void started()
		{
			boost::mutex::scoped_lock scoped_lock(m_mutex);
			m_started = true;
			m_condition.notify_one();
		}

		boost::mutex m_mutex;
		boost::condition m_condition;
		const boost::function0<void>& m_threadfunc;
		bool m_started;
	};

} // unnamed namespace

extern "C"
{
#if defined(BOOST_HAS_WINTHREADS)
unsigned __stdcall thread_proxy(void* param)
#elif defined(BOOST_HAS_PTHREADS)
static void* thread_proxy(void* param)
#elif defined(BOOST_HAS_MPTASKS)
static OSStatus thread_proxy(void* param)
#endif
{
	//try
	//{
	thread_param* p = static_cast<thread_param*>(param);
	boost::function0<void> threadfunc = p->m_threadfunc;
	p->started();
	threadfunc();
#if defined(BOOST_HAS_WINTHREADS)
	on_thread_exit();
#endif
	//}
	//catch (...)
	//{
#if defined(BOOST_HAS_WINTHREADS)
	//    on_thread_exit();
#endif
	//}
#if defined(BOOST_HAS_MPTASKS)
	::boost::detail::thread_cleanup();
#endif
	return 0;
}
}

namespace boost
{
	thread::thread() : m_joinable(false)
	{
#if defined(BOOST_HAS_WINTHREADS)
		m_thread = reinterpret_cast<void*>(GetCurrentThread());
		m_id = GetCurrentThreadId();
#elif defined(BOOST_HAS_PTHREADS)
		m_thread = pthread_self();
#elif defined(BOOST_HAS_MPTASKS)
		threads::mac::detail::thread_init();
		threads::mac::detail::create_singletons();
		m_pTaskID = MPCurrentTaskID();
		m_pJoinQueueID = kInvalidID;
#endif
	}

	thread::thread(const function0<void>& threadfunc) : m_joinable(true)
	{
		thread_param param(threadfunc);
#if defined(BOOST_HAS_WINTHREADS)
		m_thread = reinterpret_cast<void*>(_beginthreadex(0, 0, &thread_proxy, &param, 0, &m_id));
		if (!m_thread)
			throw thread_resource_error();
#elif defined(BOOST_HAS_PTHREADS)
		int res = 0;
		res = pthread_create(&m_thread, 0, &thread_proxy, &param);
		if (res != 0)
			throw thread_resource_error();
#elif defined(BOOST_HAS_MPTASKS)
		threads::mac::detail::thread_init();
		threads::mac::detail::create_singletons();
		OSStatus lStatus = noErr;

		m_pJoinQueueID = kInvalidID;
		m_pTaskID = kInvalidID;

		lStatus = MPCreateQueue(&m_pJoinQueueID);
		if (lStatus != noErr)
			throw thread_resource_error();

		lStatus = MPCreateTask(&thread_proxy, &param, 0UL, m_pJoinQueueID, NULL, NULL, 0UL, &m_pTaskID);
		if (lStatus != noErr)
		{
			lStatus = MPDeleteQueue(m_pJoinQueueID);
			assert(lStatus == noErr);
			throw thread_resource_error();
		}
#endif
		param.wait();
	}

	thread::~thread()
	{
		if (m_joinable)
		{
#if defined(BOOST_HAS_WINTHREADS)
			int res = 0;
			res = CloseHandle(reinterpret_cast<HANDLE>(m_thread));
			assert(res);
#elif defined(BOOST_HAS_PTHREADS)
			pthread_detach(m_thread);
#elif defined(BOOST_HAS_MPTASKS)
			assert(m_pJoinQueueID != kInvalidID);
			OSStatus lStatus = MPDeleteQueue(m_pJoinQueueID);
			assert(lStatus == noErr);
#endif
		}
	}

	bool thread::operator==(const thread& other) const
	{
#if defined(BOOST_HAS_WINTHREADS)
		return other.m_id == m_id;
#elif defined(BOOST_HAS_PTHREADS)
		return pthread_equal(m_thread, other.m_thread) != 0;
#elif defined(BOOST_HAS_MPTASKS)
		return other.m_pTaskID == m_pTaskID;
#endif
	}

	bool thread::operator!=(const thread& other) const
	{
		return !operator==(other);
	}

	void thread::join()
	{
		assert(m_joinable); //See race condition comment below
		int res = 0;
#if defined(BOOST_HAS_WINTHREADS)
		res = WaitForSingleObject(reinterpret_cast<HANDLE>(m_thread), INFINITE);
		assert(res == WAIT_OBJECT_0);
		res = CloseHandle(reinterpret_cast<HANDLE>(m_thread));
		assert(res);
#elif defined(BOOST_HAS_PTHREADS)
		res = pthread_join(m_thread, 0);
		assert(res == 0);
#elif defined(BOOST_HAS_MPTASKS)
		OSStatus lStatus = threads::mac::detail::safe_wait_on_queue(m_pJoinQueueID, NULL, NULL, NULL, kDurationForever);
		assert(lStatus == noErr);
#endif
		// This isn't a race condition since any race that could occur would
		// have us in undefined behavior territory any way.
		m_joinable = false;
	}

	void thread::sleep(const xtime& xt)
	{
		for (int foo = 0; foo < 5; ++foo)
		{
#if defined(BOOST_HAS_WINTHREADS)
			int milliseconds;
			to_duration(xt, milliseconds);
			Sleep(milliseconds);
#elif defined(BOOST_HAS_PTHREADS)
#if defined(BOOST_HAS_PTHREAD_DELAY_NP)
			timespec ts;
			to_timespec_duration(xt, ts);
			int res = 0;
			res = pthread_delay_np(&ts);
			assert(res == 0);
#elif defined(BOOST_HAS_NANOSLEEP)
			timespec ts;
			to_timespec_duration(xt, ts);

			//  nanosleep takes a timespec that is an offset, not
			//  an absolute time.
			nanosleep(&ts, 0);
#else
			mutex mx;
			mutex::scoped_lock lock(mx);
			condition cond;
			cond.timed_wait(lock, xt);
#endif
#elif defined(BOOST_HAS_MPTASKS)
			int microseconds;
			to_microduration(xt, microseconds);
			Duration lMicroseconds(kDurationMicrosecond * microseconds);
			AbsoluteTime sWakeTime(DurationToAbsolute(lMicroseconds));
			threads::mac::detail::safe_delay_until(&sWakeTime);
#endif
			xtime cur;
			xtime_get(&cur, TIME_UTC);
			if (xtime_cmp(xt, cur) <= 0)
				return;
		}
	}

	void thread::yield()
	{
#if defined(BOOST_HAS_WINTHREADS)
		Sleep(0);
#elif defined(BOOST_HAS_PTHREADS)
#if defined(BOOST_HAS_SCHED_YIELD)
		int res = 0;
		res = sched_yield();
		assert(res == 0);
#elif defined(BOOST_HAS_PTHREAD_YIELD)
		int res = 0;
		res = pthread_yield();
		assert(res == 0);
#else
		xtime xt;
		xtime_get(&xt, TIME_UTC);
		sleep(xt);
#endif
#elif defined(BOOST_HAS_MPTASKS)
		MPYield();
#endif
	}

	thread_group::thread_group() {}

	thread_group::~thread_group()
	{
		// We shouldn't have to scoped_lock here, since referencing this object
		// from another thread while we're deleting it in the current thread is
		// going to lead to undefined behavior any way.
		for (std::list<thread*>::iterator it = m_threads.begin(); it != m_threads.end(); ++it)
		{
			delete (*it);
		}
	}

	thread* thread_group::create_thread(const function0<void>& threadfunc)
	{
		// No scoped_lock required here since the only "shared data" that's
		// modified here occurs inside add_thread which does scoped_lock.
		std::auto_ptr<thread> thrd(new thread(threadfunc));
		add_thread(thrd.get());
		return thrd.release();
	}

	void thread_group::add_thread(thread* thrd)
	{
		mutex::scoped_lock scoped_lock(m_mutex);

		// For now we'll simply ignore requests to add a thread object multiple
		// times. Should we consider this an error and either throw or return an
		// error value?
		std::list<thread*>::iterator it = std::find(m_threads.begin(), m_threads.end(), thrd);
		assert(it == m_threads.end());
		if (it == m_threads.end())
			m_threads.push_back(thrd);
	}

	void thread_group::remove_thread(thread* thrd)
	{
		mutex::scoped_lock scoped_lock(m_mutex);

		// For now we'll simply ignore requests to remove a thread object that's
		// not in the group. Should we consider this an error and either throw or
		// return an error value?
		std::list<thread*>::iterator it = std::find(m_threads.begin(), m_threads.end(), thrd);
		assert(it != m_threads.end());
		if (it != m_threads.end())
			m_threads.erase(it);
	}

	void thread_group::join_all()
	{
		mutex::scoped_lock scoped_lock(m_mutex);
		for (std::list<thread*>::iterator it = m_threads.begin(); it != m_threads.end(); ++it)
		{
			(*it)->join();
		}
	}

	int thread_group::size()
	{
		return m_threads.size();
	}

} // namespace boost
