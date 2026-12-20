// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /D_AFXDLL /D_DLL /I{headers}/variants/std-noinline-string
// 0055dee0 hand-written: ATL::CPathT<CStringT<char,StrTraitATL<char,ChTraitsCRT<char>>>>::AddBackslash as its own unit (flags/includes of ContentProviderAssetFolder2008.cpp)
#include <atlbase.h>
#include <atlpath.h>
#include <shlwapi.h>

template void ATL::CPathT<ATL::CStringT<char,ATL::StrTraitATL<char,ATL::ChTraitsCRT<char> > > >::AddBackslash(void);
