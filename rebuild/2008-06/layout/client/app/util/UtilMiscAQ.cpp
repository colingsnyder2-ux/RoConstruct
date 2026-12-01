// =============================================================================
// RunStateOwner__RunService.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/RunStateOwner__RunService.cpp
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

#include "util/RunStateOwner.h"
#include "util/StandardOut.h"
#include <exception>

namespace RBX
{
RunService::RunService()
	: framePeriod(1.0f / 30.0f), runState(RS_NORMAL),
      unknown0x1b8(0.0), unknown0x1c8(0.0), unknown0x1d0(0.0),
      unknown0x1d8(0.0), unknown0x1e0(0.0), invalidRunViewCount(0), stopRequested(false) {
	setName("Run Service");
	stopwatch.tick();
}

RunService::~RunService() {
	stopwatch.tock();
}

void RunService::enqueueTask(boost::function<void()> task) {
	boost::mutex::scoped_lock lock(unknownMutex0x2ac);
	unknownQueue0x2b4.push_back(task);
}

void RunService::drainTasks() {
	while (true) {
		boost::function<void()> item;
		{
			boost::mutex::scoped_lock lock(unknownMutex0x2ac);
			if (unknownQueue0x2b4.empty()) return;
			item = unknownQueue0x2b4.front();
			unknownQueue0x2b4.pop_front();
		}
		try {
			item();
		} catch (std::exception& e) {
			StandardOut::singleton()->print(MESSAGE_ERROR, "%s", e.what());
		}
	}
}

void RunService::onAncestorChanged(const AncestorChanged&) {
	if (!getParent()) {
		stopRequested = true;
		stateChangedCondition.notify_all();
	}
}

void RunService::setRunState(RunState next) {
	if (next == RS_RUNNING) {
		if (runState != RS_NORMAL && runState != RS_PAUSED) return;
	} else if (next == RS_PAUSED) {
		if (runState != RS_RUNNING) return;
	} else if (next == RS_NORMAL) {
		unknown0x1b8 = 0.0;
	}
	RunState old = runState;
	if (old != next) {
		runState = next;
		Notifier<RunService, RunState>::raise(next);
		Notifier<RunService, RunTransition>::raise(RunTransition(old, next));
	}
}
}

void RBX::RunService::addRunView(IRunView* view) {
	boost::mutex::scoped_lock lock(viewMutex);
	views[view] = true;
}

void RBX::RunService::invalidateRunViews() {
	boost::mutex::scoped_lock guard(viewMutex);
	if (invalidRunViewCount != 0) return;
	invalidRunViewCount = views.size();
	if (invalidRunViewCount > 0) {
		for (std::map<IRunView*, bool>::iterator it = views.begin(); it != views.end(); ++it) {
			it->first->InvalidateRunView();
			it->second = false;
		}
		runViewsDoneCondition.notify_all();
	}
}

template class std::map<RBX::IRunView *,bool,std::less<RBX::IRunView *>,std::allocator<std::pair<RBX::IRunView * const,bool> > >;

namespace RBX
{
void RunService::runViewValid(IRunView* view)
{
	boost::mutex::scoped_lock lock(viewMutex);
	if (invalidRunViewCount == 0)
		return;
	std::map<IRunView*, bool>::iterator it = views.find(view);
	if (it != views.end() && !it->second)
	{
		--invalidRunViewCount;
		it->second = true;
	}
	if (invalidRunViewCount == 0)
		runViewsDoneCondition.notify_all();
}
}

namespace RBX
{
void RunService::removeRunView(RBX::IRunView* view)
{
	boost::mutex::scoped_lock lock(viewMutex);
	runViewValid(view);
	views.erase(view);
}
}
