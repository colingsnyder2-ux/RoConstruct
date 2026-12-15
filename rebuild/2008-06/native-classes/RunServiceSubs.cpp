// native-flags: /I{headers}/_scratch_runsvc /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// RunService per-frame helpers called by runProc 00555190 (names are placeholders; see AppUnit54C_2008RunService.cpp).
#include "util/RunStateOwner.h"
#include "v8datamodel/DataModel.h"
#include "AppUnit5F0_2008/RealTime2008.h"
#include <boost/thread/xtime.hpp>

namespace RBX
{
	// 00554880: locked DataModel::step(framePeriod); +0x1c8 (physics time) = elapsed real time.
	void RunService::sub_00554880(boost::shared_ptr<DataModel> dataModel)
	{
		double start = getRealTime();
		{
			DataModel::Lock lock(dataModel);
			dataModel->step(framePeriod);
			unknown0x1c8 = getRealTime() - start;
		}
	}

	// 00554ed0: wait up to one second for the run views to finish invalidating; +0x1d0 = elapsed time.
	bool RunService::sub_00554ed0()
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

	// 00554e10: sleep on stateChangedCondition (+0x264) for throttle seconds (clamped to >= 0), 1e9 scale on nsec only.
	void RunService::sub_00554e10(double throttle)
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
