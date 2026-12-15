// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00569920 hand-written: HttpResultCheck.cpp with flags (source unit had none)
#include <windows.h>
#include <stdexcept>
#include <G3D/format.h>
#include "util/Http.h"

void RBX::Http::checkHttpResult(bool success, const char* message)
{
    if (!success) {
        DWORD error = GetLastError();
        char text[256];
        if (!FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM, NULL, error, MAKELANGID(LANG_NEUTRAL, SUBLANG_SYS_DEFAULT), text, sizeof(text), NULL))
            throw std::runtime_error(G3D::format("%s: %s, err=0x%X", url.c_str(), message, error));
        throw std::runtime_error(G3D::format("%s: %s, %s", url.c_str(), message, text));
    }
}
