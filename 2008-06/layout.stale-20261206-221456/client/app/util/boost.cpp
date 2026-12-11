// Thread-name storage of RBX util/boost.cpp (2008-06 client): foo 00975c90, once_init_foo 00975c94, init_foo 00596d50.
// Flags: the previous default flags plus the boost-function-pod-vtable profile that FunctorInst_00596bd0.cpp proves for
// thread_specific_ptr<std::string>::thread_specific_ptr() 00596bd0 and function1<void, void*>(tss_adapter) 00596b30,
// which init_foo's static constructs here.
#include <string>
#include <boost/thread/once.hpp>
#include <boost/thread/tss.hpp>

namespace RBX { namespace boost_detail {
boost::thread_specific_ptr<std::string>* foo;
boost::once_flag once_init_foo = BOOST_ONCE_INIT;

void init_foo()
{
    static boost::thread_specific_ptr<std::string> value;
    foo = &value;
}
} }

namespace RBX
{
	// 00596e60 (registry placeholder func_00596e60): RBX::get_thread_name (declared by AppFramework.cpp,
	// AppDocumentStartup.cpp, MainLogManagerState.cpp; ThreadLogManager's constructor calls it, caller 0042a4f0).
	// Body: call_once(init_foo 00596d50, once_init_foo 00975c94), foo 00975c90 ->get() 005a7570, then name->c_str()
	// or the function-local static 00949c60 ("rbx_thread" 00832314). Shape: openrbx Client/App/util/boost.cpp
	// get_thread_name (threadName() inline helper; `static const char* none`), placed after set_thread_name 00596db0.
	const char* get_thread_name()
	{
		static const char* none = "rbx_thread";

		boost::call_once(&boost_detail::init_foo, boost_detail::once_init_foo);
		std::string* name = boost_detail::foo->get();
		return name ? name->c_str() : none;
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::function1<void,std::basic_string<char,std::char_traits<char>,std::allocator<char> > *,std::allocator<boost::function_base> >;

// 2008-06 util/boost.cpp: RBX::ThreadPrioritySetter (a class local to boost.cpp in the donor rbxgs util/boost.cpp) and
// its only user run_in_background 00596ea0 (inactive). The other util/boost.cpp bodies (SetThreadName 00595a80,
// worker_thread, set_thread_name 00596db0) live in ReflectionDescriptors.cpp (another owner); flags line copied from it.
// ??1ThreadPrioritySetter 00595ae0 is out of line only for the EH unwind funclet 007d2319 (lea ecx,[ebp-0x1c]; jmp),
// run_in_background inlines it on the normal path (00596f17..00596f21), so it needs this parent in the same unit.
#include <windows.h>
#include <exception>
#include "util/boost.hpp"
#include "util/standardout.h"

namespace RBX
{
	void set_thread_name(const char* name); // 00596db0 (ReflectionDescriptors.cpp)

	// Donor rbxgs util/boost.cpp shape: old priority +0x0, success flag +0x4 (00596ef6 / 00596f07).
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

// boost::function0<void> invoker for boost::bind(&StandardOut::print_exception 005696f0, function0<void>, MessageType,
// bool), the background job DataModel builds in its asynchronous HTTP helpers 0057bc00 / 0057be10 (both push
// 005696f0 into the bind constructor 00577970 and pass the 0x38-byte bind_t to function0<void>::function0 0057b760,
// which stores the functor on the heap and the stored vtable 008302ec = { manager 0057a9b0, invoker 00577650 }).
// The owning DataModel bodies 0057bc00 / 0057be10 are not recovered (the batch 30 notes list a core
// v8datamodel/DataModel.h httpGet declaration blocker), so the boost templates they instantiate are explicit here.
// boost-function-pod-vtable: 0057b760 stores the constant stored-vtable address 008302ec without a static-local guard;
// with the stock boost 1.34.1 function_template.hpp the constructor is 177/184 B instead of 154 B.
#include <boost/bind.hpp>
#include <boost/function.hpp>

typedef boost::_bi::bind_t<
	void,
	void (__cdecl*)(const boost::function0<void>&, RBX::MessageType, bool),
	boost::_bi::list3<
		boost::_bi::value<boost::function0<void> >,
		boost::_bi::value<RBX::MessageType>,
		boost::_bi::value<bool> > > PrintExceptionBind;

// 00577650 ?invoke@?$void_function_obj_invoker0@V?$bind_t@XP6AXABV?$function0@XV?$allocator@Vfunction_base@boost@@@std@@@boost@@W4MessageType@RBX@@_N@Z...
// (27 B: obj_ptr = buf; push bool +0x30, MessageType +0x28, &function0 +8; call f +0).
template struct boost::detail::function::void_function_obj_invoker0<PrintExceptionBind, void>;
// 0057a9b0 functor_manager<PrintExceptionBind, std::allocator<function_base> >::manage (registry name).
template struct boost::detail::function::functor_manager<PrintExceptionBind, std::allocator<boost::function_base> >;

// 0057b760 function0<void>::function0<PrintExceptionBind>(PrintExceptionBind, int): new 0x38, _Construct 00577b20,
// stores vtable 008302ec (ret 0x3c = the by-value bind_t plus the enable_if int).
// INFERRED: explicit instantiation of the SFINAE-constrained constructor is rejected by cl 15.00 (C2770), so it is
// emitted by use; inline_depth(0) keeps it out of line like the original.
#pragma inline_depth(0)
void rbxMakePrintExceptionFn(boost::function0<void>* out, PrintExceptionBind b) { new (out) boost::function0<void>(b); }
// 00577970 boost::bind(&StandardOut::print_exception, function0<void>, MessageType, bool), called with 005696f0.
template PrintExceptionBind boost::bind<void, const boost::function0<void>&, RBX::MessageType, bool, boost::function0<void>, RBX::MessageType, bool>(
	void (__cdecl*)(const boost::function0<void>&, RBX::MessageType, bool), boost::function0<void>, RBX::MessageType, bool);

// The other asynchronous DataModel helper 0057be10 wraps a two-string bind of a std::string(std::string, std::string)
// function in function0<std::string>: the stored functor is 0x3c bytes (function pointer + two std::string values).
typedef boost::_bi::bind_t<
	std::string,
	std::string (__cdecl*)(std::string, std::string),
	boost::_bi::list2<
		boost::_bi::value<std::string>,
		boost::_bi::value<std::string> > > StringPairBind;

// 00577ae0 functor_manager<StringPairBind, std::allocator<function_base> >::manage (registry name) and its heap
// manager 005778c0 (registry func_005778c0, called only from 00577ae0: clone = new 0x3c + copy 00577370, destroy =
// ~list2 00575700 + delete, check_functor_type against typeid(StringPairBind) 00946a70).
template struct boost::detail::function::functor_manager<StringPairBind, std::allocator<boost::function_base> >;
// 00578ad0 (registry func_00578ad0) function0<std::string>::function0<StringPairBind>(StringPairBind, int): called
// from 0057be10 (0057befa); new 0x3c, stores the stored vtable 00830040 (ret 0x40 = the by-value bind_t plus the int).
void rbxMakeStringPairFn(boost::function0<std::string>* out, StringPairBind b) { new (out) boost::function0<std::string>(b); }
#pragma inline_depth()

// INFERRED: the disassembly reads two stack arguments and ends in a plain `ret`,
// so this is cdecl (void* dest, const void* src), not the __thiscall the header
// claims. It looks like a placement copy-construct of a list/bind node.
// INFERRED: the node layout is a dword, 4 bytes of padding, then a
// boost::bind storage2 member at +8, plus one trailing dword at storage+0x40.

struct NodeStorage {
    char bytes[0x44];
};

struct BindNode {
    int first;
    int pad;
    NodeStorage storage;
};

// storage2 copy constructor (thiscall: ecx = this, one stack arg)
extern "C" void __fastcall fn_005962d0(NodeStorage* self, int unusedEdx, const NodeStorage* src);

extern "C" void fn_00596a50(BindNode* dest, const BindNode* src)
{
    if (dest) {
        dest->first = src->first;
        fn_005962d0(&dest->storage, 0, &src->storage);
        *(int*)(dest->storage.bytes + 0x40) = *(const int*)(src->storage.bytes + 0x40);
    }
}

// INFERRED: layout from the disassembly. +0 callback, +8 payload, +0x28 std::string, +0x48 int.
struct fn_00596400_Node;
typedef void (__cdecl *fn_00596400_Callback)(void* payload, std::string name, int value);

struct fn_00596400_Node {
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
