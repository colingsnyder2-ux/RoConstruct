#pragma once
// Browser MFC 9.0 compatibility layer for 2008 Roblox Studio UI classes in WebAssembly.
#include "BrowserWin32.h"
#include <cstdarg>
#include <cstdio>
#include <map>
#include <memory>

class CObject;
class CArchive;
class COleControlSite {};
class CByteArray : public std::vector<BYTE> {};
struct __POSITION {};
using POSITION = __POSITION*;
class CDumpContext {};
struct CRuntimeClass {
    LPCSTR m_lpszClassName;
    int m_nObjectSize;
    UINT m_wSchema;
    CObject* (*m_pfnCreateObject)();
    CRuntimeClass* m_pBaseClass;
    CObject* CreateObject() { return m_pfnCreateObject ? m_pfnCreateObject() : nullptr; }
    BOOL IsDerivedFrom(const CRuntimeClass* pBase) const {
        for (const CRuntimeClass* p = this; p; p = p->m_pBaseClass)
            if (p == pBase) return TRUE;
        return FALSE;
    }
};
#define RUNTIME_CLASS(class_name) (&class_name::class##class_name)

#define DECLARE_DYNAMIC(class_name) \
public: \
    static CRuntimeClass class##class_name; \
    virtual CRuntimeClass* GetRuntimeClass() const;

#define IMPLEMENT_DYNAMIC(class_name, base_class_name) \
    CRuntimeClass class_name::class##class_name = { #class_name, sizeof(class_name), 0xFFFF, nullptr, RUNTIME_CLASS(base_class_name) }; \
    CRuntimeClass* class_name::GetRuntimeClass() const { return RUNTIME_CLASS(class_name); }

#define DECLARE_DYNCREATE(class_name) \
    DECLARE_DYNAMIC(class_name) \
    static CObject* CreateObject();

#define IMPLEMENT_DYNCREATE(class_name, base_class_name) \
    CObject* class_name::CreateObject() { return new class_name; } \
    CRuntimeClass class_name::class##class_name = { #class_name, sizeof(class_name), 0xFFFF, class_name::CreateObject, RUNTIME_CLASS(base_class_name) }; \
    CRuntimeClass* class_name::GetRuntimeClass() const { return RUNTIME_CLASS(class_name); }

#define DECLARE_SERIAL(class_name) DECLARE_DYNCREATE(class_name)
#define IMPLEMENT_SERIAL(class_name, base_class_name, wSchema) IMPLEMENT_DYNCREATE(class_name, base_class_name)

class CCmdTarget;
class CCmdUI;
typedef void (CCmdTarget::*AFX_PMSG)();
#define AFX_MSG_CALL
// <afxmsg_.h> signatures: CCmdTarget::OnCmdMsg dispatches on nSig.
enum AfxSig { AfxSig_end = 0, AfxSig_i_v_s = 3, AfxSigCmd_v = 12, AfxSigCmdUI = 47 };
class CWnd;
typedef void (CWnd::*AFX_PMSGW)();
#define CN_COMMAND 0
#define CN_UPDATE_COMMAND_UI ((UINT)(-1))
struct AFX_MSGMAP_ENTRY { UINT nMessage; UINT nCode; UINT nID; UINT nLastID; UINT_PTR nSig; AFX_PMSG pfn; };
struct AFX_MSGMAP { const AFX_MSGMAP* (*pfnGetBaseMap)(); const AFX_MSGMAP_ENTRY* lpEntries; };
#define DECLARE_MESSAGE_MAP() \
protected: \
    static const AFX_MSGMAP* GetThisMessageMap(); \
    virtual const AFX_MSGMAP* GetMessageMap() const;
#define BEGIN_MESSAGE_MAP(theClass, baseClass) \
    const AFX_MSGMAP* theClass::GetMessageMap() const { return GetThisMessageMap(); } \
    const AFX_MSGMAP* theClass::GetThisMessageMap() { \
        using ThisClass = theClass; using BaseClass = baseClass; (void)sizeof(ThisClass); (void)sizeof(BaseClass); \
        static const AFX_MSGMAP_ENTRY _messageEntries[] = {
#define END_MESSAGE_MAP() \
            { 0, 0, 0, 0, 0, nullptr } \
        }; \
        static const AFX_MSGMAP messageMap = { &BaseClass::GetThisMessageMap, &_messageEntries[0] }; \
        return &messageMap; \
    }
#define ON_COMMAND(id, memberFxn) { WM_COMMAND, CN_COMMAND, (UINT)(id), (UINT)(id), AfxSigCmd_v, static_cast<AFX_PMSG>(&ThisClass::memberFxn) },
#define ON_COMMAND_RANGE(id, idLast, memberFxn) { WM_COMMAND, 0, (UINT)(id), (UINT)(idLast), 0, nullptr },
#define ON_UPDATE_COMMAND_UI(id, memberFxn) { WM_COMMAND, CN_UPDATE_COMMAND_UI, (UINT)(id), (UINT)(id), AfxSigCmdUI, reinterpret_cast<AFX_PMSG>(static_cast<void (CCmdTarget::*)(CCmdUI*)>(&ThisClass::memberFxn)) },
#define ON_UPDATE_COMMAND_UI_RANGE(id, idLast, memberFxn) { WM_COMMAND, CN_UPDATE_COMMAND_UI, (UINT)(id), (UINT)(idLast), 0, nullptr },
#define ON_MESSAGE(message, memberFxn) { (UINT)(message), 0, 0, 0, 0, nullptr },
#define ON_REGISTERED_MESSAGE(nMessageVariable, memberFxn) { 0xC000, 0, 0, 0, 0, nullptr }, /* RegisterWindowMessage range; 0 ends the map */
#define ON_NOTIFY(wNotifyCode, id, memberFxn) { WM_NOTIFY, (UINT)(wNotifyCode), (UINT)(id), (UINT)(id), 0, nullptr },
#define ON_CONTROL(wNotifyCode, id, memberFxn) { WM_COMMAND, (UINT)(wNotifyCode), (UINT)(id), (UINT)(id), 0, nullptr },
#define ON_WM_CREATE() { WM_CREATE, 0, 0, 0, 0, nullptr },
#define ON_WM_DESTROY() { WM_DESTROY, 0, 0, 0, 0, nullptr },
#define ON_WM_CLOSE() { WM_CLOSE, 0, 0, 0, 0, nullptr },
#define ON_WM_PAINT() { WM_PAINT, 0, 0, 0, 0, nullptr },
#define ON_WM_SIZE() { WM_SIZE, 0, 0, 0, 0, nullptr },
#define ON_WM_ACTIVATE() { WM_ACTIVATE, 0, 0, 0, 0, nullptr },
#define ON_WM_ACTIVATEAPP() { WM_ACTIVATEAPP, 0, 0, 0, 0, nullptr },
#define ON_WM_GETMINMAXINFO() { WM_GETMINMAXINFO, 0, 0, 0, 0, nullptr },
#define ON_WM_WINDOWPOSCHANGING() { WM_WINDOWPOSCHANGING, 0, 0, 0, 0, nullptr },
#define ON_WM_WINDOWPOSCHANGED() { WM_WINDOWPOSCHANGED, 0, 0, 0, 0, nullptr },
#define ON_WM_ERASEBKGND() { WM_ERASEBKGND, 0, 0, 0, 0, nullptr },
#define ON_WM_SETFOCUS() { WM_SETFOCUS, 0, 0, 0, 0, nullptr },
#define ON_WM_KILLFOCUS() { WM_KILLFOCUS, 0, 0, 0, 0, nullptr },
#define ON_WM_TIMER() { WM_TIMER, 0, 0, 0, 0, nullptr },
#define ON_WM_MOUSEMOVE() { WM_MOUSEMOVE, 0, 0, 0, 0, nullptr },
#define ON_WM_LBUTTONDOWN() { WM_LBUTTONDOWN, 0, 0, 0, 0, nullptr },
#define ON_WM_LBUTTONUP() { WM_LBUTTONUP, 0, 0, 0, 0, nullptr },
#define ON_WM_RBUTTONDOWN() { WM_RBUTTONDOWN, 0, 0, 0, 0, nullptr },
#define ON_WM_RBUTTONUP() { WM_RBUTTONUP, 0, 0, 0, 0, nullptr },
#define ON_WM_MOUSEWHEEL() { WM_MOUSEWHEEL, 0, 0, 0, 0, nullptr },
#define ON_WM_KEYDOWN() { WM_KEYDOWN, 0, 0, 0, 0, nullptr },
#define ON_WM_KEYUP() { WM_KEYUP, 0, 0, 0, 0, nullptr },
#define ON_WM_CHAR() { WM_CHAR, 0, 0, 0, 0, nullptr },
#define ON_WM_SETCURSOR() { WM_SETCURSOR, 0, 0, 0, 0, nullptr },
#define ON_WM_SYSCOMMAND() { WM_SYSCOMMAND, 0, 0, 0, 0, nullptr },
#define ON_WM_SHOWWINDOW() { WM_SHOWWINDOW, 0, 0, 0, 0, nullptr },

class CObject {
public:
    static CRuntimeClass classCObject;
    virtual ~CObject() = default;
    virtual CRuntimeClass* GetRuntimeClass() const { return &classCObject; }
    BOOL IsKindOf(const CRuntimeClass* pClass) const {
        CRuntimeClass* mine = GetRuntimeClass();
        return mine ? mine->IsDerivedFrom(pClass) : FALSE;
    }
    virtual void Serialize(CArchive&) {}
    virtual void AssertValid() const {}
    virtual void Dump(CDumpContext&) const {}
};

class CString : public std::string {
public:
    using std::string::string;
    CString() = default;
    CString(const std::string& s) : std::string(s) {}
    CString(LPCSTR s) : std::string(s ? s : "") {}
    CString(LPCSTR s, int n) : std::string(s ? s : "", s && n > 0 ? (size_t)n : 0) {}
    CString(LPCWSTR s, int n = -1) {
        if (!s) return;
        for (int i = 0; (n < 0 ? s[i] != 0 : i < n); ++i) push_back((char)s[i]);
    }
    CString(char c, int nRepeat = 1) : std::string(nRepeat > 0 ? nRepeat : 0, c) {}
    operator LPCTSTR() const { return c_str(); }
    BOOL IsEmpty() const { return empty() ? TRUE : FALSE; }
    void Empty() { clear(); }
    int GetLength() const { return (int)size(); }
    LPCSTR GetString() const { return c_str(); }
    char GetAt(int i) const { return at(i); }
    int Compare(LPCTSTR s) const { return std::strcmp(c_str(), s ? s : ""); }
    int CompareNoCase(LPCTSTR s) const {
        const char* a = c_str(); const char* b = s ? s : "";
        while (*a && *b) {
            int da = (*a >= 'A' && *a <= 'Z') ? (*a + 32) : *a;
            int db = (*b >= 'A' && *b <= 'Z') ? (*b + 32) : *b;
            if (da != db) return da - db;
            ++a; ++b;
        }
        return (unsigned char)*a - (unsigned char)*b;
    }
    CString Left(int n) const { return CString(substr(0, n > 0 ? (size_t)n : 0)); }
    CString Right(int n) const { return n >= (int)size() ? *this : CString(substr(size() - (n > 0 ? n : 0))); }
    CString Mid(int first, int count = -1) const {
        if (first < 0) first = 0;
        if ((size_t)first >= size()) return CString();
        return count < 0 ? CString(substr(first)) : CString(substr(first, count));
    }
    int Find(char ch, int start = 0) const { size_t p = find(ch, start); return p == npos ? -1 : (int)p; }
    int Find(LPCTSTR sub, int start = 0) const { size_t p = find(sub ? sub : "", start); return p == npos ? -1 : (int)p; }
    int ReverseFind(char ch) const { size_t p = rfind(ch); return p == npos ? -1 : (int)p; }
    void Format(LPCTSTR fmt, ...) {
        char buf[2048];
        va_list ap; va_start(ap, fmt);
        std::vsnprintf(buf, sizeof(buf), fmt ? fmt : "", ap);
        va_end(ap);
        assign(buf);
    }
    BOOL LoadString(UINT) { return FALSE; }
    CString& Trim() {
        while (!empty() && (front() == ' ' || front() == '\t' || front() == '\r' || front() == '\n')) erase(begin());
        while (!empty() && (back() == ' ' || back() == '\t' || back() == '\r' || back() == '\n')) pop_back();
        return *this;
    }
    int Replace(char chOld, char chNew) {
        int c = 0;
        for (size_t i = 0; i < size(); ++i) if ((*this)[i] == chOld) { (*this)[i] = chNew; ++c; }
        return c;
    }
    int Replace(LPCTSTR oldStr, LPCTSTR newStr) {
        if (!oldStr || !*oldStr) return 0;
        std::string o(oldStr), n(newStr ? newStr : "");
        int c = 0; size_t pos = 0;
        while ((pos = find(o, pos)) != npos) { replace(pos, o.size(), n); pos += n.size(); ++c; }
        return c;
    }
    int Remove(char ch) {
        int c = 0;
        for (size_t i = 0; i < size(); ) {
            if ((*this)[i] == ch) { erase(i, 1); ++c; } else ++i;
        }
        return c;
    }
    int Insert(int idx, LPCTSTR s) { if (!s) return (int)size(); if (idx < 0) idx = 0; if ((size_t)idx > size()) idx = (int)size(); insert((size_t)idx, s); return (int)size(); }
    int Insert(int idx, char ch) { if (idx < 0) idx = 0; if ((size_t)idx > size()) idx = (int)size(); insert((size_t)idx, 1, ch); return (int)size(); }
    int Delete(int idx, int count = 1) { if (idx >= 0 && (size_t)idx < size() && count > 0) erase((size_t)idx, (size_t)count); return (int)size(); }
    CString& TrimLeft(LPCTSTR chars = " \t\r\n") {
        size_t p = find_first_not_of(chars ? chars : " \t\r\n");
        if (p == npos) clear(); else if (p > 0) erase(0, p);
        return *this;
    }
    CString& TrimRight(LPCTSTR chars = " \t\r\n") {
        size_t p = find_last_not_of(chars ? chars : " \t\r\n");
        if (p == npos) clear(); else erase(p + 1);
        return *this;
    }
    CString& MakeUpper() { for (char& c : *this) if (c >= 'a' && c <= 'z') c -= 32; return *this; }
    CString& MakeLower() { for (char& c : *this) if (c >= 'A' && c <= 'Z') c += 32; return *this; }
    LPSTR GetBuffer(int minLen = 0) { if ((int)size() < minLen) resize(minLen); return empty() ? (char*)"" : &(*this)[0]; }
    void ReleaseBuffer(int newLen = -1) { if (newLen >= 0) resize(newLen); else resize(std::strlen(c_str())); }
};
using CStringA = CString;
using CStringW = std::wstring;

struct CSize : public SIZE {
    CSize(LONG x = 0, LONG y = 0) { cx = x; cy = y; }
    CSize(SIZE s) { cx = s.cx; cy = s.cy; }
    CSize& operator+=(CSize s) { cx += s.cx; cy += s.cy; return *this; }
    CSize operator+(CSize s) const { return CSize(cx + s.cx, cy + s.cy); }
    CSize operator-(CSize s) const { return CSize(cx - s.cx, cy - s.cy); }
    bool operator==(CSize s) const { return cx == s.cx && cy == s.cy; }
    bool operator!=(CSize s) const { return !(*this == s); }
};

struct CPoint : public POINT {
    CPoint(LONG a = 0, LONG b = 0) { x = a; y = b; }
    CPoint(POINT p) { x = p.x; y = p.y; }
    CPoint& operator+=(CSize s) { x += s.cx; y += s.cy; return *this; }
    CPoint& operator-=(CSize s) { x -= s.cx; y -= s.cy; return *this; }
    CPoint operator+(CSize s) const { return CPoint(x + s.cx, y + s.cy); }
    CPoint operator-(CSize s) const { return CPoint(x - s.cx, y - s.cy); }
    CSize operator-(CPoint p) const { return CSize(x - p.x, y - p.y); }
    bool operator==(CPoint p) const { return x == p.x && y == p.y; }
    bool operator!=(CPoint p) const { return !(*this == p); }
};

struct CRect : public RECT {
    CRect(LONG l = 0, LONG t = 0, LONG r = 0, LONG b = 0) { left = l; top = t; right = r; bottom = b; }
    CRect(const RECT& r) { left = r.left; top = r.top; right = r.right; bottom = r.bottom; }
    CRect(const RECT* r) { if (r) { left = r->left; top = r->top; right = r->right; bottom = r->bottom; } else { left = top = right = bottom = 0; } }
    CRect(CPoint p, CSize s) { left = p.x; top = p.y; right = p.x + s.cx; bottom = p.y + s.cy; }
    operator RECT*() { return this; }
    operator const RECT*() const { return this; }
    LONG Width() const { return right - left; }
    LONG Height() const { return bottom - top; }
    CSize Size() const { return CSize(Width(), Height()); }
    CPoint& TopLeft() { return *reinterpret_cast<CPoint*>(&left); }
    CPoint& BottomRight() { return *reinterpret_cast<CPoint*>(&right); }
    const CPoint& TopLeft() const { return *reinterpret_cast<const CPoint*>(&left); }
    const CPoint& BottomRight() const { return *reinterpret_cast<const CPoint*>(&right); }
    CPoint CenterPoint() const { return CPoint((left + right) / 2, (top + bottom) / 2); }
    BOOL PtInRect(POINT p) const { return p.x >= left && p.x < right && p.y >= top && p.y < bottom; }
    BOOL IsRectEmpty() const { return right <= left || bottom <= top; }
    BOOL IsRectNull() const { return left == 0 && right == 0 && top == 0 && bottom == 0; }
    void SetRectEmpty() { left = top = right = bottom = 0; }
    void SetRect(LONG l, LONG t, LONG r, LONG b) { left = l; top = t; right = r; bottom = b; }
    void OffsetRect(LONG x, LONG y) { left += x; right += x; top += y; bottom += y; }
    void DeflateRect(LONG x, LONG y) { left += x; top += y; right -= x; bottom -= y; }
    void InflateRect(LONG x, LONG y) { left -= x; top -= y; right += x; bottom += y; }
    CRect operator+(POINT p) const { return CRect(left + p.x, top + p.y, right + p.x, bottom + p.y); }
    BOOL IntersectRect(const RECT* a, const RECT* b) {
        if (!a || !b) return FALSE;
        left = std::max(a->left, b->left); top = std::max(a->top, b->top);
        right = std::min(a->right, b->right); bottom = std::min(a->bottom, b->bottom);
        return !IsRectEmpty();
    }
};

class CGdiObject : public CObject {
public:
    HGDIOBJ m_hObject = nullptr;
    BOOL DeleteObject() { m_hObject = nullptr; return TRUE; }
    HGDIOBJ GetSafeHandle() const { return this ? m_hObject : nullptr; }
};
class CFont : public CGdiObject {
public:
    const char* family = "Tahoma, sans-serif";
    int size = 11;
    bool bold = false;
    BOOL CreateFontIndirect(const LOGFONT*) { return TRUE; }
};
class CPen : public CGdiObject {
public:
    CPen() = default;
    CPen(int, int, COLORREF) {}
    BOOL CreatePen(int, int, COLORREF) { return TRUE; }
};
class CBrush : public CGdiObject {
public:
    CBrush() = default;
    CBrush(COLORREF) {}
    BOOL CreateSolidBrush(COLORREF) { return TRUE; }
};
class CBitmap : public CGdiObject {
public:
    BOOL LoadBitmap(UINT) { return FALSE; }
};

class CDC : public CObject {
    COLORREF m_textColor = 0;
    COLORREF m_bkColor = 0xFFFFFF;
    int m_bkMode = TRANSPARENT;
public:
    HDC m_hDC = this;
    HDC GetSafeHdc() const { return this ? const_cast<CDC*>(this) : nullptr; }
    void FillSolidRect(const RECT* r, COLORREF rgb);
    void FillSolidRect(int x, int y, int cx, int cy, COLORREF rgb) { CRect r(x, y, x + cx, y + cy); FillSolidRect(&r, rgb); }
    void Draw3dRect(const RECT* r, COLORREF tl, COLORREF br);
    int DrawText(const CString& s, RECT* r, UINT flags);
    CSize GetTextExtent(const CString& s) const;
    COLORREF SetTextColor(COLORREF c) { COLORREF o = m_textColor; m_textColor = c; return o; }
    COLORREF GetTextColor() const { return m_textColor; }
    COLORREF SetBkColor(COLORREF c) { COLORREF o = m_bkColor; m_bkColor = c; return o; }
    int SetBkMode(int m) { int o = m_bkMode; m_bkMode = m; return o; }
    CGdiObject* SelectObject(CGdiObject* p) { return p; }
    CFont* SelectObject(CFont* p) { return p; }
    CPen* SelectObject(CPen* p) { return p; }
    CBrush* SelectObject(CBrush* p) { return p; }
    CPoint MoveTo(int x, int y) { return CPoint(x, y); }
    BOOL LineTo(int, int) { return TRUE; }
    BOOL Rectangle(const RECT*) { return TRUE; }
    void DrawFocusRect(const RECT*) {}
};

class CMenu : public CObject {
public:
    HMENU m_hMenu = nullptr;
    BOOL LoadMenu(UINT) { return FALSE; }
    CMenu* GetSubMenu(int) { return nullptr; }
    BOOL TrackPopupMenu(UINT, int, int, CWnd*, const RECT* = nullptr) { return FALSE; }
};

class CCmdUI {
public:
    UINT m_nID = 0;
    UINT m_nIndex = 0;
    BOOL m_bEnableChanged = FALSE;
    BOOL m_bContinueRouting = FALSE;
    virtual void Enable(BOOL = TRUE) {}
    virtual void SetCheck(int = 1) {}
    virtual void SetRadio(BOOL = TRUE) {}
    virtual void SetText(LPCTSTR) {}
};

class CCmdTarget;
struct AFX_CMDHANDLERINFO {
    CCmdTarget* pTarget = nullptr;
    void (CCmdTarget::*pmf)() = nullptr;
};

class CCmdTarget : public CObject {
    DECLARE_DYNAMIC(CCmdTarget)
    DECLARE_MESSAGE_MAP()
public:
    // CCmdTarget::OnCmdMsg (cmdtarg.cpp): finds nID/nCode in this class's message map chain and calls the handler.
    virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo);
};

struct CPrintPreviewState {};
struct CPrintInfo {};
class CDataExchange { public: BOOL m_bSaveAndValidate = FALSE; };
class CArchive { public: BOOL IsStoring() const { return FALSE; } BOOL IsLoading() const { return TRUE; } };
class CFile : public CObject { public: enum { modeRead = 0, modeWrite = 1, modeCreate = 0x1000 }; };
class CException : public CObject {};
class CMemoryException : public CException {};
class CFileException : public CException {};
class CWaitCursor { public: CWaitCursor() {} ~CWaitCursor() {} };

class CWnd : public CCmdTarget {
    DECLARE_DYNCREATE(CWnd)
    DECLARE_MESSAGE_MAP()
public:
    HWND m_hWnd = this;
    CRect m_rect;
    CString m_windowText;
    BOOL m_visible = TRUE;
    HWND GetSafeHwnd() const { return this ? m_hWnd : nullptr; }
    virtual BOOL Create(LPCTSTR, LPCTSTR, DWORD, const RECT& r, CWnd*, UINT, void* = nullptr) { m_rect = r; return TRUE; }
    virtual BOOL CreateEx(DWORD, LPCTSTR, LPCTSTR, DWORD, const RECT& r, CWnd*, UINT, void* = nullptr) { m_rect = r; return TRUE; }
    virtual BOOL DestroyWindow() { m_hWnd = nullptr; return TRUE; }
    virtual BOOL PreCreateWindow(CREATESTRUCT&) { return TRUE; }
    virtual BOOL PreTranslateMessage(MSG*) { return FALSE; }
    virtual LRESULT WindowProc(UINT, WPARAM, LPARAM) { return 0; }
    virtual LRESULT DefWindowProc(UINT, WPARAM, LPARAM) { return 0; }
    LRESULT Default() { return 0; }
    virtual void PostNcDestroy() {}
    LRESULT SendMessage(UINT m, WPARAM w = 0, LPARAM l = 0) { return WindowProc(m, w, l); }
    // Queued like the Win32 thread message queue; AfxBrowserPumpMessages delivers them (WM_COMMAND through OnCmdMsg).
    BOOL PostMessage(UINT m, WPARAM w = 0, LPARAM l = 0);
    // <winuser.h> maps PostMessage to PostMessageA under the ANSI build the 2008 client uses.
    BOOL PostMessageA(UINT m, WPARAM w = 0, LPARAM l = 0) { return PostMessage(m, w, l); }
    BOOL ShowWindow(int cmd) { m_visible = (cmd != SW_HIDE); return TRUE; }
    BOOL IsWindowVisible() const { return m_visible; }
    BOOL EnableWindow(BOOL = TRUE) { return TRUE; }
    void Invalidate(BOOL = TRUE) {}
    void InvalidateRect(const RECT*, BOOL = TRUE) {}
    void UpdateWindow() {}
    void RedrawWindow(const RECT* = nullptr, HRGN = nullptr, UINT = 0) {}
    void GetClientRect(RECT* r) const { if (r) *r = CRect(0, 0, m_rect.Width(), m_rect.Height()); }
    void GetWindowRect(RECT* r) const { if (r) *r = m_rect; }
    void MoveWindow(int x, int y, int w, int h, BOOL = TRUE) { m_rect.SetRect(x, y, x + w, y + h); }
    void MoveWindow(const RECT* r, BOOL = TRUE) { if (r) m_rect = *r; }
    BOOL SetWindowPos(const CWnd*, int x, int y, int cx, int cy, UINT) { m_rect.SetRect(x, y, x + cx, y + cy); return TRUE; }
    void SetWindowText(LPCTSTR s) { m_windowText = s ? s : ""; }
    void GetWindowText(CString& s) const { s = m_windowText; }
    CWnd* GetParent() const { return nullptr; }
    CWnd* SetFocus() { return this; }
    CWnd* SetCapture() { return this; }
    UINT_PTR SetTimer(UINT_PTR id, UINT, void* = nullptr) { return id; }
    BOOL KillTimer(UINT_PTR) { return TRUE; }
    void ClientToScreen(POINT*) const {}
    void ClientToScreen(RECT*) const {}
    void ScreenToClient(POINT*) const {}
    void ScreenToClient(RECT*) const {}
    DWORD GetStyle() const { return WS_VISIBLE; }
    DWORD GetExStyle() const { return 0; }
    BOOL ModifyStyle(DWORD, DWORD, UINT = 0) { return TRUE; }
    BOOL ModifyStyleEx(DWORD, DWORD, UINT = 0) { return TRUE; }
    int MessageBox(LPCTSTR t, LPCTSTR c = nullptr, UINT u = MB_OK) { return MessageBoxA(m_hWnd, t, c, u); }
    void OnDestroy() {}
    void OnClose() {}
    void OnPaint() {}
    void OnActivate(UINT, CWnd*, BOOL) {}
    void OnActivateApp(BOOL, DWORD) {}
    void OnGetMinMaxInfo(MINMAXINFO*) {}
    void OnWindowPosChanging(WINDOWPOS*) {}
    int OnCreate(LPCREATESTRUCT) { return 0; }
    // No non-client area in the browser: the window rect is the client rect.
    virtual void CalcWindowRect(RECT*, UINT = 0) {}
};
// Win32 GetWindowRect on this runtime's HWND (the CWnd itself, m_hWnd = this).
inline BOOL GetWindowRect(HWND h, RECT* r) { if (!h || !r) return FALSE; static_cast<const CWnd*>(h)->GetWindowRect(r); return TRUE; }

class CClientDC : public CDC { public: explicit CClientDC(CWnd*) {} };
class CPaintDC : public CDC { public: explicit CPaintDC(CWnd*) {} PAINTSTRUCT m_ps{}; };

class CDocument : public CCmdTarget {
    DECLARE_DYNCREATE(CDocument)
    DECLARE_MESSAGE_MAP()
public:
    CString m_strTitle;
    CString m_strPathName;
    BOOL m_bModified = FALSE;
    virtual BOOL OnNewDocument() { return TRUE; }
    virtual BOOL OnOpenDocument(LPCTSTR) { return TRUE; }
    virtual BOOL OnSaveDocument(LPCTSTR) { return TRUE; }
    virtual void OnCloseDocument() {}
    virtual void DeleteContents() {}
    virtual void SetTitle(LPCTSTR s) { m_strTitle = s ? s : ""; }
    const CString& GetTitle() const { return m_strTitle; }
    const CString& GetPathName() const { return m_strPathName; }
    BOOL IsModified() const { return m_bModified; }
    void SetModifiedFlag(BOOL b = TRUE) { m_bModified = b; }
    void UpdateAllViews(class CView*, LPARAM = 0, CObject* = nullptr) {}
};

class CView : public CWnd {
    DECLARE_DYNAMIC(CView)
    DECLARE_MESSAGE_MAP()
public:
    CDocument* m_pDocument = nullptr;
    CDocument* GetDocument() const { return m_pDocument; }
    virtual void OnDraw(CDC*) = 0;
    virtual void OnInitialUpdate() {}
    virtual void OnUpdate(CView*, LPARAM, CObject*) {}
    virtual void OnActivateView(BOOL, CView*, CView*) {}
};
class CScrollView : public CView { DECLARE_DYNAMIC(CScrollView) public: void OnDraw(CDC*) override {} };

class CControlBar : public CWnd { DECLARE_DYNAMIC(CControlBar) public: void EnableDocking(DWORD) {} };
class CToolBar : public CControlBar { DECLARE_DYNCREATE(CToolBar) };
class CStatusBar : public CControlBar { DECLARE_DYNCREATE(CStatusBar) public: BOOL SetIndicators(const UINT*, int) { return TRUE; } BOOL SetPaneText(int, LPCTSTR, BOOL = TRUE) { return TRUE; } };
class CSplitterWnd : public CWnd { DECLARE_DYNCREATE(CSplitterWnd) };

class CFrameWnd : public CWnd {
    DECLARE_DYNCREATE(CFrameWnd)
    DECLARE_MESSAGE_MAP()
public:
    virtual void OnSetPreviewMode(BOOL, CPrintPreviewState*) {}
    virtual void RecalcLayout(BOOL = TRUE) {}
    void EnableDocking(DWORD) {}
    void DockControlBar(CControlBar*, UINT = 0, const RECT* = nullptr) {}
    CView* GetActiveView() const { return nullptr; }
    CDocument* GetActiveDocument() { return nullptr; }
    void SetMessageText(LPCTSTR) {}
};
class CMDIFrameWnd : public CFrameWnd {
    DECLARE_DYNCREATE(CMDIFrameWnd)
    DECLARE_MESSAGE_MAP()
public:
    HWND m_hWndMDIClient = nullptr;
    class CMDIChildWnd* MDIGetActive(BOOL* = nullptr) const { return nullptr; }
};
class CMDIChildWnd : public CFrameWnd { DECLARE_DYNCREATE(CMDIChildWnd) DECLARE_MESSAGE_MAP() };

class CDialog : public CWnd {
    DECLARE_DYNAMIC(CDialog)
    DECLARE_MESSAGE_MAP()
public:
    CDialog() = default;
    explicit CDialog(UINT, CWnd* = nullptr) {}
    virtual INT_PTR DoModal() { return IDCANCEL; }
    virtual BOOL OnInitDialog() { return TRUE; }
    virtual void DoDataExchange(CDataExchange*) {}
    virtual void OnOK() {}
    virtual void OnCancel() {}
    void EndDialog(int) {}
};

class CDocTemplate : public CCmdTarget { DECLARE_DYNAMIC(CDocTemplate) };
class CMultiDocTemplate : public CDocTemplate {
    DECLARE_DYNAMIC(CMultiDocTemplate)
public:
    CMultiDocTemplate(UINT, CRuntimeClass*, CRuntimeClass*, CRuntimeClass*) {}
};
class CSingleDocTemplate : public CDocTemplate {
    DECLARE_DYNAMIC(CSingleDocTemplate)
public:
    CSingleDocTemplate(UINT, CRuntimeClass*, CRuntimeClass*, CRuntimeClass*) {}
};

class CWinThread : public CCmdTarget {
    DECLARE_DYNAMIC(CWinThread)
public:
    CWnd* m_pMainWnd = nullptr;
    virtual BOOL InitInstance() { return TRUE; }
    virtual int ExitInstance() { return 0; }
    virtual BOOL OnIdle(LONG) { return FALSE; }
};

enum {
    ID_FILE_NEW = 0xE100, ID_FILE_OPEN = 0xE101, ID_FILE_CLOSE = 0xE102,
    ID_FILE_SAVE = 0xE103, ID_FILE_SAVE_AS = 0xE104, ID_FILE_PRINT_SETUP = 0xE106,
    ID_FILE_PRINT = 0xE107, ID_APP_ABOUT = 0xE140, ID_APP_EXIT = 0xE141
};

class CWinApp : public CWinThread {
    DECLARE_DYNAMIC(CWinApp)
    DECLARE_MESSAGE_MAP()
public:
    LPCSTR m_pszAppName = "Roblox";
    LPCSTR m_lpCmdLine = "";
    int m_nCmdShow = SW_SHOW;
    HINSTANCE m_hInstance = nullptr;
    explicit CWinApp(LPCTSTR lpszAppName = nullptr) { if (lpszAppName) m_pszAppName = lpszAppName; }
    virtual int Run() { return 0; }
    virtual BOOL OnCmdMsg(UINT, int, void*, AFX_CMDHANDLERINFO*) override { return FALSE; }
    void OnFileNew() {}
    void OnFileOpen() {}
    void OnFilePrintSetup() {}
    void AddDocTemplate(CDocTemplate*) {}
    CString GetProfileString(LPCTSTR, LPCTSTR, LPCTSTR def = "") { return CString(def); }
    UINT GetProfileInt(LPCTSTR, LPCTSTR, int def = 0) { return (UINT)def; }
    BOOL WriteProfileString(LPCTSTR, LPCTSTR, LPCTSTR) { return TRUE; }
    BOOL WriteProfileInt(LPCTSTR, LPCTSTR, int) { return TRUE; }
};

struct _AFX_THREAD_STATE {
    MSG m_lastSentMsg{};
    CWinThread* m_pCurrentWinThread = nullptr;
    CFrameWnd* m_pRoutingFrame = nullptr;
};
inline _AFX_THREAD_STATE* AfxGetThreadState() { static _AFX_THREAD_STATE s; return &s; }

CWinApp* AfxGetApp();
CWnd* AfxGetMainWnd();
inline HINSTANCE AfxGetInstanceHandle() { return nullptr; }
inline HINSTANCE AfxGetResourceHandle() { return nullptr; }
inline int AfxMessageBox(LPCTSTR text, UINT type = MB_OK, UINT = 0) { return MessageBoxA(nullptr, text, "Roblox", type); }
