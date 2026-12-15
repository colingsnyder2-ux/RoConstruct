#ifndef RAK_PEER_THREADS_BROWSER_COMPAT_H
#define RAK_PEER_THREADS_BROWSER_COMPAT_H

#include <unistd.h>

using LPVOID = void*;

#ifndef _WIN32
#define CloseHandle(handle) ((void)(handle))
#define closesocket close
#endif

#endif
