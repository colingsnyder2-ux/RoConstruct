// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/luafunction-threadref
// 2008-06 native CLuaFunction ILuaFunction slot 8 (0042da40, inactive): MFC module-state guard, E_NOTIMPL.
#include <afxwin.h>
#include <afxstat_.h>
#include "LuaFunctionCom2008.h"

STDMETHODIMP CLuaFunction::Slot8(DWORD, void** result)
{
    AFX_MAINTAIN_STATE2 state(AfxGetAppModuleState());
    if (result)
        *result = makeSafeArray(0);
    return E_NOTIMPL;
}
