// =============================================================================
// RunServiceMethods.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/RunServiceMethods.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/RunStateOwner.h"
#include "util/StandardOut.h"
#include <exception>
#include "v8datamodel/DataModel.h"
#include "AppUnit5F0_2008/RealTime2008.h"
#include <algorithm>
#include <boost/thread/xtime.hpp>

namespace RBX
{
	boost::function0<void> background_function(const boost::function0<void>& threadfunc, const char* name, int priority);

	void RunService::start()
	{
		boost::shared_ptr<DataModel> dataModel = shared_from(dynamic_cast<DataModel*>(getParent()));
		runThread.reset(new boost::thread(background_function(boost::bind(&RunService::runProc, shared_from(this), dataModel), "rbx_runProc", -1)));
	}

	RunService::RunService()
		: framePeriod(1.0f / 30.0f),
		runState(RS_NORMAL),
		unknown0x1b8(0.0),
		unknown0x1c8(0.0),
		unknown0x1d0(0.0),
		unknown0x1d8(0.0),
		unknown0x1e0(0.0),
		invalidRunViewCount(0),
		stopRequested(false)
	{
		setName("Run Service");
		stopwatch.tick();
	}

	RunService::~RunService()
	{
		stopwatch.tock();
	}

	void RunService::enqueueTask(boost::function<void()> task)
	{
		boost::mutex::scoped_lock lock(unknownMutex0x2ac);
		unknownQueue0x2b4.push_back(task);
	}

	void RunService::drainTasks()
	{
		while (true)
		{
			boost::function<void()> item;
			{
				boost::mutex::scoped_lock lock(unknownMutex0x2ac);
				if (unknownQueue0x2b4.empty())
					return;
				item = unknownQueue0x2b4.front();
				unknownQueue0x2b4.pop_front();
			}
			try
			{
				item();
			}
			catch (std::exception& e)
			{
				StandardOut::singleton()->print(MESSAGE_ERROR, "%s", e.what());
			}
		}
	}
	void RunService::onAncestorChanged(const AncestorChanged&)
	{
		if (!getParent())
		{
			stopRequested = true;
			stateChangedCondition.notify_all();
		}
	}

	void RunService::setRunState(RunState next)
	{
		if (next == RS_RUNNING)
		{
			if (runState != RS_NORMAL && runState != RS_PAUSED)
				return;
		}
		else if (next == RS_PAUSED)
		{
			if (runState != RS_RUNNING)
				return;
		}
		else if (next == RS_NORMAL)
		{
			unknown0x1b8 = 0.0;
		}
		RunState old = runState;
		if (old != next)
		{
			runState = next;
			Notifier<RunService, RunState>::raise(next);
			Notifier<RunService, RunTransition>::raise(RunTransition(old, next));
		}
	}

	void RunService::invalidateRunViews()
	{
		boost::mutex::scoped_lock guard(viewMutex);
		if (invalidRunViewCount != 0)
			return;
		invalidRunViewCount = views.size();
		if (invalidRunViewCount > 0)
		{
			for (std::map<IRunView*, bool>::iterator it = views.begin(); it != views.end(); ++it)
			{
				it->first->InvalidateRunView();
				it->second = false;
			}
			runViewsDoneCondition.notify_all();
		}
	}

	void RunService::runViewValid(IRunView* view)
	{
		boost::mutex::scoped_lock guard(viewMutex);
		if (invalidRunViewCount == 0)
			return;
		std::map<IRunView*, bool>::iterator it = views.find(view);
		if (it != views.end())
		{
			if (!(*it).second)
			{
				--invalidRunViewCount;
				it->second = true;
			}
		}
		if (invalidRunViewCount == 0)
			runViewsDoneCondition.notify_all();
	}

	void RunService::addRunView(IRunView* view)
	{
		boost::mutex::scoped_lock guard(viewMutex);
		views[view] = true;
	}

	void RunService::removeRunView(IRunView* view)
	{
		boost::mutex::scoped_lock guard(viewMutex);
		runViewValid(view);
		views.erase(view);
	}
}

#if 1 // was NATIVE_RUNSERVICE_LAYOUT_PENDING; header now declares callees
// boost::thread::join 005a6850; start 00556520 stores it there) in place of the INFERRED `Workspace* workspace`, and
namespace RBX
{
	extern bool throttleAt30Fps; // 00946790 (defined with the DebugSettings rows)

	void RunService::runProc(boost::shared_ptr<DataModel> dataModel)
	{
		double throttle = 0.0;
		double desiredTime = getRealTime();
		while (true)
		{
			if (throttleAt30Fps)
				desiredTime = std::max(desiredTime, getRealTime() - framePeriod) + framePeriod;
			else
				desiredTime = getRealTime();
			if (stopRequested)
				return;
			stepDataModel(dataModel);
			if (stopRequested)
				return;
			waitForRunViews();
			if (stopRequested)
				return;
			throttle = (desiredTime - getRealTime() + throttle) * 0.5;
			adjustThrottle(throttle);
			if (throttle > 0.0)
				sleepFor(throttle);
			if (stopRequested)
				return;
			stopwatch.tock();
			stopwatch.tick();
			unknown0x1d8 = unknown0x1e0;
			unknown0x1e0 = 0.0;
		}
	}
}
#endif

#ifdef RUNSERVICE_HEADER_DECLARES_STEP_RAISES
namespace RBX
{
	void RunService::raiseHeartbeat(float step)
	{
		drainTasks();
		Notifier<RunService, Heartbeat>::raise(Heartbeat(gameTime(), step));
		event_Heartbeat.fire(this, step);
	}

	void RunService::raiseStepped(float step)
	{
		float time = static_cast<float>(unknown0x1b8 += step);
		Notifier<RunService, Stepped>::raise(Stepped(time, step));
		event_Stepped.fire(this, time, step);
	}
}
#endif

namespace RBX
{
	// 005550a0: RunService::adjustThrottle (INFERRED name, no original symbol).
	void RunService::adjustThrottle(double throttle)
	{
		boost::mutex::scoped_lock lock(viewMutex);
		for (std::map<IRunView*, bool>::iterator it = views.begin(); it != views.end(); ++it)
			it->first->AdjustThrottle(throttle);
	}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Listener<RBX::RunService,
    RBX::Heartbeat> *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Listener<RBX::RunService,
    RBX::RunTransition> *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Listener<RBX::RunService,
    RBX::Stepped> *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Listener<RBX::RunService,
    enum RBX::RunState> *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<boost::function<void(void),
    std::allocator<void> > > >;
template class std::_Deque_const_iterator<boost::function<void(void),std::allocator<void> >,
    std::allocator<boost::function<void(void),std::allocator<void> > >,1>;
template class std::_Deque_iterator<boost::function<void(void),std::allocator<void> >,
    std::allocator<boost::function<void(void),std::allocator<void> > >,1>;
template class std::_Tmap_traits<RBX::IRunView *,bool,std::less<RBX::IRunView *>,
    std::allocator<std::pair<RBX::IRunView * const,bool> >,0>;
template class std::_Tree<std::_Tmap_traits<RBX::IRunView *,bool,std::less<RBX::IRunView *>,
    std::allocator<std::pair<RBX::IRunView * const,bool> >,0> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::IRunView *,bool,
    std::less<RBX::IRunView *>,std::allocator<std::pair<RBX::IRunView * const,bool> >,0> >::_Node *>;
template class std::vector<RBX::Listener<RBX::RunService,RBX::Heartbeat> *,
    std::allocator<RBX::Listener<RBX::RunService,RBX::Heartbeat> *> >;
template class std::vector<RBX::Listener<RBX::RunService,RBX::RunTransition> *,
    std::allocator<RBX::Listener<RBX::RunService,RBX::RunTransition> *> >;
template class std::vector<RBX::Listener<RBX::RunService,RBX::Stepped> *,
    std::allocator<RBX::Listener<RBX::RunService,RBX::Stepped> *> >;
template class std::vector<RBX::Listener<RBX::RunService,enum RBX::RunState> *,
    std::allocator<RBX::Listener<RBX::RunService,enum RBX::RunState> *> >;

template void RBX::Notifier<RBX::RunService, RBX::Heartbeat>::raise(RBX::Heartbeat) const;
template void RBX::Notifier<RBX::RunService, RBX::Stepped>::raise(RBX::Stepped) const;
template class boost::function<void(void),std::allocator<void> >;
template class boost::scoped_ptr<boost::thread>;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::IRunView * const,bool> > >;
template class std::allocator<std::pair<RBX::IRunView * const,bool> >;

namespace RBX
{
	void RunService::raiseHeartbeat(float step)
	{
		drainTasks();
		Notifier<RunService, Heartbeat>::raise(Heartbeat(gameTime(), step));
		event_Heartbeat.fire(this, step);
	}
}

namespace RBX
{
	void RunService::stepDataModel(boost::shared_ptr<DataModel> dataModel)
	{
		double start = getRealTime();
		{
			DataModel::Lock lock(dataModel);
			dataModel->step(framePeriod);
			unknown0x1c8 = getRealTime() - start;
		}
	}

	bool RunService::waitForRunViews()
	{
		double start = getRealTime();
		boost::xtime xt;
		boost::xtime_get(&xt, 1);
		xt.sec += 1;
		bool result = false;
		{
			boost::mutex::scoped_lock lock(runMutex);
			if (invalidRunViewCount == 0 || runViewsDoneCondition.timed_wait(lock, xt))
				result = true;
			unknown0x1d0 = getRealTime() - start;
		}
		return result;
	}

	void RunService::sleepFor(double throttle)
	{
		double zero = 0.0;
		const double& t = (zero > throttle) ? zero : throttle;
		throttle = t;
		boost::xtime xt;
		boost::xtime_get(&xt, 1);
		xt.nsec += (int)(throttle * 1000000000.0); // INFERRED: scale from the 00554e10 asm
		boost::mutex::scoped_lock lock(runMutex);
		stateChangedCondition.timed_wait(lock, xt);
	}
}
