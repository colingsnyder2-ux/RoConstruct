// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <windows.h>

double getLocalTimeOfDay()
{
    SYSTEMTIME time;
    GetLocalTime(&time);
    return (time.wHour * 60 + time.wMinute) * 60
         + time.wMilliseconds * 0.001f;
}
