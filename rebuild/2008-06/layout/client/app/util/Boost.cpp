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
#include <ddraw.h>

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

extern const char* defaultThreadName;

// 00596e60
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
// INFERRED: globals at 0x97db4c (result) / 0x97db50 (initialized flag); GUIDs at 0x81e448 / 0x81e458.
extern void* g_cachedResult;
extern bool g_cachedInit;
extern const CLSID g_clsid;
extern const IID g_iid;

extern "C" void* fn_00678510()
{
	if (!g_cachedInit)
	{
		IDirectDraw7* obj = 0;
		DWORD free = 0;
		CoInitialize(0);
		if (CoCreateInstance(g_clsid, 0, CLSCTX_INPROC_SERVER, g_iid, (void**)&obj) >= 0)
		{
			obj->Initialize(0);
			DDSCAPS2 caps;
			caps.dwCaps = DDSCAPS_VIDEOMEMORY | DDSCAPS_LOCALVIDMEM;
			if (FAILED(obj->GetAvailableVidMem(&caps, (DWORD*)&g_cachedResult, &free)))
			{
				g_cachedResult = 0;
				free = 0;
			}
			obj->Release();
		}
		CoUninitialize();
		g_cachedInit = true;
	}
	return g_cachedResult;
}

#pragma float_control(pop)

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

// Still referenced (??1Shared) by v8datamodel/JointsService.cpp.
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
