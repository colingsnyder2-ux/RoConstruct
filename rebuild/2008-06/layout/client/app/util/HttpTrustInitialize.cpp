// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <windows.h>
#include <atlbase.h>

namespace RBX
{
extern bool skipTrustCheck;

void initializeTrustCheck()
{
    DWORD value = 0;
    ATL::CRegKey key;
    if (key.Open(HKEY_CURRENT_USER, "Software\\ROBLOX Corporation\\Roblox", KEY_READ) == ERROR_SUCCESS)
        key.QueryDWORDValue("SkipTrustCheck", value);
    else if (key.Open(HKEY_LOCAL_MACHINE, "Software\\Roblox", KEY_READ) == ERROR_SUCCESS)
        key.QueryDWORDValue("SkipTrustCheck", value);
    skipTrustCheck = value != 0;
}
}
