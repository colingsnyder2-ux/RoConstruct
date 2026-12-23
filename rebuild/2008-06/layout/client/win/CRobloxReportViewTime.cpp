// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define _CRT_SECURE_NO_DEPRECATE
#include <afxwin.h>
#include <stdio.h>

CString f(bool includeDate)
{
    SYSTEMTIME time;
    char buffer[256];
    GetLocalTime(&time);
    CString result;
    if (includeDate) {
        sprintf(buffer, "%02u.%02u.%u", (unsigned)time.wDay, (unsigned)time.wMonth, (unsigned)time.wYear);
        result = result + buffer;
    }
    sprintf(buffer, "%02u_%02u_%03u", (unsigned)time.wHour, (unsigned)time.wMinute, (unsigned)time.wMilliseconds);
    result = result + buffer;
    return result;
}
