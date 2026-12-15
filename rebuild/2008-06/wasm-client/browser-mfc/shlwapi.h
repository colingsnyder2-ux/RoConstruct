#pragma once
#include "BrowserWin32.h"
inline BOOL PathFileExistsA(LPCSTR){return FALSE;}
inline BOOL PathFileExists(LPCSTR s){return PathFileExistsA(s);}
