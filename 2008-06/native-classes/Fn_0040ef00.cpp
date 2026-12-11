// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 0040ef00 CComEnumImpl<IEnumConnections,...>::Init as its own unit (hand-written: MFC-integrated ATL, needs /D_AFXDLL)
#include <afxwin.h>
#include <atlbase.h>
#include <atlcom.h>

template HRESULT ATL::CComEnumImpl<IEnumConnections, &__uuidof(IEnumConnections), tagCONNECTDATA, ATL::_Copy<tagCONNECTDATA> >::Init(tagCONNECTDATA*, tagCONNECTDATA*, IUnknown*, ATL::CComEnumFlags);
