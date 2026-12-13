// =============================================================================
// RunStateOwner.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/util/RunStateOwner.h
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Inactive candidate: fields follow recovered 00556b00 constructor.
#pragma once
#include "reflection/reflection.h"
#include "reflection/signal.h"
#include "util/Events.h"
#include "v8tree/Service.h"
#include <boost/thread/condition.hpp>
#include <boost/thread/mutex.hpp>
#include <boost/thread/thread.hpp>
#include <boost/scoped_ptr.hpp>
#include <boost/function.hpp>
#include <G3D/Stopwatch.h>
#include <deque>

namespace RBX
{
	extern const char sRunService[]; // 2008 RTTI names mangle the template arg as 3QBDB (const char[], .rdata), see ??_R0 Described<...>

	class DataModel;

	enum RunState
	{
		RS_NORMAL,
		RS_RUNNING,
		RS_PAUSED
	};

	class RunTransition
	{
	public:
		RunState oldState;
		RunState newState;

		RunTransition(RunState oldState, RunState newState)
			: oldState(oldState),
			  newState(newState)
		{
		}

		bool startEvent();
		bool resetEvent();
	};

	class Heartbeat
	{
	public:
		const float time;
		const float step;

		Heartbeat(float time, float step)
			: time(time),
			step(step)
		{
		}
	};

	class Stepped
	{
	public:
		const float time;
		const float step;

		Stepped(float time, float step)
			: time(time),
			step(step)
		{
		}
	};

	// INFERRED: __declspec(novtable), same evidence as IMetric (CRobloxWnd 0045c730 stores 0x54 once); only CRobloxWnd derives.
	class __declspec(novtable) IRunView
	{
	public:
		virtual void InvalidateRunView() = 0;
		virtual void AdjustThrottle(double) = 0;
	};

	class RunService : public DescribedCreatable<RunService, Instance, sRunService>,
					   public Service,
					   public Notifier<RunService, Heartbeat>,
					   public Notifier<RunService, Stepped>,
					   public Notifier<RunService, RunTransition>,
					   public Notifier<RunService, RunState>
	{
		friend class DataModel;
	private:
		RunState runState;
		double unknown0x1b8;
		float framePeriod;
		double unknown0x1c8, unknown0x1d0, unknown0x1d8, unknown0x1e0;
		G3D::Stopwatch stopwatch;
		boost::mutex runMutex;
		bool stopRequested;                                      // +0x248
		boost::condition runViewsDoneCondition;                  // +0x24c
		boost::condition stateChangedCondition;                  // +0x264
		// stop 00554460 joins it (boost::thread::join 005a6850), start 00556520 stores it, RunService() 00556b00 zeroes it
		boost::scoped_ptr<boost::thread> runThread;              // +0x27c
		boost::mutex viewMutex;                                  // +0x280
		std::map<IRunView*, bool> views;                         // +0x288
		int invalidRunViewCount;                                 // +0x2a8
		boost::mutex unknownMutex0x2ac;                          // +0x2ac
		// Original enqueue and drain paths store zero-argument callables; return type remains inferred.
		std::deque<boost::function<void()> > unknownQueue0x2b4;
	public:
		bool runDisabled;
		static Reflection::SignalDesc<RunService, void(float, float)> event_Stepped;
	private:
		void start();
	public:
		RunService();
		virtual ~RunService();
		void setRunState(RunState newState);
		void enqueueTask(boost::function<void()> task); // 00555900; name provisional.
		void drainTasks(); // 005559a0; name provisional.
		void stop(); // 00554460

		void run()
		{
			if (!runDisabled && (runState == RS_NORMAL || runState == RS_PAUSED) && runState != RS_RUNNING)
				setRunState(RS_RUNNING);
		}

		void pause()
		{
			if (runState == RS_RUNNING)
				setRunState(RS_PAUSED);
		}

		void reset()
		{
			if (runState != RS_NORMAL)
				setRunState(RS_NORMAL);
		}

		void endRunThread(bool join);
		void raiseHeartbeat(float time, float step);
		void raiseStepped(float time, float step);
		RunState getRunState() const { return runState; }
		double gameTime() const { return unknown0x1b8; }
		double frameRate() const { return stopwatch.smoothFPS(); }
		double dutyCycle() const { return (unknown0x1d8 + unknown0x1d0 + unknown0x1c8) * (1.0 / framePeriod); }
		// INFERRED: 005a0090/005a00b0/005a00d0 are the RunService CPU-percent callbacks bound by the
		// WorkspaceStatsItem constructor 005a5c90 ("Physics CPU %" / "Render CPU %" / "Ui CPU %"; see
		// work/big-mining-2008-20261020/workspace-stats-native-constructor-contract.json). Each is a
		// __thiscall getter reading framePeriod (+0x1c0) and one accumulated-time double (+0x1c8/+0x1d0/
		// +0x1d8), computing (1.0 / framePeriod) * time * 100.0 -- the same formula as dutyCycle().
		double getPhysicsCpuPercent() const; // 005a0090
		double getRenderCpuPercent() const;  // 005a00b0
		double getUiCpuPercent() const;      // 005a00d0
		bool isEditState() const;
		bool isRunState() const;
		bool isPauseState() const;
		void setPeriod(float);
		float getPeriod();
		void addRunView(IRunView*);
		void removeRunView(IRunView*);
		void invalidateRunViews();
		void runViewValid(IRunView*);
		virtual void onAncestorChanged(const AncestorChanged& event);
		// INFERRED: name is a placeholder (identity tier). Body byte-proved: unconditionally set stopRequested
		// (+0x248) and stateChangedCondition.notify_all() (+0x264). Same stop word and condition notify as the
		// guarded 00554440 sibling; caller 0057b800 (DataModel swaps this->runService shared_ptr +0x20c/+0x210)
		// stops the old RunService with it.
		void requestStop();                       // 00554330
	private:
		void runProc(boost::shared_ptr<DataModel> dataModel);
		void sub_00554880(boost::shared_ptr<DataModel> dataModel); // INFERRED: 00554880 placeholder; runProc body measured byte-exact (437 B) with these three callee decls
		bool sub_00554ed0();                                       // INFERRED: 00554ed0 placeholder (same note); returns bool in the exe (native RunServiceSubs.cpp: ?..AAE_NXZ), runProc ignores it
		void sub_00554e10(double throttle);                        // INFERRED: 00554e10 placeholder (same note)
	public:
		void sub_005550a0(double throttle);   // INFERRED: 005550a0, placeholder name (identity tier), body byte-proved (Inferred_005550a0.cpp)
	public:
		void sub_00554460();   // INFERRED: 00554460, placeholder name (identity tier), body byte-proved (Inferred_00554460.cpp)
	};
}
