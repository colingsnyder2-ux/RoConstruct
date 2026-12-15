#pragma once
#include "BrowserWin32.h"
// Vista known-folder / integrity types named by util/FileSystem.h (RBX::VistaAPIs).
typedef wchar_t* PWSTR;
typedef unsigned char* PUCHAR;
typedef void* PSID;
struct SID_AND_ATTRIBUTES { PSID Sid; DWORD Attributes; };
typedef GUID KNOWNFOLDERID;
typedef const KNOWNFOLDERID& REFKNOWNFOLDERID;

// Win32 shell / security surface used by util/FileSystem.cpp. The browser host reports a pre-Vista OS (GetVersionExA
// fails), so the token-integrity and SHGetKnownFolderPath branches are never taken; the folders come from
// SHGetFolderPathAndSubDirA, mapped onto the Emscripten file system under /appdata.
#include <sys/stat.h>
#include <cstdlib>
#include <cstring>
#include <string>
#ifndef E_NOTIMPL
#define E_NOTIMPL ((HRESULT)0x80004001L)
#endif
#ifndef E_FAIL
#define E_FAIL ((HRESULT)0x80004005L)
#endif
#define ERROR_ALREADY_EXISTS 183L
#define ERROR_PATH_NOT_FOUND 3L
#define ERROR_INSUFFICIENT_BUFFER 122L
#define CSIDL_APPDATA 0x001a
#define CSIDL_COMMON_APPDATA 0x0023
#define CSIDL_FLAG_CREATE 0x8000
#define SHGFP_TYPE_CURRENT 0
#define LMEM_FIXED 0
#define TOKEN_QUERY 0x0008
#define TOKEN_QUERY_SOURCE 0x0010
#define SECURITY_MANDATORY_MEDIUM_RID 0x00002000L
#define SECURITY_MANDATORY_HIGH_RID 0x00003000L
enum TOKEN_INFORMATION_CLASS { TokenIntegrityLevel = 25 };
inline HMODULE LoadLibraryA(LPCSTR) { return NULL; }
inline void* GetProcAddress(HMODULE, LPCSTR) { return NULL; }
inline BOOL FreeLibrary(HMODULE) { return TRUE; }
inline HANDLE GetCurrentProcess() { return (HANDLE)(intptr_t)-1; }
inline BOOL OpenProcessToken(HANDLE, DWORD, HANDLE*) { return FALSE; }
inline BOOL GetTokenInformation(HANDLE, TOKEN_INFORMATION_CLASS, void*, DWORD, DWORD*) { return FALSE; }
inline PUCHAR GetSidSubAuthorityCount(PSID sid) { return (PUCHAR)sid + 1; }
inline DWORD* GetSidSubAuthority(PSID sid, DWORD index) { return (DWORD*)((char*)sid + 8) + index; }
inline void* LocalAlloc(UINT, size_t bytes) { return std::malloc(bytes); }
inline void* LocalFree(void* p) { std::free(p); return NULL; }
inline BOOL CloseHandle(HANDLE) { return TRUE; }
inline void CoTaskMemFree(void* p) { std::free(p); }
inline HRESULT CLSIDFromString(const wchar_t*, GUID* id) { std::memset(id, 0, sizeof(GUID)); return E_NOTIMPL; }
inline BOOL CreateDirectoryA(LPCSTR path, void*)
{
    std::string p(path ? path : "");
    for (char& c : p) if (c == '\\') c = '/';
    struct stat st;
    if (stat(p.c_str(), &st) == 0) { SetLastError(ERROR_ALREADY_EXISTS); return FALSE; }
    if (mkdir(p.c_str(), 0777) != 0) { SetLastError(ERROR_PATH_NOT_FOUND); return FALSE; }
    return TRUE;
}
inline HRESULT SHGetFolderPathAndSubDirA(HWND, int csidl, HANDLE, DWORD, LPCSTR subDir, LPSTR path)
{
    std::string result = (csidl & 0xff) == CSIDL_COMMON_APPDATA ? "/appdata/common" : "/appdata/user";
    if (subDir && *subDir) { result += '/'; result += subDir; }
    for (char& c : result) if (c == '\\') c = '/';
    while (result.size() > 1 && result.back() == '/') result.pop_back();
    if (csidl & CSIDL_FLAG_CREATE)
        for (size_t i = 1; i <= result.size(); ++i)
            if (i == result.size() || result[i] == '/') mkdir(result.substr(0, i).c_str(), 0777);
    struct stat st;
    if (stat(result.c_str(), &st) != 0) return E_FAIL;
    std::strncpy(path, result.c_str(), MAX_PATH - 1);
    path[MAX_PATH - 1] = 0;
    return S_OK;
}
