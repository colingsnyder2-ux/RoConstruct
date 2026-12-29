// RunStateOwner.cpp
// RunService: the simulation thread, run/pause state, heartbeat and view synchronization.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/RunStateOwner.h"
#include "v8datamodel/DataModel.h"
#include "util/RealTime.h"
#include "GlobalSettingsValues.h"
#include "reflection/signal.inl"
#include <boost/thread/xtime.hpp>

namespace RBX
{
	extern const char sRunService[] = "RunService";

	boost::function0<void> background_function(
	    const boost::function0<void>& threadfunc, const char* name, int priority);

	// Starts the run thread for the data model.
	void RunService::start()
	{
		boost::shared_ptr<DataModel> dataModel = shared_from(dynamic_cast<DataModel*>(getParent()));
		runThread.reset(new boost::thread(
		    background_function(boost::bind(&RunService::runProc, shared_from(this), dataModel), "rbx_runProc", -1)));
	}

	RunService::RunService()
	    : framePeriod(1.0f / 30.0f),
	      runState(RS_NORMAL),
	      elapsedGameTime(0.0),
	      physicsTime(0.0),
	      renderTime(0.0),
	      uiTime(0.0),
	      pendingUiTime(0.0),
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
		boost::mutex::scoped_lock lock(taskMutex);
		tasks.push_back(task);
	}

	// Runs queued tasks until the queue is empty.
	void RunService::drainTasks()
	{
		while (true)
		{
			boost::function<void()> item;
			{
				boost::mutex::scoped_lock lock(taskMutex);
				if (tasks.empty())
					return;
				item = tasks.front();
				tasks.pop_front();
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

	// Asks the run thread to stop when the service leaves the tree.
	void RunService::onAncestorChanged(const AncestorChanged&)
	{
		if (!getParent())
		{
			stopRequested = true;
			stateChangedCondition.notify_all();
		}
	}

	// Changes run state, allowing only valid transitions.
	__declspec(noinline) void RunService::setRunState(RunState next)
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
			elapsedGameTime = 0.0;
		}
		RunState old = runState;
		if (old != next)
		{
			runState = next;
			Notifier<RunService, RunState>::raise(next);
			Notifier<RunService, RunTransition>::raise(RunTransition(old, next));
		}
	}

	// Marks all views as needing a redraw.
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

	// Records that a view has redrawn and wakes the run thread when all have.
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

	// Counts the view as done, then forgets it.
	void RunService::removeRunView(IRunView* view)
	{
		boost::mutex::scoped_lock guard(viewMutex);
		runViewValid(view);
		views.erase(view);
	}

	// Run thread loop: steps the data model, raises events and paces to the frame rate.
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
			uiTime = pendingUiTime;
			pendingUiTime = 0.0;
		}
	}

	// RunService::adjustThrottle (INFERRED name, no original symbol).
	void RunService::adjustThrottle(double throttle)
	{
		boost::mutex::scoped_lock lock(viewMutex);
		for (std::map<IRunView*, bool>::iterator it = views.begin(); it != views.end(); ++it)
			it->first->AdjustThrottle(throttle);
	}

	// Runs queued tasks and raises Heartbeat.
	void RunService::raiseHeartbeat(float step)
	{
		drainTasks();
		Notifier<RunService, Heartbeat>::raise(Heartbeat(gameTime(), step));
		event_Heartbeat.fire(this, step);
	}

	// Steps the data model under its lock and times the physics.
	void RunService::stepDataModel(boost::shared_ptr<DataModel> dataModel)
	{
		double start = getRealTime();
		DataModel::Lock lock(dataModel);
		dataModel->step(framePeriod);
		physicsTime = getRealTime() - start;
	}

	// Waits up to a second for all views to redraw.
	bool RunService::waitForRunViews()
	{
		double start = getRealTime();
		boost::xtime xt;
		boost::xtime_get(&xt, 1);
		xt.sec += 1;
		bool result = false;
		boost::mutex::scoped_lock lock(runMutex);
		if (invalidRunViewCount == 0 || runViewsDoneCondition.timed_wait(lock, xt))
			result = true;
		renderTime = getRealTime() - start;
		return result;
	}

	// Sleeps for the throttle time, or until the run state changes.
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

	double RunService::getPhysicsCpuPercent() const
	{
		return (1.0 / framePeriod) * physicsTime * 100.0;
	}

	double RunService::getRenderCpuPercent() const
	{
		return (1.0 / framePeriod) * renderTime * 100.0;
	}

	double RunService::getUiCpuPercent() const
	{
		return (1.0 / framePeriod) * uiTime * 100.0;
	}

	// Advances game time and raises Stepped.
	void RunService::raiseStepped(float step)
	{
		float time = static_cast<float>(elapsedGameTime += step);
		Notifier<RunService, Stepped>::raise(Stepped(time, step));
		event_Stepped.fire(this, time, step);
	}

	void RunService::requestStop()
	{
		stopRequested = true;
		stateChangedCondition.notify_all();
	}

	void RunService::stop()
	{
		if (runThread)
			runThread->join();
	}

	static Reflection::BoundFuncDesc<RunService, void(), 0> func_Run(
	    &RunService::run, "Run", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<RunService, void(), 0> func_Pause(
	    &RunService::pause, "Pause", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<RunService, void(), 0> func_Reset(
	    &RunService::reset, "Reset", Reflection::FunctionDescriptor::AnyCaller);
	// INFERRED: 0x7f2830 is the RunStateOwner.cpp initializer of the single exported RunService::event_Heartbeat
	// (object 00973b40, ctor 00556960,
	Reflection::SignalDesc<RunService, void(float)> RunService::event_Heartbeat("Heartbeat", "interval");
	Reflection::SignalDesc<RunService, void(float, float)> RunService::event_Stepped("Stepped", "time", "step");
}

// INFERRED: VS2008 rejects an explicit ctor instantiation (C2770); this unreferenced helper instantiates it implicitly.

#include "util/IRenderable.h"
#include "v8world/SpatialHash.h"

void RBX::SpatialHash::doStats() const {}

namespace RBX
{
	// Asserts the object was removed from its bucket before destruction.
	IRenderable::~IRenderable()
	{
		RBXASSERT(index2d == -1);
		RBXASSERT(index3d == -1);
		RBXASSERT(bucket == NULL);
	}

	void IRenderable::shouldRenderSetDirty()
	{
		if (bucket)
			bucket->recomputeShouldRender(this);
	}

	IRenderableBucket::~IRenderableBucket()
	{
		RBXASSERT(renderable2ds.empty());
		RBXASSERT(renderable3ds.empty());
	}

	// Attaches the object to this bucket and files it in the draw lists.
	void IRenderableBucket::onAdded(IRenderable* iR)
	{
		RBXASSERT(iR->index2d == -1);
		RBXASSERT(iR->index3d == -1);
		RBXASSERT(iR->bucket == NULL);

		iR->bucket = this;
		recomputeShouldRender(iR);
	}

	// Removes the object from the draw lists and detaches it from the bucket.
	void IRenderableBucket::onRemoving(IRenderable* iR)
	{
		RBXASSERT(iR->bucket == this);

		if (iR->index2d >= 0)
			renderable2ds.fastRemove(iR);

		if (iR->index3d >= 0)
			renderable3ds.fastRemove(iR);

		iR->bucket = NULL;

		RBXASSERT(iR->index2d == -1);
		RBXASSERT(iR->index3d == -1);
	}

	// Adds or removes the object from the 2D and 3D lists to match what it wants drawn.
	void IRenderableBucket::recomputeShouldRender(IRenderable* iR)
	{
		RBXASSERT(iR->bucket == this);

		if (iR->shouldRender2d())
		{
			if (iR->index2d < 0)
				renderable2ds.fastAppend(iR);
		}
		else if (iR->index2d >= 0)
		{
			renderable2ds.fastRemove(iR);
		}

		if (iR->shouldRender3dAdorn())
		{
			if (iR->index3d < 0)
				renderable3ds.fastAppend(iR);
		}
		else if (iR->index3d >= 0)
		{
			renderable3ds.fastRemove(iR);
		}
	}

	void IRenderableBucket::render2dItems(Adorn* adorn)
	{
		for (int i = 0; i < renderable2ds.size(); ++i)
			renderable2ds[i]->render2d(adorn);
	}

	void IRenderableBucket::render3dAdornItems(Adorn* adorn)
	{
		for (int i = 0; i < renderable3ds.size(); ++i)
			renderable3ds[i]->render3dAdorn(adorn);
	}
}
