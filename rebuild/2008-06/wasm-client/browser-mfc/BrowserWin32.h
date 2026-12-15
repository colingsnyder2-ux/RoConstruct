#pragma once
// Browser Win32 compatibility layer for compiling 2008 Roblox MFC/Codejock UI classes to WebAssembly.
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <cctype>
#include <algorithm>
#include <string>
#include <vector>

#ifndef _WIN32_COMPAT_TYPES
#define _WIN32_COMPAT_TYPES
using BOOL = int;
using BOOLEAN = unsigned char;
using BYTE = uint8_t;
using WORD = uint16_t;
using DWORD = uint32_t;
using UINT = unsigned int;
using INT = int;
using LONG = int32_t;
using ULONG = uint32_t;
using SHORT = int16_t;
using USHORT = uint16_t;
using LONGLONG = int64_t;
using ULONGLONG = uint64_t;
using WCHAR = wchar_t;
using TCHAR = char;
using CHAR = char;
using UCHAR = unsigned char;
using LPCSTR = const char*;
using LPSTR = char*;
using LPCTSTR = const char*;
using LPTSTR = char*;
using LPCWSTR = const wchar_t*;
using LPWSTR = wchar_t*;
using LPVOID = void*;
using PVOID = void*;
using LPCVOID = const void*;
using WPARAM = uintptr_t;
using LPARAM = intptr_t;
using LRESULT = intptr_t;
using INT_PTR = intptr_t;
using UINT_PTR = uintptr_t;
using LONG_PTR = intptr_t;
using ULONG_PTR = uintptr_t;
using DWORD_PTR = uintptr_t;
using SIZE_T = size_t;
using COLORREF = uint32_t;
using HRESULT = int32_t;
using DISPID = int32_t;
using ATOM = uint16_t;
using LCID = uint32_t;

using HANDLE = void*;
class CWnd;
using HWND = void*;
class CDC;
using HDC = CDC*;
using HINSTANCE = void*;
using HMODULE = void*;
using HMENU = void*;
using HICON = void*;
using HCURSOR = void*;
using HBRUSH = void*;
using HPEN = void*;
using HFONT = void*;
using HBITMAP = void*;
using HRGN = void*;
using HGDIOBJ = void*;
using HMONITOR = void*;
using HKEY = void*;
using HACCEL = void*;
using HIMAGELIST = void*;
using HTREEITEM = void*;
using HDWP = void*;
using HGLOBAL = void*;
using BSTR = wchar_t*;

struct POINT { LONG x; LONG y; };
struct SIZE { LONG cx; LONG cy; };
struct RECT { LONG left; LONG top; LONG right; LONG bottom; };
struct MSG { HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; };
struct NMHDR { HWND hwndFrom; UINT_PTR idFrom; UINT code; };
struct CREATESTRUCTA {
    LPVOID lpCreateParams; HINSTANCE hInstance; HMENU hMenu; HWND hwndParent;
    int cy; int cx; int y; int x; LONG style; LPCSTR lpszName; LPCSTR lpszClass; DWORD dwExStyle;
};
using CREATESTRUCT = CREATESTRUCTA;
using LPCREATESTRUCT = CREATESTRUCT*;
struct WINDOWPOS { HWND hwnd; HWND hwndInsertAfter; int x; int y; int cx; int cy; UINT flags; };
struct MINMAXINFO { POINT ptReserved; POINT ptMaxSize; POINT ptMaxPosition; POINT ptMinTrackSize; POINT ptMaxTrackSize; };
struct PAINTSTRUCT { HDC hdc; BOOL fErase; RECT rcPaint; BOOL fRestore; BOOL fIncUpdate; BYTE rgbReserved[32]; };
struct MONITORINFO { DWORD cbSize; RECT rcMonitor; RECT rcWork; DWORD dwFlags; };
struct MONITORINFOEXA : MONITORINFO { CHAR szDevice[32]; };
struct WINDOWPLACEMENT { UINT length; UINT flags; UINT showCmd; POINT ptMinPosition; POINT ptMaxPosition; RECT rcNormalPosition; };
#ifndef SW_SHOWMINNOACTIVE
#define SW_SHOWMINNOACTIVE 7
#endif
#ifndef SWP_NOSIZE
#define SWP_NOSIZE 0x0001
#define SWP_NOMOVE 0x0002
#endif
#ifndef DISP_CHANGE_SUCCESSFUL
#define DISP_CHANGE_SUCCESSFUL 0
#endif
struct TEXTMETRICA { LONG tmHeight, tmAscent, tmDescent, tmInternalLeading, tmExternalLeading, tmAveCharWidth, tmMaxCharWidth, tmWeight, tmOverhang, tmDigitizedAspectX, tmDigitizedAspectY; BYTE tmFirstChar, tmLastChar, tmDefaultChar, tmBreakChar, tmItalic, tmUnderlined, tmStruckOut, tmPitchAndFamily, tmCharSet; };
using TEXTMETRIC = TEXTMETRICA;
struct LOGFONTA { LONG lfHeight, lfWidth, lfEscapement, lfOrientation, lfWeight; BYTE lfItalic, lfUnderline, lfStrikeOut, lfCharSet, lfOutPrecision, lfClipPrecision, lfQuality, lfPitchAndFamily; CHAR lfFaceName[32]; };
using LOGFONT = LOGFONTA;
struct GUID { DWORD Data1; WORD Data2; WORD Data3; BYTE Data4[8]; };
struct CRITICAL_SECTION { int _lock; };
inline void InitializeCriticalSection(CRITICAL_SECTION*) {}
inline void DeleteCriticalSection(CRITICAL_SECTION*) {}
inline void EnterCriticalSection(CRITICAL_SECTION*) {}
inline void LeaveCriticalSection(CRITICAL_SECTION*) {}
struct IUnknown { virtual ~IUnknown() = default; virtual ULONG AddRef() { return 1; } virtual ULONG Release() { return 0; } };
struct IDispatch : public IUnknown {};
using LPDISPATCH = IDispatch*;
struct DOCHOSTUIINFO { ULONG cbSize; DWORD dwFlags; DWORD dwDoubleClick; void* pchHostCss; void* pchHostNS; };
struct VARIANT { WORD vt; LONG lVal; double dblVal; BSTR bstrVal; void* punkVal; };
typedef VARIANT* LPVARIANT;
typedef DWORD LCID;
struct SYSTEMTIME { WORD wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds; };
inline void ZeroMemory(void* p, size_t n) { std::memset(p, 0, n); }
inline void CopyMemory(void* d, const void* s, size_t n) { std::memcpy(d, s, n); }
#endif

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#ifndef NULL
#define NULL 0
#endif
#ifndef CALLBACK
#define CALLBACK
#endif
#ifndef EXTERN_C
#define EXTERN_C extern "C"
#endif
#ifndef STDAPICALLTYPE
#define STDAPICALLTYPE
#endif
#ifndef STDAPI
#define STDAPI extern "C" HRESULT
#endif
#ifndef DECLSPEC_IMPORT
#define DECLSPEC_IMPORT
#endif
#ifndef DECLSPEC_EXPORT
#define DECLSPEC_EXPORT
#endif
#ifndef OPTIONAL
#define OPTIONAL
#endif
#ifndef IN
#define IN
#endif
#ifndef OUT
#define OUT
#endif
#ifndef FAR
#define FAR
#endif
#ifndef NEAR
#define NEAR
#endif
#ifndef CONST
#define CONST const
#endif
#ifndef WINAPI
#define WINAPI
#endif
#ifndef APIENTRY
#define APIENTRY
#endif
#ifndef PASCAL
#define PASCAL
#endif
#ifndef AFXAPI
#define AFXAPI
#endif
#ifndef AFX_CDECL
#define AFX_CDECL
#endif
#ifndef AFX_EXT_CLASS
#define AFX_EXT_CLASS
#endif
#ifndef _XTP_EXT_CLASS
#define _XTP_EXT_CLASS
#endif
#ifndef afx_msg
#define afx_msg
#endif
#ifndef _T
#define _T(x) x
#endif
#ifndef TEXT
#define TEXT(x) x
#endif
#ifndef RGB
#define RGB(r,g,b) ((COLORREF)(((BYTE)(r)|((WORD)((BYTE)(g))<<8))|(((DWORD)(BYTE)(b))<<16)))
#endif
#ifndef GetRValue
#define GetRValue(rgb) ((BYTE)(rgb))
#define GetGValue(rgb) ((BYTE)(((WORD)(rgb)) >> 8))
#define GetBValue(rgb) ((BYTE)((rgb) >> 16))
#endif
#ifndef LOWORD
#define LOWORD(l) ((WORD)(((DWORD_PTR)(l)) & 0xffff))
#endif
#ifndef HIWORD
#define HIWORD(l) ((WORD)((((DWORD_PTR)(l)) >> 16) & 0xffff))
#endif
#ifndef MAKELONG
#define MAKELONG(a, b) ((LONG)(((WORD)(((DWORD_PTR)(a)) & 0xffff)) | ((DWORD)((WORD)(((DWORD_PTR)(b)) & 0xffff))) << 16))
#endif
#ifndef MAKEINTRESOURCE
#define MAKEINTRESOURCE(i) ((LPCTSTR)((ULONG_PTR)((WORD)(i))))
#endif
#ifndef SUCCEEDED
#define SUCCEEDED(hr) (((HRESULT)(hr)) >= 0)
#endif
#ifndef FAILED
#define FAILED(hr) (((HRESULT)(hr)) < 0)
#endif
#ifndef S_OK
#define S_OK ((HRESULT)0L)
#endif
#ifndef E_FAIL
#define E_FAIL ((HRESULT)0x80004005L)
#endif

// Common Win32 constants
enum {
    WM_NULL = 0x0000, WM_CREATE = 0x0001, WM_DESTROY = 0x0002, WM_MOVE = 0x0003,
    WM_SIZE = 0x0005, WM_ACTIVATE = 0x0006, WM_SETFOCUS = 0x0007, WM_KILLFOCUS = 0x0008,
    WM_PAINT = 0x000F, WM_CLOSE = 0x0010, WM_QUIT = 0x0012, WM_ERASEBKGND = 0x0014,
    WM_SHOWWINDOW = 0x0018, WM_ACTIVATEAPP = 0x001C, WM_CANCELMODE = 0x001F,
    WM_SETCURSOR = 0x0020, WM_GETMINMAXINFO = 0x0024, WM_WINDOWPOSCHANGING = 0x0046,
    WM_WINDOWPOSCHANGED = 0x0047, WM_NOTIFY = 0x004E, WM_KEYDOWN = 0x0100,
    WM_KEYUP = 0x0101, WM_CHAR = 0x0102, WM_COMMAND = 0x0111, WM_SYSCOMMAND = 0x0112,
    WM_TIMER = 0x0113, WM_HSCROLL = 0x0114, WM_VSCROLL = 0x0115,
    WM_MOUSEMOVE = 0x0200, WM_LBUTTONDOWN = 0x0201, WM_LBUTTONUP = 0x0202,
    WM_LBUTTONDBLCLK = 0x0203, WM_RBUTTONDOWN = 0x0204, WM_RBUTTONUP = 0x0205,
    WM_MBUTTONDOWN = 0x0207, WM_MBUTTONUP = 0x0208, WM_MOUSEWHEEL = 0x020A,
    WM_USER = 0x0400, WM_APP = 0x8000
};
enum {
    SW_HIDE = 0, SW_SHOWNORMAL = 1, SW_SHOWMINIMIZED = 2, SW_SHOWMAXIMIZED = 3,
    SW_SHOWNOACTIVATE = 4, SW_SHOW = 5, SW_MINIMIZE = 6, SW_RESTORE = 9
};
enum {
    WS_OVERLAPPED = 0x00000000, WS_POPUP = 0x80000000, WS_CHILD = 0x40000000,
    WS_MINIMIZE = 0x20000000, WS_VISIBLE = 0x10000000, WS_DISABLED = 0x08000000,
    WS_CLIPSIBLINGS = 0x04000000, WS_CLIPCHILDREN = 0x02000000, WS_MAXIMIZE = 0x01000000,
    WS_CAPTION = 0x00C00000, WS_BORDER = 0x00800000, WS_DLGFRAME = 0x00400000,
    WS_VSCROLL = 0x00200000, WS_HSCROLL = 0x00100000, WS_SYSMENU = 0x00080000,
    WS_THICKFRAME = 0x00040000, WS_TABSTOP = 0x00010000, WS_OVERLAPPEDWINDOW = 0x00CF0000
};
enum {
    TRANSPARENT = 1, OPAQUE = 2,
    DT_TOP = 0x0, DT_LEFT = 0x0, DT_CENTER = 0x1, DT_RIGHT = 0x2, DT_VCENTER = 0x4,
    DT_BOTTOM = 0x8, DT_WORDBREAK = 0x10, DT_SINGLELINE = 0x20, DT_NOCLIP = 0x100,
    DT_CALCRECT = 0x400, DT_NOPREFIX = 0x800, DT_END_ELLIPSIS = 0x8000
};
enum {
    COLOR_HIGHLIGHT = 13, COLOR_HIGHLIGHTTEXT = 14, COLOR_BTNFACE = 15, COLOR_3DFACE = 15,
    COLOR_3DSHADOW = 16, COLOR_GRAYTEXT = 17, COLOR_BTNTEXT = 18,
    COLOR_BTNHILIGHT = 20, COLOR_3DHIGHLIGHT = 20, COLOR_3DDKSHADOW = 21, COLOR_3DLIGHT = 22
};
enum { MB_OK = 0, MB_OKCANCEL = 1, MB_YESNOCANCEL = 3, MB_YESNO = 4, MB_ICONERROR = 0x10, MB_ICONWARNING = 0x30, MB_ICONINFORMATION = 0x40 };
enum { IDOK = 1, IDCANCEL = 2, IDABORT = 3, IDRETRY = 4, IDIGNORE = 5, IDYES = 6, IDNO = 7 };
enum { SPI_GETWORKAREA = 0x0030, MONITOR_DEFAULTTONEAREST = 2 };

#ifndef ASSERT
#define ASSERT(x) ((void)0)
#endif
#ifndef VERIFY
#define VERIFY(x) ((void)(x))
#endif
#ifndef TRACE
#define TRACE(...) ((void)0)
#endif
#ifndef UNREFERENCED_PARAMETER
#define UNREFERENCED_PARAMETER(P) ((void)(P))
#endif

// Basic Win32 functions implemented in BrowserMfcCompat.cpp
BOOL SystemParametersInfo(UINT uiAction, UINT uiParam, PVOID pvParam, UINT fWinIni);
inline BOOL SystemParametersInfoA(UINT a, UINT b, void* c, UINT d) { return SystemParametersInfo(a, b, c, d); }
DWORD GetSysColor(int nIndex);
int GetSystemMetrics(int nIndex);
HWND GetCapture();
BOOL ReleaseCapture();
HMONITOR MonitorFromWindow(HWND hwnd, DWORD dwFlags);
BOOL GetMonitorInfo(HMONITOR hMonitor, MONITORINFO* lpmi);
inline BOOL GetMonitorInfoA(HMONITOR m, MONITORINFOEXA* info) {
    if (!GetMonitorInfo(m, info)) return FALSE;
    info->szDevice[0] = 0;
    return TRUE;
}
struct DEVMODEA { WORD dmSize; WORD dmDriverExtra; DWORD dmFields; DWORD dmBitsPerPel; DWORD dmPelsWidth; DWORD dmPelsHeight; DWORD dmDisplayFrequency; };
#define ENUM_CURRENT_SETTINGS ((DWORD)-1)
#define DM_PELSWIDTH 0x00080000
#define DM_PELSHEIGHT 0x00100000
#define CDS_FULLSCREEN 0x00000004
#ifndef SM_CXBORDER
#define SM_CXBORDER 5
#define SM_CYBORDER 6
#endif
#ifndef SWP_NOZORDER
#define SWP_NOZORDER 0x0004
#endif
// Browser display (BrowserMfcCompat.cpp): the one display mode is the screen; CDS_FULLSCREEN enters the page's
// Fullscreen API on the canvas, the registry mode (NULL) leaves it.
BOOL EnumDisplaySettingsExA(LPCSTR device, DWORD modeNum, DEVMODEA* mode, DWORD flags);
LONG ChangeDisplaySettingsExA(LPCSTR device, DEVMODEA* mode, HWND hwnd, DWORD flags, void* param);
inline DWORD& BrowserLastErrorSlot() { static DWORD lastError = 0; return lastError; }
inline DWORD GetLastError() { return BrowserLastErrorSlot(); }
inline void SetLastError(DWORD error) { BrowserLastErrorSlot() = error; }
inline BOOL CopyRect(RECT* dst, const RECT* src) { if (!dst || !src) return FALSE; *dst = *src; return TRUE; }
inline BOOL IsRectEmpty(const RECT* r) { return !r || r->right <= r->left || r->bottom <= r->top; }
BOOL GetCursorPos(POINT* lpPoint);
SHORT GetKeyState(int nVirtKey);
SHORT GetAsyncKeyState(int vKey);
int MessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType);
#define MOVEFILE_REPLACE_EXISTING 0x00000001
inline BOOL MoveFileExA(LPCSTR a, LPCSTR b, DWORD) { return (a && b && std::rename(a, b) == 0) ? TRUE : FALSE; }
inline DWORD GetShortPathNameA(LPCSTR lpszLongPath, LPSTR lpszShortPath, DWORD cchBuffer) {
    if (!lpszLongPath) return 0;
    size_t len = std::strlen(lpszLongPath);
    if (lpszShortPath && cchBuffer > len) std::memcpy(lpszShortPath, lpszLongPath, len + 1);
    return (DWORD)len;
}
inline int MessageBox(HWND h, LPCSTR t, LPCSTR c, UINT u) { return MessageBoxA(h, t, c, u); }

// Win32 file attributes + TCHAR string helpers (for real Codejock XTP 11.2.2 & MFC 9.0)
enum { FILE_ATTRIBUTE_DIRECTORY = 0x10, INVALID_FILE_ATTRIBUTES = 0xFFFFFFFF };
inline DWORD GetFileAttributesA(LPCSTR) { return INVALID_FILE_ATTRIBUTES; }
inline DWORD GetFileAttributes(LPCSTR p) { return GetFileAttributesA(p); }
#define _tcscpy std::strcpy
#define _tcsncpy std::strncpy
#define _tcscat std::strcat
#define _tcsncat std::strncat
#define _tcslen std::strlen
#define _tcscmp std::strcmp
#define _tcsncmp std::strncmp
#define _tcsicmp strcasecmp
#define _tcsnicmp strncasecmp
#define _tcschr std::strchr
#define _tcsrchr std::strrchr
#define _tcsstr std::strstr
#define _tcstok std::strtok
#define _stprintf std::sprintf
#define _vstprintf std::vsprintf
#define _sntprintf std::snprintf
#define _vsntprintf std::vsnprintf
#define _tstoi std::atoi
#define _tstol std::atol
#define _tstof std::atof
#define _totupper std::toupper
#define _totlower std::tolower
#define _tcsdup strdup
#define lstrlenA std::strlen
#define lstrlen std::strlen
#define lstrcpyA std::strcpy
#define lstrcpy std::strcpy
#define lstrcmpA std::strcmp
#define lstrcmp std::strcmp
#define lstrcmpiA strcasecmp
#define lstrcmpi strcasecmp
#define _tfopen std::fopen
#define _tcsnccpy std::strncpy
inline void _tsplitpath(const char* p, char* d, char* dir, char* f, char* e) {
    if (d) *d = 0; if (dir) *dir = 0; if (f) std::strcpy(f, p ? p : ""); if (e) *e = 0;
}
inline char* _itot(int v, char* buf, int) { std::sprintf(buf, "%d", v); return buf; }
inline wchar_t* _itow(int v, wchar_t* buf, int) { if (buf) buf[0] = 0; return buf; }
inline char* _tcslwr(char* s) { for (char* p = s; p && *p; ++p) *p = (char)std::tolower((unsigned char)*p); return s; }
inline char* _tcsupr(char* s) { for (char* p = s; p && *p; ++p) *p = (char)std::toupper((unsigned char)*p); return s; }
inline wchar_t* _wcslwr(wchar_t* s) { return s; }
// System queries of DebugSettings (AppUnit560DebugProfile.cpp). The browser has no Windows version or display
// adapter to report: BrowserMfcCompat.cpp returns each API's failure result (FALSE), leaving the caller's
// zero-initialized buffers as they are.
#ifndef MAX_PATH
#define MAX_PATH 260
#endif
#ifndef INVALID_HANDLE_VALUE
#define INVALID_HANDLE_VALUE ((HANDLE)(intptr_t)-1)
#endif
typedef BYTE* PBYTE;
struct OSVERSIONINFOA { DWORD dwOSVersionInfoSize, dwMajorVersion, dwMinorVersion, dwBuildNumber, dwPlatformId; CHAR szCSDVersion[128]; };
BOOL GetVersionExA(OSVERSIONINFOA* info);
struct DISPLAY_DEVICEA { DWORD cb; CHAR DeviceName[32]; CHAR DeviceString[128]; DWORD StateFlags; CHAR DeviceID[128]; CHAR DeviceKey[128]; };
BOOL EnumDisplayDevicesA(LPCSTR device, DWORD devNum, DISPLAY_DEVICEA* displayDevice, DWORD flags);
// Files live in the Emscripten file system; DeleteFileA removes one there (BrowserMfcCompat.cpp).
BOOL DeleteFileA(LPCSTR fileName);
