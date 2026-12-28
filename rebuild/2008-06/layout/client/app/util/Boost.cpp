// Boost.cpp
// Worker threads, background functions and thread naming on top of Boost.Thread.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/tss.hpp>
#include <boost/iostreams/copy.hpp>
#include "script/ScriptContext.h"
#include "v8datamodel/Selection.h"
#include "CRenderSettings.h"
#include "CRobloxView.h"
#include "v8datamodel/Clothing.h"
#include "v8datamodel/Value.h"
#include "reflection/Metadata.h"
#include "v8datamodel/ModelInstance.h"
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

	void set_thread_name(const char* name);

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

		~ThreadPrioritySetter()
		{
			if (success)
				SetThreadPriority(GetCurrentThread(), old);
		}
	};

	// Thread entry that names the thread, sets its priority and runs the function, catching exceptions.
	// INFERRED signature, the thread priority (ebp+0x28) follows the by-value name.
	void run_in_background(const boost::function0<void>& threadfunc, std::string name, int priority)
	{
		try
		{
			set_thread_name(name.c_str());

			ThreadPrioritySetter set(priority);
			threadfunc();
		}
		catch (std::exception& ex)
		{
			StandardOut::singleton()->print(MESSAGE_ERROR, "Crashed via C++ exception in thread_function:", ex.what());
		}
	}
}

extern const char* defaultThreadName;

// Returns the current thread's name, or the default name if none was set.
const char* currentThreadName()
{
	boost::call_once(&RBX::boost_detail::init_foo, RBX::boost_detail::once_init_foo);
	std::string* name = RBX::boost_detail::foo->get();
	return name ? name->c_str() : defaultThreadName;
}

const char* defaultThreadName = "rbx_thread";

namespace RBX
{
	bool threadNamingEnabled;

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

	boost::function0<void> background_function(
	    const boost::function0<void>& threadfunc, const char* name, int priority); // INFERRED: 2008 takes a thread priority

	worker_thread::worker_thread(const boost::function0<enum work_result>& work_function, const char* name)
	    : _data(new data()), thread(background_function(boost::bind(&threadProc, _data, work_function), name, -1))
	{
	}

	// Asks the worker thread to stop and wakes it.
	worker_thread::~worker_thread()
	{
		boost::mutex::scoped_lock scoped_lock(_data->sync);
		_data->endRequest = true;
		_data->wakeCondition.notify_all();
	}

	// Asks the worker thread to stop and waits for it to finish.
	void worker_thread::join()
	{
		{
			boost::mutex::scoped_lock scoped_lock(_data->sync);
			_data->endRequest = true;
			_data->wakeCondition.notify_all();
		}

		thread.join();
	}

	void worker_thread::wake()
	{
		boost::mutex::scoped_lock scoped_lock(_data->sync);
		_data->wakeCondition.notify_all();
	}

	static bool keepRunning(bool endRequest)
	{
		if (endRequest)
			return false;
		return true;
	}

	// Runs the work function until told to end, sleeping when there is nothing more to do.
	void worker_thread::threadProc(
	    boost::shared_ptr<data> data, const boost::function0<enum work_result>& work_function)
	{
		while (true)
		{
			if (!keepRunning(data->endRequest))
				break;
			if (work_function() == more)
				continue;
			boost::mutex::scoped_lock scoped_lock(data->sync);
			data->wakeCondition.wait(scoped_lock);
		}
	}

	boost::function0<void> background_function(const boost::function0<void>& threadfunc, const char* name, int priority)
	{
		return boost::bind(&run_in_background, threadfunc, std::string(name), priority);
	}

	// Stores the thread name in thread-local storage and tells the debugger.
	void set_thread_name(const char* name)
	{
		std::string* value = new std::string(name);
		boost::call_once(&boost_detail::init_foo, boost_detail::once_init_foo);
		boost_detail::foo->reset(value);
		SetThreadName(GetCurrentThreadId(), name);
	}
}
