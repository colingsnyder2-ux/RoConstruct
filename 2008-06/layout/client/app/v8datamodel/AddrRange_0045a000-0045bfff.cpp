#include <string>
#include <windows.h>
#include <shlobj.h>

// INFERRED: hidden return slot in [esp+0x120] is a std::string NRVO result; arg 2 is the CSIDL.
extern "C" std::string fn_0045af20(int csidl)
{
    std::string result;
    LPITEMIDLIST pidl;
    char path[MAX_PATH];
    if (SUCCEEDED(SHGetSpecialFolderLocation(0, csidl, &pidl)) &&
        SHGetPathFromIDListA(pidl, path))
        result = path;
    return result;
}

#include "v8tree/Service.h"

// INFERRED: function-local static initialized from ServiceProvider::newIndex()
// (the SEH frame and the guard bit in the disassembly come from the static init)
extern "C" unsigned int fn_0045b2b0()
{
    static unsigned int value = RBX::ServiceProvider::newIndex();
    return value;
}
