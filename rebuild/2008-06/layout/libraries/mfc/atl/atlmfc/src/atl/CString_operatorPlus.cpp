// CString_operatorPlus.cpp
// Part of ATL and MFC.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

// INFERRED: 0044f220 is the ATL inline operator+(PCXSTR, const CStringT&) instantiated for MFC DLL CString (mfc90 imports).
#include <afxwin.h>

CString __cdecl sub_0044f220(const char* psz, const CString& str)
{
	return psz + str;
}
