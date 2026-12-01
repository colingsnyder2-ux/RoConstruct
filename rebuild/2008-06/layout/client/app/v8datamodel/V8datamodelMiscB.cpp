#include <afxwin.h>
#include "CRobloxDoc.h"
#include "v8datamodel/DataModel.h"
#include "script/ScriptContext.h"
#include "reflection/type.h"

int CRobloxDoc::loadFromString(std::string text)
{
    RBX::DataModel::Lock lock(getDataModel());
    RBX::Reflection::ValueCollection args;
    try {
        getDataModel()->create<RBX::ScriptContext>()->executeInNewThread(
            RBX::Security::LocalGUI, text.c_str(), "Doc script", args);
        return 1;
    } catch (std::exception&) {
        return 0;
    }
}

#include "CRobloxView.h"

// INFERRED: minimal member-call shims for callees whose real classes are not recovered; each is a plain thiscall at the address given.
struct RbxGWindowOps { void makeCurrent(); };            // 0045ad50
struct RbxRenderDeviceOps { void beginFrame(); void endFrame(); };   // 0047ce40 / 0047cea0
struct RbxDataModelOps { bool unknown575820(); };        // 00575820
struct ProfilerMark {                                     // 005c3f80 ctor, 005c42d0 dtor (24-byte stack object)
    char data[24]; // INFERRED: 24 bytes from the frame layout (rc RECT overlays it in the other branch)
    ProfilerMark(void* profiler, bool enable);
    ~ProfilerMark();
};
void fn_00548cb0();                                       // RenderBaseMesh::makeVAR
char* fn_00412d50();                                      // GlobalSettingsItem<CRenderSettings>::singleton
// INFERRED: unknown global object with a vtable; slot 2 takes one pointer and returns bool.
struct UnkIface {
    virtual void slot0();
    virtual void slot1();
    virtual char slot2(void* arg);
};
extern UnkIface* g_0096d510;
extern char g_009738a1;

// 0045e910
bool CRobloxWnd::tryPaint()
{
    bool drawn = false;
    CPaintDC dc(this);

    if (adorn && dc.m_hDC && dataModelPtr.get() && !::IsRectEmpty(&dc.m_ps.rcPaint))
    {
        reinterpret_cast<RbxGWindowOps*>(adorn)->makeCurrent();
        if (renderDevice.get() == 0) {
            RECT rc;
            ::GetClientRect(m_hWnd, &rc);
            ::DrawTextA(dc.m_hDC, "Roblox can't run with your graphics driver", -1, &rc, 0x8000);
        } else {
            void* prof = source_98.get(); ProfilerMark mark(prof, true);
            sub_0045beb0();
            reinterpret_cast<RbxRenderDeviceOps*>(renderDevice.get())->beginFrame();
            draw(1);
            drawn = true;
            reinterpret_cast<RbxRenderDeviceOps*>(renderDevice.get())->endFrame();
            flags_88_8b[2] = true;
            if (flags_88_8b[3] == 0) {
                char* s = fn_00412d50();
                void* arg = s ? s + 0x14 : 0;
                if (!g_0096d510->slot2(arg) || !reinterpret_cast<RbxDataModelOps*>(dataModelPtr.get())->unknown575820()) {
                    sub_0045beb0();
                    flags_88_8b[3] = false;
                }
            } else {
                sub_0045beb0();
                flags_88_8b[3] = false;
            }
            if (flag_80) {
                flag_80 = false;
                fn_00548cb0();
                g_009738a1 = 1;
            }
        }
    }
    return drawn;
}

// INFERRED: the object at this+0xb8 holds a pointer (at +0xc) to an object whose vtable slots 3 and 4 return the
// surface width and height (draft evidence: AutoRecover_0045e7a0 byte-compared 52% before this rewrite).
struct RbxSurfaceInner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int getWidth();
    virtual int getHeight();
};
struct RbxSurfaceHolder {
    char pad[0xc];
    RbxSurfaceInner* inner;
};
extern bool g_skipPaintCheck_0096df64;

// 0045e7a0 PARKED: best 77% (frame 0x5c vs 0x68, push order ebp/esi/edi; 3 hypotheses rejected: hoisted holder, per-use reload (best), CRect copy)
bool CRobloxWnd::repaintIfResized()
{
    if (!g_skipPaintCheck_0096df64) {
        bool needInvalidate = false;
        {
            CPaintDC dc(this);
            int left = dc.m_ps.rcPaint.left;
            int top = dc.m_ps.rcPaint.top;
            int right = dc.m_ps.rcPaint.right;
            int bottom = dc.m_ps.rcPaint.bottom;
            if (right != 0 || left != 0 || top != 0 || bottom != 0) {
                if ((right - left + 1) < reinterpret_cast<RbxSurfaceHolder*>(visualEngine)->inner->getWidth() ||
                    (bottom - top + 1) < reinterpret_cast<RbxSurfaceHolder*>(visualEngine)->inner->getHeight())
                {
                    reinterpret_cast<RbxSurfaceHolder*>(visualEngine)->inner->getWidth();
                    reinterpret_cast<RbxSurfaceHolder*>(visualEngine)->inner->getHeight();
                    needInvalidate = true;
                }
            }
        }
        if (needInvalidate) {
            CWnd* top = this;
            CWnd* p = CWnd::FromHandle(::GetParent(top->m_hWnd));
            while (p) {
                top = p;
                p = CWnd::FromHandle(::GetParent(top->m_hWnd));
            }
            ::InvalidateRgn(top->m_hWnd, NULL, FALSE);
            g_skipPaintCheck_0096df64 = true;
            return false;
        }
    } else {
        g_skipPaintCheck_0096df64 = false;
    }
    draw(1);
    return true;
}

// 0045eaa0 WM_PAINT: mode 2 paints through repaintIfResized (0045e7a0), otherwise tryPaint (0045e910); when nothing was
// drawn the run service is told the view is valid again (005555e0).
void CRobloxWnd::OnPaint()
{
    bool handled;
    if (mode_5c == 2)
        handled = repaintIfResized();
    else
        handled = tryPaint();

    if (!handled && slot_78.get())
        slot_78->runViewValid(static_cast<RBX::IRunView*>(this));
}

#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/HistoryRecord.h"

void RBX::ChangeHistoryService::onHistoryAdded(boost::shared_ptr<Instance> instance)
{
    if (playing) return;
    if (instance.get() == this) return;
    if (dynamic_cast<Service*>(instance.get())) return;
    if (current) current->get(instance)->captureAll();
}

void RBX::ChangeHistoryService::onHistoryRemoving(boost::shared_ptr<Instance> instance)
{
    if (playing) return;
    if (instance.get() == this) return;
    if (dynamic_cast<Service*>(instance.get())) return;
    if (current) current->get(instance)->reset();
}

void RBX::ChangeHistoryService::onHistoryChanged(boost::shared_ptr<Instance> instance,
    const Reflection::PropertyDescriptor* property)
{
    if (!playing && instance.get() != this && current) current->get(instance)->update(property);
}

bool RBX::ChangeHistoryService::queryPlay(std::string& result, int count)
{
    if (!enabled) return false;
    std::list<HistoryRecord*>::iterator it = forward;
    for (int i = 0; i < count; ++i) {
        if (it == history.end()) return false;
        ++it;
    }
    if (it == history.end()) return false;
    result = (*it)->name;
    return true;
}

bool RBX::ChangeHistoryService::queryUnplay(std::string& result, int count)
{
    if (!enabled) return false;
    std::list<HistoryRecord*>::iterator it = backward;
    for (int i = 0; i < count; ++i) {
        if (it == history.begin()) return false;
        --it;
    }
    if (it == history.end()) return false;
    if (it == history.begin()) return false;
    result = (*it)->name;
    return true;
}

// RBX::ChangeHistoryService::getCanUndo / getCanRedo (00589d60 / 00589ed0)
// INFERRED: names from BoundFuncDesc N=0 registrations at 007f40b0 ("GetCanUndo",
// 007f40ba) and 007f40e0 ("GetCanRedo", 007f40ea) into BoundFuncDesc<ChangeHistoryService,
// RBX::Reflection::Tuple(void), 0>; result Tuple (RTTI .?AUTuple@Reflection@RBX@@).
// Body mirrors src/2008-06/00589d60.cpp / 00589ed0.cpp (mined analog, statement order)
// with the real RBX types. Value::set(text) reproduces the inlined
// Value::operator=(std::string) body of the original (any::swap + holder destroy).
#include "reflection/reflection.h"
#include <string>

RBX::Reflection::Tuple RBX::ChangeHistoryService::getCanUndo()
{
    std::string text;
    if (enabled && queryUnplay(text, 0)) {
        RBX::Reflection::Tuple values(2);
        bool flag = true;
        values.values[0] = flag;
        values.values[1].set(text);
        return values;
    } else {
        RBX::Reflection::Tuple values(1);
        bool flag = false;
        values.values[0] = flag;
        return values;
    }
}

RBX::Reflection::Tuple RBX::ChangeHistoryService::getCanRedo()
{
    std::string text;
    if (enabled && queryPlay(text, 0)) {
        RBX::Reflection::Tuple values(2);
        bool flag = true;
        values.values[0] = flag;
        values.values[1].set(text);
        return values;
    } else {
        RBX::Reflection::Tuple values(1);
        bool flag = false;
        values.values[0] = flag;
        return values;
    }
}

// Reflection registrations of the two bodies above (dynamic initializers 007f40b0 / 007f40e0: security 1, name
// strings 008319a0 "GetCanUndo" / 008319ac "GetCanRedo", BoundFuncDesc<ChangeHistoryService, Tuple(), 0> ctor 0058b0f0,
// objects 00975a88 / 00975b08). They follow the four ChangeHistoryService registrations of
// InitStatics_ChangeHistoryService.cpp (007f3ff0..007f4080) in the original initializer order.
// INFERRED: object names (not in the binary).
namespace RBX {
	static Reflection::BoundFuncDesc<ChangeHistoryService, Reflection::Tuple(), 0> desc_GetCanUndo(&ChangeHistoryService::getCanUndo, "GetCanUndo", Reflection::FunctionDescriptor::AnyCaller);   // 00975a88 (007f40b0)
	static Reflection::BoundFuncDesc<ChangeHistoryService, Reflection::Tuple(), 0> desc_GetCanRedo(&ChangeHistoryService::getCanRedo, "GetCanRedo", Reflection::FunctionDescriptor::AnyCaller);   // 00975b08 (007f40e0)
}

// 007215c0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/Lighting2008.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sLighting>();

// 2008-06 native Creatable / FactoryProduct / Name template instances of the application range 00418000..00424000
// (inactive). Verified by tests/record_native_app_unit418_2008.py. All headers are read-only here.
//
// Two COMDAT runs of compiler-emitted template instances, each class with, in link order:
//   * boost::detail::shared_count(C*, Creatable<Instance>::Deleter) (131 B; counted by creatable-shared-count);
//   * boost::shared_ptr<C>(C*, Creatable<Instance>::Deleter) (171 B, the enable_shared_from_this hook-up);
//   * Creatable<Instance>::create<C>() (120 / 122 B: malloc(sizeof(C)), C(), shared_ptr<C>(p, Deleter()));
//   * FactoryProduct<C, D, N>::Creator::create() const (175 B, slot 0 of the one-slot Creator vtable).
// The DHTMLWindowService run 0041ba00..0041cf5f (sizeof 0x130) and the insert-verb run 0041e100..0041ed5f: Decal
// (0x16c), Texture (0x174), PartInstance (0x404; its constructor takes the virtual-base flag, push 1) and SpecialShape;
// the ContentProvider rows of that run are built in AppUnit418_2008Content.cpp. sizeof(C) comes from the native
// headers and is checked against the malloc size by the recorder.
// Name::doDeclare<sC>() / callDoDeclare<sC>() (inline in native util/Name.h, instantiated through Name::declare<sC>())
// for Decal 0041de20, Texture 0041de90 and Part 0041df00 / 0041e0d0.
// DHTMLWindowService2008.h includes MFC and must precede the headers that include windows.h (afxv_w32.h C1189).
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/SpecialShape.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only; this is the definition every Creator vtable slot 0 reaches.
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}

	template const Name& Name::declare<sDecal>();
	template const Name& Name::declare<sTexture>();
	template const Name& Name::declare<sPart>();
}

template boost::shared_ptr<DHTMLWindowService> RBX::Creatable<RBX::Instance>::create<DHTMLWindowService>();
template boost::shared_ptr<RBX::Decal> RBX::Creatable<RBX::Instance>::create<RBX::Decal>();
template boost::shared_ptr<RBX::Texture> RBX::Creatable<RBX::Instance>::create<RBX::Texture>();
template boost::shared_ptr<RBX::PartInstance> RBX::Creatable<RBX::Instance>::create<RBX::PartInstance>();
template boost::shared_ptr<RBX::SpecialShape> RBX::Creatable<RBX::Instance>::create<RBX::SpecialShape>();

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<DHTMLWindowService, RBX::Instance, sDHTMLWindowService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Decal, RBX::FaceInstance, RBX::sDecal>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Texture, RBX::Decal, RBX::sTexture>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::PartInstance, RBX::PVInstance, RBX::sPart>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::SpecialShape, RBX::Instance, RBX::sSpecialShape>::Creator::create() const;

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<DHTMLWindowService>;
template class boost::shared_ptr<RBX::SpecialShape>;
template class boost::shared_ptr<RBX::Texture>;
