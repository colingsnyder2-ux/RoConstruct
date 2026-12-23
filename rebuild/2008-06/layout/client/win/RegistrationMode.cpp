// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#define _ATL_SINGLE_THREADED  // n23 bdiff 00403f40/00402d20: target has no m_csMap lock calls
#include <atlbase.h>

// Application registration helper called by CRobloxApp::InitInstance for AppRegister/AppUnregister.
// The target passes ATL::_pAtlModule, resource 103, and this two-entry APPID replacement map
// to CAtlModule::UpdateRegistryFromResourceS (004057f0).
void __stdcall nativeSetRegistrationMode(bool bRegister)
{
    ATL::_ATL_REGMAP_ENTRY regMapEntries[] =
    {
        { L"APPID", L"{A40F941A-3670-40DA-85B9-39A7F53511B9}" },
        { NULL, NULL }
    };
    // INFERRED: the target forwards the full 32-bit bool argument slot without movzx.
    ATL::_pAtlModule->UpdateRegistryFromResourceS(103, *(BOOL*)&bRegister, regMapEntries);
}
