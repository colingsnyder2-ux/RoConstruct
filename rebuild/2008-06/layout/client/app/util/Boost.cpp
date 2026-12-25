// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include <boost/thread/tss.hpp>
#include "util/standardout.h"
#include <boost/bind.hpp>
#include <boost/iostreams/copy.hpp>
#include <boost/thread/mutex.hpp>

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
