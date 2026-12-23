// =============================================================================
// RunServiceSubs.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/RunServiceSubs.cpp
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
#include "v8datamodel/DataModel.h"
#include "AppUnit5F0_2008/RealTime2008.h"
#include <boost/thread/xtime.hpp>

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
