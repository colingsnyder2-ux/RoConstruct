#pragma once
// Browser Codejock XTToolkitPro 11.2.2 compatibility layer for 2008 Roblox Studio UI classes in WebAssembly.
#include "afxcmn.h"

enum XTPBarPosition { xtpBarTop = 0, xtpBarBottom = 1, xtpBarLeft = 2, xtpBarRight = 3, xtpBarFloating = 4, xtpBarPopup = 5 };
enum XTPBarType { xtpBarTypeMenuBar = 0, xtpBarTypeNormal = 1, xtpBarTypePopup = 2 };
enum XTPControlType {
    xtpControlError = 0, xtpControlButton = 1, xtpControlPopup = 2, xtpControlButtonPopup = 3,
    xtpControlSplitButtonPopup = 4, xtpControlComboBox = 5, xtpControlEdit = 6, xtpControlCustom = 7,
    xtpControlLabel = 8, xtpControlCheckBox = 9, xtpControlGallery = 10, xtpControlRadioButton = 11
};
enum XTPButtonStyle {
    xtpButtonUndefined = -1, xtpButtonAutomatic = 0, xtpButtonCaption = 1, xtpButtonIcon = 2,
    xtpButtonIconAndCaption = 3, xtpButtonIconAndCaptionBelow = 4, xtpButtonCaptionAndDescription = 5
};
enum XTPDockingPaneDirection {
    xtpPaneDockLeft = 0, xtpPaneDockRight = 1, xtpPaneDockTop = 2, xtpPaneDockBottom = 3
};
enum XTPPaintTheme {
    xtpThemeOffice2000 = 0, xtpThemeOfficeXP = 1, xtpThemeOffice2003 = 2, xtpThemeNativeWinXP = 3, xtpThemeWhidbey = 4
};

class CXTPCommandBar;
class CXTPCommandBars;
class CXTPControl;
class CXTPControls;
class CXTPToolBar;
class CXTPMenuBar;
class CXTPPopupBar;
class CXTPPropExchange;

struct XTP_COMMANDBARS_PROPEXCHANGE_PARAM { BOOL bSerializeControls = TRUE; BOOL bSaveOnlyCustomized = TRUE; BOOL bSaveOriginalControls = TRUE; BOOL bLoadSilent = FALSE; };
class CXTPShortcutManager { public: void DoPropExchange(CXTPPropExchange*) {} };
struct CXTPCommandBarsOptions {
    void DoPropExchange(CXTPPropExchange*, BOOL = FALSE) {}
    BOOL bAlwaysShowFullMenus = TRUE;
    BOOL bToolBarAccelTips = TRUE;
    BOOL bShowExpandButtonAlways = TRUE;
    BOOL bLargeIcons = FALSE;
    BOOL bShowTextBelowIcons = FALSE;
    CSize szIcons{16, 16};
    CSize szLargeIcons{24, 24};
};

class CXTPPaintManager : public CObject {
public:
    static void SetTheme(XTPPaintTheme) {}
    virtual void Triangle(CDC*, CPoint, CPoint, CPoint, COLORREF) {}
    virtual void DrawShadedRect(CDC*, CRect) {}
};

class CXTPImageManager : public CObject {
public:
    BOOL SetIcons(UINT, UINT* = nullptr, int = 0, CSize = CSize(0, 0)) { return TRUE; }
    BOOL SetIcon(HICON, UINT) { return TRUE; }
};

#define DECLARE_XTP_CONTROL(class_name) DECLARE_DYNCREATE(class_name)
#define IMPLEMENT_XTP_CONTROL(class_name, base_class_name) IMPLEMENT_DYNCREATE(class_name, base_class_name)
#define DECLARE_XTP_COMMANDBAR(class_name) DECLARE_DYNCREATE(class_name)
#define IMPLEMENT_XTP_COMMANDBAR(class_name, base_class_name) IMPLEMENT_DYNCREATE(class_name, base_class_name)

class CXTPControl : public CCmdTarget {
    DECLARE_DYNCREATE(CXTPControl)
public:
    int m_nId = 0;
    int m_nIndex = 0;
    CString m_strCaption;
    CString m_strTooltip;
    BOOL m_bEnabled = TRUE;
    BOOL m_bVisible = TRUE;
    BOOL m_bHidden = FALSE;
    BOOL m_bChecked = FALSE;
    BOOL m_bBeginGroup = FALSE;
    CRect m_rcControl;
    CXTPCommandBar* m_pParent = nullptr;
    int GetID() const { return m_nId; }
    void SetID(int id) { m_nId = id; }
    CString GetCaption() const { return m_strCaption; }
    void SetCaption(LPCTSTR s) { m_strCaption = s ? s : ""; }
    void SetTooltip(LPCTSTR s) { m_strTooltip = s ? s : ""; }
    void SetEnabled(BOOL b) { m_bEnabled = b; }
    BOOL GetEnabled() const { return m_bEnabled; }
    void SetVisible(BOOL b) { m_bVisible = b; }
    BOOL IsVisible() const { return m_bVisible; }
    void SetChecked(BOOL b) { m_bChecked = b; }
    BOOL GetChecked() const { return m_bChecked; }
    void SetBeginGroup(BOOL b) { m_bBeginGroup = b; }
    void SetFlags(DWORD) {}
    virtual void OnExecute() {}
};

class CXTPControlButton : public CXTPControl { DECLARE_DYNCREATE(CXTPControlButton) };
class CXTPControlPopup : public CXTPControl {
    DECLARE_DYNCREATE(CXTPControlPopup)
public:
    CXTPCommandBar* m_pCommandBar = nullptr;
    CXTPCommandBar* GetCommandBar() const { return m_pCommandBar; }
};
class CXTPControlPopupColor : public CXTPControlPopup {
    DECLARE_DYNCREATE(CXTPControlPopupColor)
public:
    COLORREF m_clr = 0;
    void SetColor(COLORREF c) { m_clr = c; }
    COLORREF GetColor() const { return m_clr; }
};

class CXTPControls : public CCmdTarget {
    DECLARE_DYNCREATE(CXTPControls)
public:
    std::vector<CXTPControl*> m_items;
    int GetCount() const { return (int)m_items.size(); }
    CXTPControl* GetAt(int i) const { return (i >= 0 && i < (int)m_items.size()) ? m_items[i] : nullptr; }
    CXTPControl* Add(XTPControlType, int id, LPCTSTR caption = nullptr, int = -1, BOOL = FALSE) {
        auto* c = new CXTPControlButton;
        c->m_nId = id;
        c->m_strCaption = caption ? caption : "";
        c->m_nIndex = (int)m_items.size();
        m_items.push_back(c);
        return c;
    }
    CXTPControl* FindControl(int id) const {
        for (auto* c : m_items) if (c && c->m_nId == id) return c;
        return nullptr;
    }
    void RemoveAll() { m_items.clear(); }
};

class CXTPCommandBar : public CWnd {
    DECLARE_DYNCREATE(CXTPCommandBar)
public:
    static UINT s_nExpandDelay;
    CString m_strTitle;
    UINT m_nBarID = 0;
    XTPBarPosition m_barPosition = xtpBarTop;
    DWORD m_dwFlags = 0;
    CXTPControls m_controls;
    CXTPControls* GetControls() { return &m_controls; }
    void SetTitle(LPCTSTR s) { m_strTitle = s ? s : ""; }
    CString GetTitle() const { return m_strTitle; }
    void SetBarID(UINT id) { m_nBarID = id; }
    UINT GetBarID() const { return m_nBarID; }
    void SetFlags(DWORD add, DWORD remove = 0) { m_dwFlags = (m_dwFlags | add) & ~remove; }
    void EnableDocking(DWORD) {}
    void SetVisible(BOOL b) { m_visible = b; }
    BOOL IsVisible() const { return m_visible; }
    void SetCloseable(BOOL) {}
    void EnableCustomization(BOOL) {}
    void SetIconSize(CSize) {}
    virtual BOOL LoadToolBar(UINT nIDResource, BOOL bLoadIcons = TRUE);
};

class CXTPToolBar : public CXTPCommandBar { DECLARE_DYNCREATE(CXTPToolBar) };
class CXTPMenuBar : public CXTPToolBar { DECLARE_DYNCREATE(CXTPMenuBar) };
class CXTPPopupBar : public CXTPCommandBar { DECLARE_DYNCREATE(CXTPPopupBar) };

class CXTPCommandBars : public CCmdTarget {
    DECLARE_DYNCREATE(CXTPCommandBars)
public:
    CWnd* m_pSite = nullptr;
    CXTPCommandBarsOptions m_options;
    CXTPImageManager m_imageManager;
    CXTPMenuBar* m_pMenuBar = nullptr;
    std::vector<CXTPToolBar*> m_bars;
    std::vector<UINT> m_hiddenCommands;

    static CXTPCommandBars* CreateCommandBars();
    void SetSite(CWnd* p) { m_pSite = p; }
    CWnd* GetSite() const { return m_pSite; }
    CXTPCommandBarsOptions* GetCommandBarsOptions() { return &m_options; }
    CXTPImageManager* GetImageManager() { return &m_imageManager; }
    virtual CXTPMenuBar* SetMenu(LPCTSTR strName, UINT nID);
    virtual CXTPToolBar* Add(LPCTSTR strName, XTPBarPosition barPosition, CRuntimeClass* pToolbarClass = nullptr);
    virtual CXTPToolBar* AddCustomBar(LPCTSTR caption, UINT id, BOOL tearOff = FALSE);
    void HideCommands(const UINT* pCommands, int nCount);
    CXTPToolBar* GetToolBar(UINT nID) const {
        for (auto* b : m_bars) if (b && b->m_nBarID == nID) return b;
        return nullptr;
    }
    int GetCount() const { return (int)m_bars.size(); }
    CXTPToolBar* GetAt(int i) const { return (i >= 0 && i < (int)m_bars.size()) ? m_bars[i] : nullptr; }
    CXTPControl* FindControl(XTPControlType, int id, BOOL = TRUE, BOOL = FALSE) const {
        for (auto* b : m_bars) if (auto* c = b->GetControls()->FindControl(id)) return c;
        return nullptr;
    }
    void SetTheme(XTPPaintTheme) {}
    void EnableCustomization(BOOL) {}
    void DoPropExchange(CXTPPropExchange*, XTP_COMMANDBARS_PROPEXCHANGE_PARAM* = nullptr) {}
    CXTPShortcutManager* GetShortcutManager() { return &m_shortcuts; }
    CXTPShortcutManager m_shortcuts;
    void RemoveAll() { m_bars.clear(); m_pMenuBar = nullptr; }
    void RecalcFrameLayout(BOOL = FALSE) {}
};

template <class TBase>
class CXTPFrameWndBase : public TBase {
public:
    CXTPCommandBars* m_pCommandBars = nullptr;
    BOOL InitCommandBars(CRuntimeClass* pClass = nullptr) {
        m_pCommandBars = pClass ? static_cast<CXTPCommandBars*>(pClass->CreateObject()) : CXTPCommandBars::CreateCommandBars();
        if (m_pCommandBars) m_pCommandBars->SetSite(this);
        return m_pCommandBars != nullptr;
    }
    CXTPCommandBars* GetCommandBars() const { return m_pCommandBars; }
    void DockRightOf(CXTPToolBar*, CXTPToolBar*) {}
};
class CXTPMDIFrameWnd : public CXTPFrameWndBase<CMDIFrameWnd> { DECLARE_DYNCREATE(CXTPMDIFrameWnd) DECLARE_MESSAGE_MAP() };
class CXTPFrameWnd : public CXTPFrameWndBase<CFrameWnd> { DECLARE_DYNCREATE(CXTPFrameWnd) DECLARE_MESSAGE_MAP() };
struct NMXTPCONTROL { NMHDR hdr; CXTPControl* pControl = nullptr; };

class CXTPPropExchange : public CObject {
public:
    BOOL IsLoading() const { return FALSE; }
    BOOL IsStoring() const { return TRUE; }
    CXTPPropExchange* GetSection(LPCTSTR) { return this; }
};
// The browser has no IDE layout file: an XML node that never loads and saves nothing.
class CXTPPropExchangeXMLNode : public CXTPPropExchange {
public:
    CXTPPropExchangeXMLNode(BOOL, CXTPPropExchangeXMLNode*, LPCTSTR) {}
    BOOL OnBeforeExchange() { return TRUE; }
    BOOL LoadFromFile(LPCTSTR) { return FALSE; }
    void SaveToFile(LPCTSTR, BOOL = TRUE) {}
};
class CXTPPropExchangeSection {
    CXTPPropExchange* section;
public:
    explicit CXTPPropExchangeSection(CXTPPropExchange* px) : section(px) {}
    CXTPPropExchange* operator->() const { return section; }
    operator CXTPPropExchange*() const { return section; }
    CXTPPropExchange* operator&() const { return section; }
};


class CXTPDockingPaneBase : public CCmdTarget {};
class CXTPDockingPane : public CXTPDockingPaneBase {
public:
    UINT m_nID = 0;
    CString m_strTitle;
    CWnd* m_pChild = nullptr;
    UINT GetID() const { return m_nID; }
    void SetTitle(LPCTSTR s) { m_strTitle = s ? s : ""; }
    void Attach(CWnd* w) { m_pChild = w; }
    void Select() {}
    void SetFocus() {}
    void Close() {}
    void Hide() {}
};

class CXTPDockingPaneManager : public CWnd {
public:
    std::vector<CXTPDockingPane*> m_panes;
    void InstallDockingPanes(CWnd*) {}
    void SetTheme(int) {}
    CXTPDockingPane* CreatePane(UINT id, CRect, XTPDockingPaneDirection, CXTPDockingPane* = nullptr) {
        auto* p = new CXTPDockingPane; p->m_nID = id; m_panes.push_back(p); return p;
    }
    CXTPDockingPane* FindPane(UINT id) const {
        for (auto* p : m_panes) if (p && p->m_nID == id) return p;
        return nullptr;
    }
    void ShowPane(UINT, BOOL = TRUE) {}
    void ShowPane(CXTPDockingPane*, BOOL = TRUE) {}
    void DockPane(CXTPDockingPane*, XTPDockingPaneDirection, CXTPDockingPaneBase* = nullptr) {}
    void ClosePane(UINT) {}
    void ClosePane(CXTPDockingPane*) {}
    void HidePane(UINT) {}
    void HidePane(CXTPDockingPane*) {}
    BOOL IsPaneClosed(UINT) const { return FALSE; }
    BOOL IsPaneHidden(UINT) const { return FALSE; }
    void DoPropExchange(CXTPPropExchange*) {}
    void DestroyAll() { m_panes.clear(); }
};

class CXTPTabClientWnd : public CWnd {
public:
    BOOL Attach(CMDIFrameWnd*, BOOL = TRUE) { return TRUE; }
    void EnableToolTips(BOOL = TRUE) {}
    void ShowWorkspace(BOOL = TRUE) {}
    void Detach() {}
};
class CXTSplitterWnd : public CSplitterWnd {};
class CXTWindowPos : public WINDOWPLACEMENT { public: CXTWindowPos() : WINDOWPLACEMENT() {} BOOL LoadWindowPos(CWnd*, LPCTSTR = nullptr, LPCTSTR = nullptr) { return FALSE; } BOOL SaveWindowPos(CWnd*, LPCTSTR = nullptr, LPCTSTR = nullptr) { return TRUE; } };
// XTP multi-monitor helper: the browser's only monitor is the screen (BrowserMfcCompat.cpp).
class CXTPMultiMonitor { public: CRect GetScreenArea(const CWnd*); };
CXTPMultiMonitor* XTPMultiMonitor();
class CXTThemeManager { public: void SetTheme(int) {} };
class CXTPStatusBar : public CStatusBar {};
class CXTCaption : public CWnd {};
class CXTTreeCtrl : public CTreeCtrl {};
class CXTTreeView : public CTreeView {};
class CXTLogFont : public LOGFONT {};
class CXTColorPopup : public CWnd {};
class CXTColorPicker : public CButton {};

class CXTPPropertyGridItem : public CCmdTarget {
public:
    CString m_strCaption, m_strValue;
    UINT m_nID = 0;
    BOOL m_bReadOnly = FALSE;
    CXTPPropertyGridItem() = default;
    CXTPPropertyGridItem(LPCTSTR caption, LPCTSTR value = "") : m_strCaption(caption ? caption : ""), m_strValue(value ? value : "") {}
    CXTPPropertyGridItem(UINT id, LPCTSTR value = "") : m_strValue(value ? value : ""), m_nID(id) {}
    virtual void SetValue(CString v) { m_strValue = v; }
    virtual CString GetValue() const { return m_strValue; }
    CString GetCaption() const { return m_strCaption; }
    void SetDescription(LPCTSTR) {}
    void SetReadOnly(BOOL b = TRUE) { m_bReadOnly = b; }
    BOOL IsReadOnly() const { return m_bReadOnly; }
    void Expand() {}
    void Collapse() {}
    CXTPPropertyGridItem* AddChildItem(CXTPPropertyGridItem* item) { return item; }
};
class CXTPPropertyGridItemCategory : public CXTPPropertyGridItem { public: using CXTPPropertyGridItem::CXTPPropertyGridItem; };
class CXTPPropertyGridItemBool : public CXTPPropertyGridItem { public: using CXTPPropertyGridItem::CXTPPropertyGridItem; };
class CXTPPropertyGridItemNumber : public CXTPPropertyGridItem { public: using CXTPPropertyGridItem::CXTPPropertyGridItem; };
class CXTPPropertyGridItemDouble : public CXTPPropertyGridItem { public: using CXTPPropertyGridItem::CXTPPropertyGridItem; };
class CXTPPropertyGridItemEnum : public CXTPPropertyGridItem { public: using CXTPPropertyGridItem::CXTPPropertyGridItem; };
class CXTPPropertyGridItemColor : public CXTPPropertyGridItem { public: using CXTPPropertyGridItem::CXTPPropertyGridItem; };
class CXTPPropertyGrid : public CWnd {
public:
    BOOL Create(const RECT& r, CWnd* p, UINT id) { m_rect = r; return TRUE; }
    CXTPPropertyGridItem* AddCategory(LPCTSTR s) { return new CXTPPropertyGridItemCategory(s); }
    void ResetContent() {}
    void SetTheme(int) {}
    void ShowToolBar(BOOL = TRUE) {}
    void ShowHelp(BOOL = TRUE) {}
    void HighlightChangedItems(BOOL = TRUE) {}
};
class CXTPPropertyGridView : public CWnd {};
class CXTPReportColumn : public CCmdTarget {};
class CXTPReportRecord : public CCmdTarget {};
class CXTPReportRecords : public CCmdTarget {};
class CXTPReportRow : public CCmdTarget {};
class CXTPReportRows : public CCmdTarget {};
class CXTPReportRecordItem : public CCmdTarget {};
class CXTPReportRecordItemText : public CXTPReportRecordItem {};
class CXTPReportControl : public CWnd {};
class CXTPReportView : public CView { public: CXTPReportControl m_report; CXTPReportControl& GetReportCtrl() { return m_report; } void OnDraw(CDC*) override {} };
