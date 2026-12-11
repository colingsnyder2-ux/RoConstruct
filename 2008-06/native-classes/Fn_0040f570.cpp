// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 0040f570 CComEnumImpl<IEnumConnectionPoints,...>::Init as its own unit (hand-written: MFC-integrated ATL, needs /D_AFXDLL)
#include <afxwin.h>
#include <atlbase.h>
#include <atlcom.h>

template HRESULT ATL::CComEnumImpl<IEnumConnectionPoints, &__uuidof(IEnumConnectionPoints), IConnectionPoint*, ATL::_CopyInterface<IConnectionPoint> >::Init(IConnectionPoint**, IConnectionPoint**, IUnknown*, ATL::CComEnumFlags);
