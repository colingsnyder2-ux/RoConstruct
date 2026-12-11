// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /MD
typedef int BOOL; typedef unsigned int UINT; typedef unsigned long DWORD; typedef long LONG;
typedef unsigned int WPARAM; typedef long LPARAM; typedef long LRESULT;
struct HWND__ { int unused; }; typedef HWND__* HWND;
#define PASCAL __stdcall
#define FALSE 0
#define PM_REMOVE 1
#define PM_NOYIELD 2
typedef struct tagPOINT { LONG x; LONG y; } POINT;
typedef struct tagSIZE { LONG cx; LONG cy; } SIZE;
typedef struct tagRECT { LONG left; LONG top; LONG right; LONG bottom; } RECT;
typedef struct tagMSG { HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; } MSG;
extern "C" {
__declspec(dllimport) HWND __stdcall GetCapture(void);
__declspec(dllimport) HWND __stdcall SetCapture(HWND);
__declspec(dllimport) BOOL __stdcall ReleaseCapture(void);
__declspec(dllimport) BOOL __stdcall GetCursorPos(POINT*);
__declspec(dllimport) BOOL __stdcall PeekMessageA(MSG*, HWND, UINT, UINT, UINT);
__declspec(dllimport) BOOL __stdcall GetMessageA(MSG*, HWND, UINT, UINT);
__declspec(dllimport) LRESULT __stdcall DispatchMessageA(const MSG*);
}
class CSize : public tagSIZE {
public:
    CSize() throw() {}
    CSize(int initCX, int initCY) throw() { cx = initCX; cy = initCY; }
    void operator+=(SIZE size) throw() { cx += size.cx; cy += size.cy; }
};
class CPoint : public tagPOINT {
public:
    CPoint() throw() {}
    CPoint(int initX, int initY) throw() { x = initX; y = initY; }
    CPoint(POINT initPt) throw() { *(POINT*)this = initPt; }
    BOOL operator!=(POINT point) const throw() { return (x != point.x || y != point.y); }
    CSize operator-(POINT point) const throw() { return CSize(x - point.x, y - point.y); }
};
class CRect : public tagRECT {
public:
    int Height() const throw() { return bottom - top; }
};
class CWnd {
public:
    virtual ~CWnd();
    char pad4[0x1c];
    HWND m_hWnd;
    static CWnd* PASCAL FromHandle(HWND hWnd);
    CWnd* SetCapture() { return CWnd::FromHandle(::SetCapture(m_hWnd)); }
};
void __stdcall AfxPostQuitMessage(int nExitCode);
class CXTPControl {
public:
    virtual ~CXTPControl();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual void c6();
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13();
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18();
    virtual void c19();
    virtual void c20();
    virtual void c21();
    virtual void c22();
    virtual void c23();
    virtual void c24();
    virtual void c25();
    virtual void c26();
    virtual void c27();
    virtual void c28();
    virtual void c29();
    virtual void c30();
    virtual void c31();
    virtual void c32();
    virtual void c33();
    virtual void c34();
    virtual void c35();
    virtual void c36();
    virtual void c37();
    virtual void c38();
    virtual void c39();
    virtual void c40();
    virtual void c41();
    virtual void c42();
    virtual void c43();
    virtual void c44();
    virtual void c45();
    virtual void c46();
    virtual void c47();
    virtual void SetWidth(int nWidth);
    virtual void SetHeight(int nHeight);
    virtual void c50();
    virtual void c51();
    virtual void c52();
    virtual void c53();
    virtual void c54();
    virtual void c55();
    virtual void c56();
    virtual void c57();
    virtual void c58();
    virtual void c59();
    virtual void c60();
    virtual void c61();
    virtual void c62();
    virtual void c63();
    virtual void c64();
    virtual void c65();
    virtual void c66();
    virtual void c67();
    virtual void c68();
    virtual void c69();
    virtual void c70();
    virtual int GetCustomizeMinWidth() const;
    virtual int GetCustomizeMinHeight() const;
    char pad[0xbc];
    CRect m_rcControl;
    char pad2[0x90];
    int m_nWidth;
    int GetWidth() const { return m_nWidth; }
    CRect GetRect() const { return m_rcControl; }
};
class CXTPControls {
public:
    CXTPControl* FindControl(int type, int nId, BOOL bVisible, BOOL bRecursive) const;
};
class CXTPPopupBar : public CWnd {
public:
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual void b8();
    virtual void b9();
    virtual void b10();
    virtual void b11();
    virtual void b12();
    virtual void b13();
    virtual void b14();
    virtual void b15();
    virtual void b16();
    virtual void b17();
    virtual void b18();
    virtual void b19();
    virtual void b20();
    virtual void b21();
    virtual void b22();
    virtual void b23();
    virtual void b24();
    virtual void b25();
    virtual void b26();
    virtual void b27();
    virtual void b28();
    virtual void b29();
    virtual void b30();
    virtual void b31();
    virtual void b32();
    virtual void b33();
    virtual void b34();
    virtual void b35();
    virtual void b36();
    virtual void b37();
    virtual void b38();
    virtual void b39();
    virtual void b40();
    virtual void b41();
    virtual void b42();
    virtual void b43();
    virtual void b44();
    virtual void b45();
    virtual void b46();
    virtual void b47();
    virtual void b48();
    virtual void b49();
    virtual void b50();
    virtual void b51();
    virtual void b52();
    virtual void b53();
    virtual void b54();
    virtual void b55();
    virtual void b56();
    virtual void b57();
    virtual void b58();
    virtual void b59();
    virtual void b60();
    virtual void b61();
    virtual void b62();
    virtual void b63();
    virtual void b64();
    virtual void b65();
    virtual void b66();
    virtual void b67();
    virtual void b68();
    virtual void b69();
    virtual void b70();
    virtual void b71();
    virtual void b72();
    virtual void b73();
    virtual void b74();
    virtual void b75();
    virtual void b76();
    virtual void b77();
    virtual void b78();
    virtual void b79();
    virtual void b80();
    virtual void b81();
    virtual void b82();
    virtual void b83();
    virtual BOOL SetSelected(int nSelected, BOOL bKeyboard = FALSE);
    char pad24[0xd8];
    CXTPControls* m_pControls;
    char pad100[0xd4];
    int m_bResizable;
    CXTPControls* GetControls() const { return m_pControls; }
    BOOL SetPopuped(int nPopuped, BOOL bKeyboard = FALSE);
    void RecalcSizeLayout();
    void TrackResize();
};
void CXTPPopupBar::TrackResize()
{
	if (::GetCapture() != 0)
		return;
	CXTPControl* pControl = GetControls()->FindControl(10, -1, 1, 0);
	if (!pControl)
		return;
	CSize szControl(pControl->GetWidth(), pControl->GetRect().Height());
	CSize szControlInit = szControl;
	CSize szControlMin(pControl->GetCustomizeMinWidth(), pControl->GetCustomizeMinHeight());
	SetPopuped(-1);
	SetSelected(-1);
	BOOL bResizeWidth = m_bResizable & 1;
	BOOL bResizeHeight = m_bResizable & 2;
	SetCapture();
	CPoint pt(0, 0);
	GetCursorPos(&pt);
	while (::GetCapture() == m_hWnd)
	{
		MSG msg;
		while (::PeekMessageA(&msg, 0, 0x000F, 0x000F, PM_REMOVE | PM_NOYIELD))
		{
			DispatchMessageA(&msg);
		}
		if (!::GetMessageA(&msg, 0, 0, 0))
		{
			AfxPostQuitMessage((int)msg.wParam);
			break;
		}
		if (msg.message == 0x0202)
			break;
		else if (msg.message == 0x0200 && pt != msg.pt)
		{
			szControl += CPoint(msg.pt) - pt;
			if (bResizeWidth) pControl->SetWidth((((szControl.cx) > (szControlMin.cx)) ? (szControl.cx) : (szControlMin.cx)));
			if (bResizeHeight) pControl->SetHeight((((szControl.cy) > (szControlMin.cy)) ? (szControl.cy) : (szControlMin.cy)));
			RecalcSizeLayout();
			pt = msg.pt;
		}
		else if (msg.message == 0x0100)
		{
			if (msg.wParam == 0x1B)
			{
				if (bResizeWidth) pControl->SetWidth(szControlInit.cx);
				if (bResizeHeight) pControl->SetHeight(szControlInit.cy);
				RecalcSizeLayout();
				break;
			}
		}
		else
			DispatchMessageA(&msg);
	}
	ReleaseCapture();
}