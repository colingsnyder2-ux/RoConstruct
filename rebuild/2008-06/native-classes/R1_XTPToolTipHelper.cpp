// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Common /D_WIN32_WINNT=0x0400 /DWINVER=0x0400 /D_WIN32_IE=0x0400
// R1 STOPGAP: 0070c410 CXTPToolTipContext::FilterToolTipMessageHelper via the server-exact unit (_mbscmp prelude + verbatim upstream Common/XTPToolTipContext.cpp).
#include <mbstring.h>
#undef _tcscmp
#define _tcscmp(a,b) _mbscmp(reinterpret_cast<const unsigned char*>(a),reinterpret_cast<const unsigned char*>(b))
#include <windows.h>
#undef WM_KEYLAST
#define WM_KEYLAST 0x0108   // INFERRED: target compares message <= 0x108 (pre-WM_UNICHAR SDK value)
#include "Common/XTPToolTipContext.cpp"
