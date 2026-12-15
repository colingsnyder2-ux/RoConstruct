// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// NOT BYTE-EXACT: 163 B (= target size); only the NRVO flag store [esp+8]=0 is scheduled before the string ctor/state store instead of after it.
// 2008-06 0045af20 getFolderPath(int csidl): SHGetSpecialFolderLocation + SHGetPathFromIDListA into a std::string.
#include <windows.h>
#include <shlobj.h>
#include <string>
std::string getFolderPath(int csidl)
{
    std::string result;
    LPITEMIDLIST pidl;
    char path[MAX_PATH];
    if (SUCCEEDED(SHGetSpecialFolderLocation(0, csidl, &pidl)) && SHGetPathFromIDListA(pidl, path))
        result = path;
    return result;
}
