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

// 00595a80: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "util/Name.h"

extern unsigned char flag;

void __cdecl f(void)
{
    if (flag)
    {
        __try
        {
        }
        __except (-1)
        {
        }
    }
}
