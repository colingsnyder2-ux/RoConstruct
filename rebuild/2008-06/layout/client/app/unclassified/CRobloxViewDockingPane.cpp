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

// 0045d850: CRobloxWnd G3D renderer attach (mode 2): new 0x6c ViewG3D(dataModelPtr) 004dbbe0 -> +0xb0, new 0x20
// AdornG3D(renderDevice) -> +0xb4 (its G3D::TextureManager(0xa00000) is the member default), each replacing (and deleting)
// the previous object. INFERRED: name attachG3DAdorn (CRobloxView.h); member form of AutoRecover_0045d850.cpp.
#include "v8datamodel/DataModel.h"
#include "ViewG3D2008/ViewG3D2008.h"
#include "AppDraw/AdornG3D2008.h"

void CRobloxWnd::attachG3DAdorn()
{
    RBX::ViewBase* view = new RBX::ViewNew::ViewG3D(dataModelPtr);
    slot_b0.reset(view);

    RBX::Adorn* adorn = new RBX::AdornG3D(renderDevice.get());
    slot_b4.reset(adorn);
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

// INFERRED: RBX::CleanStage::sub_0064a3e0 (placeholder name for 0064a3e0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8world/CleanStage2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/JointStage2008.h"

namespace RBX {

void CleanStage::sub_0064a3e0(Primitive* p)
{
	p->putInStage(this);
	reinterpret_cast<JointStage*>(getDownstream())->onPrimitiveAdded(p);
}

}

// INFERRED: RBX::CleanStage::sub_0064a400 (placeholder name for 0064a400 from the identity tier; body byte-proved against the native headers by the placeholder lane)

void RBX::CleanStage::sub_0064a400(RBX::Primitive* p)
{
	((RBX::JointStage*)getDownstream())->onPrimitiveRemoving(p);
	p->removeFromPipeline(this);
}

// 0064a4d0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "AppUnit658/Edge.h"
#include "util/Name.h"

namespace RBX {

void CleanStage::onEdgeAdded(Edge* edge)
{
	edge->putInStage(this);
	if (edge->getPrimitive(0) && edge->getPrimitive(1) && edge->getPrimitive(0) != edge->getPrimitive(1))
		static_cast<CleanStage*>(getDownstream())->onEdgeAdded(edge);
}

}

// INFERRED: no header for RBX::JointsService exists. The target is the compiler-generated
// adjustor{16} thunk for the vector deleting destructor (sub ecx,16 ; jmp primary deleting dtor).
// INFERRED: the real class hierarchy is unknown; only the 16-byte offset of the second
// polymorphic base is taken from the thunk.

namespace RBX {

struct JointsServicePrimaryBase {
    virtual ~JointsServicePrimaryBase() {}
    int pad[3]; // INFERRED: fills the first 16 bytes (vptr + 12 bytes)
};

struct JointsServiceSecondaryBase {
    virtual ~JointsServiceSecondaryBase() {}
};

class JointsService : public JointsServicePrimaryBase, public JointsServiceSecondaryBase {
public:
    JointsService();
    virtual ~JointsService();
};

// Defining the constructor forces emission of the vtable, and with it the
// `vector deleting destructor'`adjustor{16}' thunk for the secondary base.
// dd: definition dropped, defined in DataModelInitialize.obj: JointsService::JointsService() {}
// dd: definition dropped, defined in DataModelInitialize.obj: JointsService::~JointsService() {}


} // namespace RBX

#include "reflection/reflection.h"
#include "reflection/property.h"

namespace RBX { namespace Reflection {
template void MemberDescriptorContainer<PropertyDescriptor>::mergeMembers(const MemberDescriptorContainer<PropertyDescriptor>*);
template void MemberDescriptorContainer<SignalDescriptor>::mergeMembers(const MemberDescriptorContainer<SignalDescriptor>*);
template void MemberDescriptorContainer<FunctionDescriptor>::mergeMembers(const MemberDescriptorContainer<FunctionDescriptor>*);
template MemberDescriptorContainer<PropertyDescriptor>::CollectionType::const_iterator MemberDescriptorContainer<PropertyDescriptor>::findDescriptor(const Name&) const;
}}

// 2008-06 native Minedopenrbxclientdllrocespeonglobalpair31391fc200652c51 (inactive): mined exact source openrbx-client-dll roc_espeon_globalpair_31391fc200652c51.cpp, verbatim.
#include <boost/shared_ptr.hpp>

typedef boost::shared_ptr<void> Pair;
extern Pair global_pair;
Pair __cdecl func_004306c0() { return global_pair; }
