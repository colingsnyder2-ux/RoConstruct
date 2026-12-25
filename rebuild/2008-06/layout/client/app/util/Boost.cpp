// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include <boost/thread/tss.hpp>
#include "util/standardout.h"
#include <boost/bind.hpp>
#include <boost/iostreams/copy.hpp>
#include <boost/thread/mutex.hpp>
#include <string>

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
