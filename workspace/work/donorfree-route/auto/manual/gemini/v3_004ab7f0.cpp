// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <stdio.h>
#include "Replicator.h"

// INFERRED: defining an out-of-line virtual function emits FilePacketLogger's
// vftable here, which should make MSVC emit its vector deleting destructor (??_E).
void FilePacketLogger::WriteLog(const char* text)
{
    (void)text;
}

// INFERRED: FILE* at +0x20c (from server analog); the base destructor runs implicitly.
FilePacketLogger::~FilePacketLogger()
{
    FILE* f = *reinterpret_cast<FILE**>(reinterpret_cast<char*>(this) + 0x20c);
    if (f)
        fclose(f);
}
