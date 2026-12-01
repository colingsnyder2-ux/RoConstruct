#include "CRobloxView.h"
#include "CRobloxDoc.h"
#include "CWorkspace.h"
#include "Network/Players.h"

void CRobloxView::showToolbox(bool show, bool notify)
{
    bool shown = slot_1d8 != 0;   // INFERRED: bool local keeps the compare in dl (004596b5), no movzx
    if (show == shown) return;
    if (show) {
        slot_1d8 = static_cast<CWebToolbox*>(CWebToolbox::GetThisClass()->CreateObject());
        slot_1d8->external = RobloxDocument()->workspace;
        slot_1d8->owner = &window;
        CRect rect(0, 0, 0, 0);
        if (!slot_1d8->Create(0, 0, WS_CHILD | WS_VISIBLE, rect, this, 0x413, 0)) {
            slot_1d8 = 0;
            return;
        }
        if (notify) ::SendMessageA(slot_1d8->m_hWnd, 0x364, 0, 0);
    } else {
        slot_1d8->DestroyWindow();
        slot_1d8 = 0;
    }
    layout();
}

void CRobloxView::onEvent(const RBX::ServiceProvider*, RBX::ServiceRemoving event)
{
    if (event.service->getClassName() == "NetworkClient")
        ::PostMessageA(m_hWnd, 0x46c, 0, 0);
    if (event.service->getClassName() == "NetworkClient" || event.service->getClassName() == "Players")
        ::PostMessageA(m_hWnd, 0x46b, 0, 0);
    if (event.service->getClassName() == "Players") {
        RBX::Listener<RBX::Network::Players, RBX::SuperSafeChanged>* listener = this;
        RBX::Network::Players* players = static_cast<RBX::Network::Players*>(event.service.get());
        if (players) players->RBX::Notifier<RBX::Network::Players, RBX::SuperSafeChanged>::removeListener(listener);
    }
}

typedef unsigned long DWORD;

class CXTPDockingPanePaintManager {
public:
    char pad[0x2c];
    int m_bShowCaption; // INFERRED: offset 0x2c tested by the target
};

class CXTPDockingPane {
public:
    DWORD GetOptions() const;
};

class CXTPDockingPaneBase {
public:
    CXTPDockingPanePaintManager* GetPaintManager() const;
    char pad[0x144]; // INFERRED: fills to 0x198 in the container
};

// INFERRED: layout stub; the real header is not available. Base subobject sits at 0x54.
struct TabbedContainerPrefix { char pad[0x54]; };

class CXTPDockingPaneTabbedContainer : public TabbedContainerPrefix, public CXTPDockingPaneBase {
public:
    int IsTitleVisible() const;
    int m_198;
    char pad2[8];
    CXTPDockingPane* m_pSelectedPane; // 0x1a4
};

int CXTPDockingPaneTabbedContainer::IsTitleVisible() const
{
    if (m_198 && m_pSelectedPane &&
        !(m_pSelectedPane->GetOptions() & 8) &&
        GetPaintManager()->m_bShowCaption)
        return 1;
    return 0;
}

// 2008-06 native ChatEnter::process (inactive), the GuiTarget::process override of the chat widget (ChatEnter.h).
// It sits with CChatPrompt in the application range 00411000 (ChatEnter ctor / dtor in ChatEnter.cpp).
#include "CChatPrompt.h"
#include "ChatEnter.h"

// 00411300: thiscall on the GuiTarget subobject (owner at +0x14 = GuiTarget vptr +4, GuiItem focus +8, guiSize +0x10,
// ChatEnter::owner after them), hidden GuiResponse return, `ret 8`. A KEY_DOWN (10) of SDLK_SLASH (0x2f) posts
// WM_USER + 0x68 (0x468, CChatPrompt::OnFocusMessage in its message map) to the prompt window (m_hWnd +0x20) and
// returns GuiResponse::used() {USED, NULL}; anything else returns notUsed() {NOT_USED, NULL}.
RBX::GuiResponse ChatEnter::process(const RBX::GuiEvent& event)
{
	if (event.eventType == RBX::UIEvent::KEY_DOWN && event.key == SDLK_SLASH)
	{
		owner->PostMessage(WM_USER + 0x68, 0, 0);
		return RBX::GuiResponse::used();
	}
	return RBX::GuiResponse::notUsed();
}

// INFERRED: no class headers were provided. The target is a compiler-generated
// adjustor thunk (sub ecx,16 / jmp to the real vector deleting destructor).
// The layout below is a stand-in: a 16-byte primary base plus a polymorphic
// secondary base at offset 16, which produces the adjustor{16} thunk.
namespace RBX {

    class VDebugSettings;

    // INFERRED: stand-in for the primary base chain (vptr + 12 bytes of data = 16 bytes).
    struct DebugSettingsPrimaryBase {
        int pad[3];
        virtual ~DebugSettingsPrimaryBase() {}
    };

    // INFERRED: secondary base located at offset 16 (unit name hints GlobalSettingsItem<VDebugSettings>).
    template<class T>
    struct GlobalSettingsItem {
        virtual ~GlobalSettingsItem() {}
    };

    class DebugSettings : public DebugSettingsPrimaryBase, public GlobalSettingsItem<VDebugSettings> {
    public:
        DebugSettings() {}
        virtual ~DebugSettings() {}
    };

    // Forces instantiation of the vftable and the compiler-generated
    // deleting destructors and adjustor thunks.
    DebugSettings* CreateDebugSettings_forceEmit()
    {
        return new DebugSettings();
    }
}

#include "reflection/reflection.h"
#include "reflection/property.h"

namespace RBX { namespace Reflection {
template void MemberDescriptorContainer<PropertyDescriptor>::mergeMembers(const MemberDescriptorContainer<PropertyDescriptor>*);
template void MemberDescriptorContainer<SignalDescriptor>::mergeMembers(const MemberDescriptorContainer<SignalDescriptor>*);
template void MemberDescriptorContainer<FunctionDescriptor>::mergeMembers(const MemberDescriptorContainer<FunctionDescriptor>*);
template MemberDescriptorContainer<PropertyDescriptor>::CollectionType::const_iterator MemberDescriptorContainer<PropertyDescriptor>::findDescriptor(const Name&) const;
}}

// INFERRED: The target at 0x0069ffb4 is only an import thunk (jmp dword ptr [__imp_...]).
// The original symbol is the import library's stub for the rgmain export. A plain
// source file cannot define that stub directly, so I tail-call a dllimport member
// of a helper type. This should compile to the same "jmp dword ptr [imp]" with
// ecx (this) passed through unchanged. I have not compiled it to check the bytes.
namespace Ogre {

class MovableObjectFactory;

// INFERRED: helper standing in for the real import target; the layout is unknown.
struct MovableObjectImport {
    __declspec(dllimport) MovableObjectFactory* _getCreatorImp(void) const;
};

class MovableObject {
public:
    virtual ~MovableObject() {}
    virtual MovableObjectFactory* _getCreator(void) const;
};

MovableObjectFactory* MovableObject::_getCreator(void) const
{
    return reinterpret_cast<const MovableObjectImport*>(this)->_getCreatorImp();
}

} // namespace Ogre
