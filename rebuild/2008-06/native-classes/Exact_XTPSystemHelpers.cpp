// native-profile: vendor
// Ownerless candidate: XTPSystemHelpers (verbatim upstream Xtreme Toolkit Pro 11.2.2 source build).
// Target 006e8c20: ?GetWorkArea@CXTPMultiMonitor@@QAE?AVCRect@@PBVCWnd@@@Z
//   = CXTPMultiMonitor::GetWorkArea(const CWnd* pWnd)
//   body: return GetWorkArea(pWnd->GetSafeHwnd());
// Evidence:
//   * Assembly 006e8c20 (47 B): reads [esp+4]=sret, [esp+8]=pWnd; pWnd==0 -> GetSafeHwnd() yields 0
//     (MFC inline: this==NULL ? NULL : m_hWnd; m_hWnd at CWnd+0x20); else pushes [pWnd+0x20]==m_hWnd;
//     tail-calls fn_006e8b50 with (sret, hWnd). fn_006e8b50 = CXTPMultiMonitor::GetWorkArea(HWND) which
//     does m_pfnMonitorFromWindow(hWnd, 0) (at offset +4 of CXTPMultiMonitor) then calls fn_006e8980
//     (GetWorkArea(XTP_HMONITOR), offset +4 = m_pfnMonitorFromWindow in the header, m_modUser32 at +0).
//   * Donor identity registry: ?GetWorkArea@CXTPMultiMonitor@@QAE?AVCRect@@PBVCWnd@@@Z -> 006e8c20,
//     identity-unlock-align, votes 1 (e.g. work/native-client/artifacts/identity*.json).
//   * Upstream source: tools/libs/xtp-11.2.2/Source/Common/XTPSystemHelpers.cpp, verbatim build of the
//     authentic vendor translation unit; no local code defines or externs anything.
// native-flags: /O2 /Ob1 /GS- /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Common
#include "Common/XTPSystemHelpers.cpp"
