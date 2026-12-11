// native-flags: /O2 /GS- /MD /fp:fast
// Ownerless investigation ownerless:005faa90 (second candidate, 00554330).
// Real owner recovered from the call chain and byte offsets:
//   - Caller 0057b800 loads esi = the object stored in this+0x20c (a boost::shared_ptr<RunService>; its
//     shared_count at +0x210 is move-assigned just before) and does `mov ecx, esi; call 00554330`, then calls
//     00554460 (native RunService::stop, reads workspace +0x27c) on the same esi.
//   - Sibling 00554440 (unit RBX::RunService) is the same shape with a guard:
//     cmp dword ptr [ecx+0x104], 0 / jne / mov byte ptr [ecx+0x248], 1 / add ecx, 0x264 / call 005f1d30 / ret 4.
//   - 00554330 is the unconditional no-argument form: byte[ecx+0x248] = 1; add ecx,0x264; jmp 005f1d30 (tail call).
//   - fn_005f1d30 is boost::detail::condition_impl::notify_all (boost 1.34 condition.cpp: WaitForSingleObject(m_mutex
//     +0x8); if m_waiting != 0 { if m_blocked == 0 { ReleaseMutex; return; } m_waiting += (signals = m_blocked);
//     m_blocked = 0; } else { WaitForSingleObject(m_gate +0x0); if (m_blocked > m_gone) { ... signals = m_waiting =
//     m_blocked; m_blocked = 0; } else ReleaseSemaphore(m_gate,1,0); } ReleaseMutex(m_mutex); if (signals)
//     ReleaseSemaphore(m_queue +4). A boost::condition is 0x18 bytes (m_gate/m_queue/m_mutex/m_gone/m_blocked/m_waiting).
//   - The RunService ctor 00556b00 zeroes byte +0x248, initializes conditions at +0x24c and +0x264, and zeroes
//     the workspace pointer at +0x27c; AppUnit54C_2008RunService.cpp implements the guarded sibling 00554440 as
//     onAncestorChanged (stopRequested + stateChangedCondition.notify_all).
//   - 00554330 therefore: stopRequested(+0x248) = true; stateChangedCondition(+0x264).notify_all().
// The mined Emscripten-ish Tail/dirty-owner stand-in is not used. Method name is an INFERRED placeholder
// (identity tier); only the body is byte-proved.
#include "util/RunStateOwner.h"

namespace RBX
{
	// 00554330
	void RunService::requestStop()
	{
		stopRequested = true;
		stateChangedCondition.notify_all();
	}
}
