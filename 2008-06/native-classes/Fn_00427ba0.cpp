// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-import-length /I{headers}/std-noinline-string
// 00427ba0 ATL::CStringT<char,...> __stdcall logDirectory(void) hand-written unit (body from MainLogPath.cpp, external linkage)
#include <afxwin.h>
#include "util/FileSystem.h"

CString __stdcall logDirectory()
{
    std::string directory = RBX::FileSystem::getUserAppDataDirectory(true, "logs");
    return directory.c_str();
}
