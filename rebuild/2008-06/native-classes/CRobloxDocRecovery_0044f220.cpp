// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/mfc-noinline-pcxstr-strlen /I{headers}/variants/mfc-noinline-pcxstr-len /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string
// INFERRED: 0044f220 is the ATL inline operator+(PCXSTR, const CStringT&) instantiated for MFC DLL CString (mfc90 imports).
#include <afxwin.h>

CString __cdecl sub_0044f220(const char* psz, const CString& str)
{
	return psz + str;
}
