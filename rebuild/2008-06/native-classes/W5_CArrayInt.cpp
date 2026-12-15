// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/CommandBars
// W5: 0077bc00 CArray<int,int>::InsertAt (ICF with CArray<UINT,UINT> etc.); instantiated by a never-called function under the XTP unit flags.
#include <afxtempl.h>
void w5_carray_insert(CArray<int, int>& a) { a.InsertAt(1, 2, 3); }
