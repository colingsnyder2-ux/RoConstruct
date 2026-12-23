// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/property.h"
#include "reflection/type.h"
#include <windows.h>
#include <boost/thread/once.hpp>
#include <boost/thread/tss.hpp>
#include "util/boost.hpp"
#include <boost/bind.hpp>

namespace RBX
{
	namespace Reflection
	{
		void PropertyDescriptor::read(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			readValue(instance, element, binder);
		}

		void SignatureDescriptor::addArgument(const Name& name, const Type& type, const Value& defaultValue)
		{
			Item item = {&name, &type, defaultValue};
			arguments.push_back(item);
		}
	}

	namespace boost_detail
	{
		extern boost::thread_specific_ptr<std::string>* foo; // 00975c90 (ThreadNameStorage.cpp)
		extern boost::once_flag once_init_foo;               // 00975c94
		void init_foo();                                     // 00596d50
	}

	void SetThreadName(DWORD dwThreadID, LPCSTR szThreadName); // 00595a80 (same unit, out of line)

	// INFERRED: the 2008 background_function 00597110 takes a thread priority (it binds run_in_background 00596ea0 with
	boost::function0<void> background_function(
	    const boost::function0<void>& threadfunc, const char* name, int priority);

	// 00596ea0 (ThreadPrioritySetter.cpp): INFERRED 2008 signature with the thread priority after the by-value name.
	void run_in_background(const boost::function0<void>& threadfunc, std::string name, int priority);

	worker_thread::worker_thread(const boost::function0<enum work_result>& work_function, const char* name)
	    : _data(new data()),
	      thread(background_function(boost::bind(&threadProc, _data, work_function), name, -1))
	{
	}

	worker_thread::~worker_thread()
	{
		boost::mutex::scoped_lock scoped_lock(_data->sync);
		_data->endRequest = true;
		_data->wakeCondition.notify_all();
	}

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

	void worker_thread::threadProc(
	    boost::shared_ptr<data> data, const boost::function0<enum work_result>& work_function)
	{
		while (!data->endRequest)
		{
			if (work_function() != more)
			{
				boost::mutex::scoped_lock scoped_lock(data->sync);
				data->wakeCondition.wait(scoped_lock);
			}
		}
	}

	boost::function0<void> background_function(const boost::function0<void>& threadfunc, const char* name, int priority)
	{
		return boost::bind(&run_in_background, threadfunc, std::string(name), priority);
	}

	void set_thread_name(const char* name)
	{
		std::string* value = new std::string(name);
		boost::call_once(&boost_detail::init_foo, boost_detail::once_init_foo);
		boost_detail::foo->reset(value);
		SetThreadName(GetCurrentThreadId(), name);
	}
}
