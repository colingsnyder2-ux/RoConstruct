// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// XTPEnumFontFamExProc with external linkage: the client's XTPDrawHelpers.obj references it, while XTP 11.2.2 source
// declares it static. Body from tools/libs/xtp-11.2.2/Source/Common/XTPDrawHelpers.cpp:1039.
#include <afxwin.h>

int CALLBACK XTPEnumFontFamExProc(ENUMLOGFONTEXA* pelf, NEWTEXTMETRICEXA* /*lpntm*/, int /*FontType*/, LPVOID pThis)
{
    LPCTSTR strFontName = (LPCTSTR)pThis;
    CString strFaceName = pelf->elfLogFont.lfFaceName;

    if (strFaceName.CompareNoCase(strFontName) == 0)
        return 0;

    return 1;
}
