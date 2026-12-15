// Browser copy of native-classes/RakGetTime2008.cpp (RakNet::GetTimeNS 004d4db0, GetTime 004d4f30), non-Windows branch only.
// The 2008 body re-reads QueryPerformanceFrequency every 200th query (`++queryCount==200`); in the portable build that same
// condition re-runs gettimeofday(&initialTime), moving the time origin to "now" every 200 calls. The clock then jumps back
// to ~0 every few seconds, ReliabilityLayer::nextSendTime (set on the old origin) lies in the future, and RakNet stops
// sending for seconds. Here the origin is taken once. Remove when the native unit guards the re-read with _WIN32.
#include "GetTime.h"
#include <sys/time.h>
#include <unistd.h>

static bool initialized = false;
static timeval tp, initialTime;

RakNetTime RakNet::GetTime(void)
{
	return (RakNetTime)(GetTimeNS() / 1000);
}

RakNetTimeNS RakNet::GetTimeNS(void)
{
	if (!initialized)
	{
		gettimeofday(&initialTime, 0);
		initialized = true;
	}
	gettimeofday(&tp, 0);
	return (tp.tv_sec - initialTime.tv_sec) * (RakNetTimeNS)1000000 + (tp.tv_usec - initialTime.tv_usec);
}
