// Boost.cpp
// Boost threads: thread start, join, sleep and yield, thread groups and thread naming.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <windows.h>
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
#include "timeconv.inl"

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

	void set_thread_name(const char* name); // 00596db0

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

		// 00595ae0
		~ThreadPrioritySetter()
		{
			if (success)
				SetThreadPriority(GetCurrentThread(), old);
		}
	};

	// Thread entry that names the thread, sets its priority and runs the function, catching exceptions.
	// 00596ea0: INFERRED signature, the thread priority (ebp+0x28) follows the by-value name.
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

// 0057b760: function0<void>::function0<PrintExceptionBind> (INFERRED explicit instantiation).
#pragma inline_depth(0)

// 00577970 boost::bind(&StandardOut::print_exception, function0<void>, MessageType, bool), called with 005696f0.

// The other asynchronous DataModel helper 0057be10 wraps a two-string bind of a std::string(std::string, std::string)
// function in function0<std::string>: the stored functor is 0x3c bytes (function pointer + two std::string values).
typedef boost::_bi::bind_t<std::string, std::string(__cdecl*)(std::string, std::string),
    boost::_bi::list2<boost::_bi::value<std::string>, boost::_bi::value<std::string> > >
    StringPairBind;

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

extern const char* defaultThreadName;

// Returns the current thread's name, or the default name if none was set.
// 00596e60
const char* currentThreadName()
{
	boost::call_once(&RBX::boost_detail::init_foo, RBX::boost_detail::once_init_foo);
	std::string* name = RBX::boost_detail::foo->get();
	return name ? name->c_str() : defaultThreadName;
}

const char* defaultThreadName = "rbx_thread";

boost::mutex& __cdecl moo2()
{
	static boost::mutex m;
	return m;
}

#if defined(BOOST_HAS_WINTHREADS)
#if !defined(BOOST_NO_THREADEX)
#endif
#elif defined(BOOST_HAS_MPTASKS)

#endif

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

	// Win32 thread entry that runs the wrapped start function and frees its argument block.
	DWORD WINAPI ThreadProxy(LPVOID args)
	{
		ThreadProxyData* data = reinterpret_cast<ThreadProxyData*>(args);
		DWORD ret = data->start_address_(data->arglist_);
		delete data;
		return ret;
	}

	// Creates a thread with CreateThread using the _beginthreadex signature.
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

		// Blocks until the new thread has signalled that it started.
		void wait()
		{
			boost::mutex::scoped_lock scoped_lock(m_mutex);
			while (!m_started)
				m_condition.wait(scoped_lock);
		}

		// Signals the creator that the thread has started.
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
// Runs the thread's function after telling the creator it may return.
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
	// Wraps the calling thread in a non-joinable thread object.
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

	// Starts a new thread running the function and waits until it has copied it.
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

	// Detaches the thread if it was never joined.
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

	// Compares two thread objects by the underlying thread.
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

	// Waits for the thread to finish and releases its handle.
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

	// Sleeps the current thread until the given absolute time.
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

	// Gives up the rest of the current time slice.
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

	// Deletes all threads owned by the group.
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

	// Starts a new thread and adds it to the group.
	thread* thread_group::create_thread(const function0<void>& threadfunc)
	{
		// No scoped_lock required here since the only "shared data" that's
		// modified here occurs inside add_thread which does scoped_lock.
		std::auto_ptr<thread> thrd(new thread(threadfunc));
		add_thread(thrd.get());
		return thrd.release();
	}

	// Adds a thread to the group if it is not already there.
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

	// Removes a thread from the group if present.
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

	// Joins every thread in the group.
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

namespace RBX
{
	bool threadNamingEnabled; // 00949874

	// Thread naming hook; its guarded body is empty here.
	void SetThreadName(DWORD, const char*)
	{
		if (threadNamingEnabled)
		{
			__try
			{
			}
			__except (EXCEPTION_CONTINUE_EXECUTION)
			{
			}
		}
	}
}
