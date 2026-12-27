// TimerService.cpp
// Runs callbacks after a delay, checked on each heartbeat.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/TimerService.h"
#include "humanoid/Humanoid2008.h"
#include "reflection/reflection.inl"
#include "v8datamodel/SpawnLocation.h"

namespace RBX
{
	char sTimerService[] = "Timer"; // 00953654: the 2008 class name is "Timer" (doDeclare 0048a250)

	TimerService::TimerService() {}

	// Queues a callback, keeping the list ordered by due time.
	void TimerService::delay(boost::function0<void> func, double seconds)
	{
		Item item;
		item.time = G3D::System::getLocalTime() + seconds;
		item.func = func;

		// 005d6e10 walks forward and inserts before the first later item, else appends.
		for (std::list<Item>::iterator iter = items.begin(); iter != items.end(); ++iter)
		{
			if (iter->time > item.time)
			{
				items.insert(iter, item);
				goto done; // one shared exit: a plain return duplicates the Item destructor
			}
		}

		items.push_back(item);
	done:;
	}

	// Runs every callback whose time has arrived.
	void TimerService::onEvent(const RunService* source, Heartbeat event)
	{
		double time = G3D::System::getLocalTime();

		while (items.size() > 0)
		{
			Item& item = items.front();

			if (time >= item.time)
			{
				try
				{
					item.func();
				}
				catch (std::exception& e)
				{
					StandardOut::singleton()->print(MESSAGE_WARNING, e);
				}

				items.pop_front();
			}
			else
			{
				break;
			}
		}
	}

	// Moves the heartbeat connection to the new service provider.
	void TimerService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		Notifier<RunService, Heartbeat>::disconnect(runService, this);
		runService = shared_from(ServiceProvider::create<RunService>(newProvider));
		Notifier<RunService, Heartbeat>::connect(runService, this);
	}
}
