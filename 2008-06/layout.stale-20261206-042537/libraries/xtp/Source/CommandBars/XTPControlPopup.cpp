// native-flags: /O2 /Ob1 /GS- /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Common
// native-profile: vendor
// Target 006a8000: ?OnRemoved@CXTPControlComboBox@@MAEXXZ = ShowHideEditControl(); CXTPControlPopup::OnRemoved();
// (006a7f90 is ShowHideEditControl, 006aaf80 the popup base). Verbatim upstream Xtreme Toolkit Pro 11.2.2 translation unit:
// tools/libs/xtp-11.2.2/Source/CommandBars/XTPControlComboBox.cpp, same prelude as Exact_XTPSystemHelpers.cpp.
#include "CommandBars/XTPControlComboBox.cpp"
