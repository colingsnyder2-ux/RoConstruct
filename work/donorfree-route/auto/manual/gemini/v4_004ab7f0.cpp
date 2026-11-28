// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <stdio.h>
#include "Replicator.h"

// INFERRED: out-of-line virtual function emits FilePacketLogger's vftable here;
// INFERRED: vector deletion through the vtable causes MSVC to emit ??_E too.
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

void Local_004ab7f0_force(FilePacketLogger* p)
{
    delete[] p;
}
