// CRobloxView.h
// The 3D view window and its render settings.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "CRobloxDoc.h"
#include "CWebToolbox.h"
#include <afxwin.h>

class CChatPrompt;
namespace RBX { class DataModel; }
// Native constructor 00432e30 initializes the CWnd base and child pointer.
class CMultiPlayerPane : public CWnd {
    DECLARE_DYNAMIC(CMultiPlayerPane)
public:
    CChatPrompt* chatPrompt;
    BOOL initialize(CWnd*, RBX::DataModel*);
    CMultiPlayerPane();
    virtual ~CMultiPlayerPane();
    afx_msg void OnSize(UINT type, int width, int height);
    afx_msg void OnDestroy();
    DECLARE_MESSAGE_MAP()
};
#include "v8tree/VerbContainer.h"
#include "v8tree/Verb.h"
#include <boost/scoped_ptr.hpp>
#include "util/Events.h"
#include "util/IMetric.h"
#include "util/RunStateOwner.h"
#include <afxcmn.h>
#include <atlcomcli.h>
#include <memory>
#include "Network/Players.h"
#include "v8tree/Service.h"
#include <boost/shared_ptr.hpp>

namespace RBX {
class Instance;
class RunService;
class ViewBase;
class Adorn;
namespace Profiling { class CodeProfiler; }
class ServiceProvider;
class Name;
class Verb;
class DataModel;
class DxUserInput;
namespace Network { class Players; }
}
namespace G3D { class GWindow; class RenderDevice; }
namespace Ogre { class VisualEngine; }

// Original RTTI (0081933c complete object locator) and constructor 00459eb0 prove
// the bases and member offsets below. Names for members the constructor only
// zeroes stay offset-based until their readers are recovered; no padding.
// Inactive: not used by the shell. Native size 0x1f0. Size and offsets are checked by
// tests/NativeViewLayout.cpp; see work/2008-06/shared-layouts/view-compile.json.
// Unrecovered: CRobloxWnd bytes 0x8c-0x97 and 0xbc-0xbf are never written by the
// constructor, and whether CRobloxWnd has 8-byte alignment (which would explain
// the 4-byte gap before the window at View+0xb0). Fill from readers, not padding.

// 0045c730 constructs this at View+0xb0. RTTI: CWnd at 0, IRunView at +0x54,
// IMetric at +0x58. Only offsets the constructor writes are named.
// 8-byte aligned: the original places it at View+0xb0 with View+0xac never written.
// Layout recovered from 0045ead0 (finishAttach): dataModel at 0x6c (set by
// setDataModel), gWindow at 0x70 (ServiceProvider this-pointer), adorn at 0xa4
// (virtual method called in finishAttach).
__declspec(align(8)) class CRobloxWnd : public CWnd, public RBX::IRunView, public RBX::IMetric {
public:
    class RenderStatsItem;
    int graphicsMode;          // 0045cbf0 selects renderer mode here (3 = RbxGfx); INFERRED name
    int rendererRetries;       // incremented once after a renderer failure; INFERRED name
    // INFERRED (dtor 0045fbe0 EH states 0..9, ctor 0045c730): every member from 0x64 to 0xb4 has a destructor. 0x64/0x68 and
    // 0x78/0x7c are boost::shared_ptr pairs (lock xadd release), 0x6c is released through the IUnknown slot 2 with this on the
    // stack (stdcall = CComPtr), 0x84/0x98/0xac scoped owners, 0xb0/0xb4 auto_ptr owners (setDataModel's reset shape).
    boost::shared_ptr<RBX::Instance> renderStatsItem;   // 0x64, setParent(0) in setDataModel 0045f7b0
    ATL::CComPtr<IUnknown> dataModel;           // 0x6c, set by setDataModel(void*)
    // INFERRED: 0x70/0x74 is a boost::shared_ptr pair: run (0045bc80) copies both words and bumps the control
    // block count at +4 with lock xadd; finishAttach/handle only test the pointer word.
    boost::shared_ptr<RBX::DataModel> dataModelPtr;   // 0x70
    boost::shared_ptr<RBX::RunService> runService;   // 0x78 (+0x7c count), run/doRender call runViewValid 005555e0(this+0x54)
    bool meshFlushPending;         // set to 1; INFERRED name
    boost::scoped_ptr<RBX::DxUserInput> userInput;   // 0x84, 0045b5d0 calls setKeyboardWanted(true) (00468050), 0045cba0 updateMouse (00468b20)
    // INFERRED: ctor 0045c730 stores byte,0,0,1 at +0x88..+0x8b (member-initializer list: wantAlpha(arg), drawing(0), swapPending(0), forceSwap(1))
    unsigned char wantAlpha, drawing, swapPending, forceSwap;  // 0x88 depends on startup context, 0x8b set to 1; INFERRED name
    unsigned unaccessed_8c;    // no constructor write and no read in 53 mined CRobloxWnd methods; size from CRuntimeClass 0xc0
    double pendingThrottle;    // 0x90, ctor loads it from 008199d0, written by AdjustThrottle 0045ba60
    boost::scoped_ptr<RBX::Profiling::CodeProfiler> renderProfiler;      // 005c43a0 CodeProfiler result; INFERRED name
    bool noUserInput;    // INFERRED name
    void* renderThreadId;        // 0xa0
    G3D::GWindow* adorn;  // 0xa4, makeCurrent (vtable +0x98) and deleting dtor (vtable +0x9c) in 0045bde0
    bool eraseBackground;    // INFERRED name
    std::auto_ptr<G3D::RenderDevice> renderDevice;   // INFERRED auto_ptr: reset() deletes then stores (shutdownGraphics 0045bde0, createRenderDevice 0045ba90) // 0xac, cleanup 0047c3e0 / ~RenderDevice 0047bec0 in 0045bde0
    std::auto_ptr<RBX::ViewBase> viewBase;   // 0xb0, RenderSettings reads it as RBX::ViewBase
    std::auto_ptr<RBX::Adorn> adornRbx;      // 0xb4, delete'd in releaseRenderer 0045be60
    Ogre::VisualEngine* visualEngine;  // 0xb8, new(0x808) in CRobloxView 0045cc9c (VisualEngine2008.h)
    unsigned unaccessed_bc;    // same evidence as unaccessed_8c
    explicit CRobloxWnd(int);
    void finishAttach();       // 0045ead0
    void windowCommand();      // 0045bf90
    void setDataModel(void*); // 0045f7b0, argument is compared with +0x6c
    // Window message handlers (message map not recovered; names inferred from MFC signatures at the bodies).
    afx_msg void OnSize(UINT, int, int);   // 0045b010, INFERRED name (registry: resize)
    virtual BOOL PreCreateWindow(CREATESTRUCT&);   // 0045b330
    afx_msg void OnSetFocus(CWnd*);        // 0045b5d0, INFERRED name (registry: f(int))
    afx_msg int OnCreate(LPCREATESTRUCT);  // 0045d550, WM_CREATE entry of the message map at 0081a3a8
    // Remaining message-map handlers (entries 0081a3a8, signatures from their AfxSig codes); bodies are the converted
    // exact functions at these addresses (qualname_alias.py binds the declaration comment's address). INFERRED names.
    afx_msg void OnDestroy();                       // 0045fd80, WM_DESTROY AfxSig_vv
    afx_msg BOOL OnEraseBkgnd(CDC*);                // 0045aff0, WM_ERASEBKGND AfxSig_bD
    afx_msg void OnPaint();                         // 0045eaa0, WM_PAINT AfxSig_vv (draw 0045e6c0 -> doRender 0045e3f0)
    afx_msg void OnSizeMessage(UINT, int, int);     // 0045d7c0, WM_SIZE AfxSig_vwii
    afx_msg void OnKillFocus(CWnd*);                // 0045bf30, WM_KILLFOCUS AfxSig_vW
    afx_msg LRESULT OnMessage4bb(WPARAM, LPARAM);   // 0045aeb0, message 0x4bb AfxSig_lwl
    afx_msg void OnWindowPosChanging(WINDOWPOS*);   // 0045bf60, WM_WINDOWPOSCHANGING
    afx_msg void OnClose();                         // 0045bf80, WM_CLOSE AfxSig_vv
    void createRenderer(int width, int height);   // 0045d4c0, INFERRED name (mode 2: 0045d280, otherwise 0045cbf0)
    void createRenderDevice(G3D::GWindow* window); // 0045ba90
    void initG3DRenderer(int width, int height);   // 0045d280, INFERRED name (mode 2 renderer)
    void initRbxGfxRenderer(int width, int height);// 0045cbf0, INFERRED name (RbxGfx renderer)
    void resizeG3D(UINT type, int width, int height);   // 0045d650, INFERRED name (mode 2 WM_SIZE body, called from OnSizeMessage 0045d7c0)
    void releaseRenderer();                // 0045be60, INFERRED name
    virtual BOOL OnWndMsg(UINT, WPARAM, LPARAM, LRESULT*);   // 0045b4a0 (CWnd virtual override)
    DECLARE_DYNAMIC(CRobloxWnd)            // GetRuntimeClass 0045afd0 -> CRuntimeClass 0x819730
    DECLARE_MESSAGE_MAP()                  // messageMap 0081a398 (base CWnd 006a1082), entries 0081a3a8
public:   // DECLARE_MESSAGE_MAP leaves the access at protected
    void handle(int);                      // 0045cba0, 0 = run 0045beb0 then 0045c890, 1 = update the mouse; always ends in CWnd::Default
    void swapBuffers();                   // INFERRED placeholder name: restores the window state when swapPending is set; body not recovered
    void applyPendingThrottle();                   // INFERRED placeholder name: applies pendingThrottle under the shared lock; body not recovered
    void draw(bool);                       // 0045e6c0, INFERRED name (OnPaint 0045eaa0 -> draw; mode 2 -> render 0045bc80, else doRender 0045e3f0)
    void render(bool);                     // 0045bc80, INFERRED name (AutoRecover_0045bc80 calls it run)
    bool tryPaint();                       // 0045e910, INFERRED name: paints under a CPaintDC, returns whether it drew
    bool repaintIfResized();               // 0045e7a0, INFERRED name: paint-rect size check, else draw(1)
    void doRender(bool);                    // 0045e3f0
    void attachG3DAdorn();                 // 0045d850, INFERRED name (mode 2: new AdornG3D, inline)
    void attachRbxGfxAdorn();              // 0045b3a0, INFERRED name (RbxGfx adorn)
    void shutdownGraphics();               // 0045bde0, INFERRED name (registry: f(void)): releases renderDevice (0xac) and adorn (0xa4)
    __declspec(noinline) void setActive(bool); // 0070bdf0, shared empty stub (ret 4); called from 004591e0/004593b0
    virtual ~CRobloxWnd(); // 0045fbe0, called out of line from 00459ba0
    // Interface overrides; bodies not recovered here. IRunView vtable 008199e8, IMetric 008199dc.
    virtual void InvalidateRunView();
    virtual void AdjustThrottle(double);
    virtual std::string getMetric(const std::string&) const;
};

// 00432e30 constructs this at View+0x180: one CWnd-derived member, field at +0x54.
class CReflectorWnd : public CWnd {
public:
    void* target_54;
    CReflectorWnd();
    void create(CWnd* parent, const RBX::DataModel* model); // 00432e60
};

class CRobloxView : public VerbBinder<CRobloxView, CView>,
                    public RBX::VerbContainer,
                    public RBX::Listener<RBX::ServiceProvider, RBX::ServiceAdded>,
                    public RBX::Listener<RBX::ServiceProvider, RBX::ServiceRemoving>,
                    public RBX::Listener<RBX::Network::Players, RBX::SuperSafeChanged> {
    DECLARE_DYNCREATE(CRobloxView)
public:
    CRobloxWnd window;        // +0xb0
    boost::shared_ptr<const RBX::DataModel> dataModel;  // pointer and control block, zeroed by its constructor; INFERRED name
    CMenu popupMenu;          // +0x178, menu resource 0x67 loaded at construction
    CMultiPlayerPane reflector;  // +0x180, size 0x58: ctor 00432e30 (called at 00459f46 in ctor 00459eb0), dtor 00432e50 (00459ba0), initialize 00432e60 (0045a140)
    CWebToolbox* toolboxPane;    // toolbox pane (RTTI CWebToolbox); not destroyed by 00459ba0, so not owned
    boost::scoped_ptr<RBX::Verb> helpCommand;       // states 5-9 in 00459ba0, destroyed in reverse order
    boost::scoped_ptr<RBX::Verb> insertModelVerb;
    boost::scoped_ptr<RBX::Verb> fullscreenVerb;
    boost::scoped_ptr<RBX::Verb> ideModeVerb;
    boost::scoped_ptr<RBX::Verb> lockPlayModeVerb;

    CRobloxView();
    virtual ~CRobloxView(); // 00459ba0, scalar deleting wrapper 00459fb0
    virtual void OnInitialUpdate(); // 0045a4a0
    // Vtable 0081933c slot 23 (+0x5c) is 00760640 `jmp CWnd::Create`, the ICF-folded forwarder shared with the
    // XTP Create overrides; the VerbBinder<CRobloxView,CView> vtable 00819174 has the plain CWnd::Create thunk there,
    // so the override is CRobloxView's own. Body = the forwarder.
    virtual BOOL Create(LPCTSTR className, LPCTSTR windowName, DWORD style, const RECT& rect, CWnd* parent, UINT id,
                        CCreateContext* context = NULL)
    { return CView::Create(className, windowName, style, rect, parent, id, context); }
    void bindExisting(UINT, RBX::Verb*);
    void bindName(UINT, const RBX::Name&);
    class CRobloxDoc* RobloxDocument() const { return reinterpret_cast<class CRobloxDoc*>(m_pDocument); }
    void detachDataModel();         // 0045a2f0
    virtual void OnActivateFrame(UINT, CFrameWnd*); // 004591e0
    void OnUpdateToolboxCheck(CCmdUI*);            // 00459250, checked while the toolbox pane exists
    __declspec(noinline) boost::shared_ptr<const RBX::DataModel> getDataModel() const; // 00459270, called out of line
    // Standard view overrides (vtable slots 95-99 of 0081933c): the shared empty bodies at 0070bdf0 and 00458e90.
    virtual void OnDraw(CDC*);                                            // slot 95
    virtual BOOL OnPreparePrinting(CPrintInfo*);                          // 00458e80
    virtual void OnBeginPrinting(CDC*, CPrintInfo*);                      // slot 97
    virtual void OnEndPrinting(CDC*, CPrintInfo*);                        // slot 99
    // Window messages and listener events. Names are descriptive; message-map entries are not recovered yet.
    virtual void OnActivateView(BOOL, CView*, CView*);                  // 004593b0
    afx_msg void OnSetFocus(CWnd*);                                       // 00459210
    afx_msg void OnSize(UINT, int, int);                                  // 00459390
    void layout();                                                        // 004592b0
    void showToolbox(bool show, bool notify);                             // 004596a0
    LRESULT closeToolbox(WPARAM, LPARAM);                                 // 004597c0
    void toggleToolbox();                                                 // 004597f0
    void openToolboxPage();                                               // 00459810
    afx_msg void OnDestroy();                                             // 0045ac20
    afx_msg int OnCreate(LPCREATESTRUCT);                                 // 00459170
    afx_msg BOOL OnEraseBkgnd(CDC*);                                      // 006e8870, shared stub
    afx_msg void OnContextMenu(CWnd*, CPoint);                            // 006ad2a0, shared empty stub
    void OnWindowCommand();                                               // 00459240
    void OnUpdateAlwaysEnable(CCmdUI*);                                   // 0042e550, shared with the other views
    // 0045ac20-style update: reflector visibility follows Players super-safe mode.
    void showHelp();                                                      // 00459570
    void insertFromFile(int);                                             // 00459420
    void OnInsertFromFile();                                              // 00459560
    void OnInsertFromFileAt();                                            // 00459550
    LRESULT updateReflector(WPARAM, LPARAM);                              // 0045a140
    // INFERRED: onEvent for ServiceRemoving (00459d60) posts window messages
    // 0x46b/0x46c to trigger client-side network UI cleanup when a service is removed.
    virtual void onEvent(const RBX::Network::Players*, RBX::SuperSafeChanged);        // 00458ea0
    // INFERRED: onEvent for ServiceAdded (0045a030) handles service connection events.
    virtual void onEvent(const RBX::ServiceProvider*, RBX::ServiceAdded);                       // 0045a030
    // INFERRED: onEvent for ServiceRemoving (00459d60) posts window messages
    // 0x46b/0x46c to trigger client-side network UI cleanup when a service is removed.
    virtual void onEvent(const RBX::ServiceProvider*, RBX::ServiceRemoving);                    // 00459d60
    DECLARE_MESSAGE_MAP()
};

