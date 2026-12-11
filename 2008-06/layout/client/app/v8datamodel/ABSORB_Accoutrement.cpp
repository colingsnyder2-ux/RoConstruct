// Inactive native recovery of RBX::Accoutrement and RBX::Hat.
// Layout and evidence: native-headers/v8datamodel/Accoutrement.h. Verified by tests/record_native_appearance.py.
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/PartInstance.h"
#include "humanoid/Humanoid.h"
#include "tool/DragUtilities.h"
#include <boost/bind.hpp>

namespace RBX
{
	const char sAccoutrement[] = "Accoutrement";
	const char sHat[] = "Hat";

	// Factory/reflection template members (the generic definitions are not in the shared headers yet;
	// same local definitions as native-classes/Clothing.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	template<> Reflection::ClassDescriptor& Reflection::Described<Accoutrement, sAccoutrement,
		FactoryProduct<Accoutrement, Instance, sAccoutrement> >::classDescriptor() {
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), sAccoutrement);
		return descriptor;
	}
	template<> Reflection::ClassDescriptor& Reflection::Described<Hat, sHat,
		FactoryProduct<Hat, Accoutrement, sHat> >::classDescriptor() {
		static Reflection::ClassDescriptor descriptor(Accoutrement::classDescriptor(), sHat);
		return descriptor;
	}

	template class FactoryProduct<Accoutrement, Instance, sAccoutrement>;
	template class FactoryProduct<Hat, Accoutrement, sHat>;
	template DescribedCreatable<Accoutrement, Instance, sAccoutrement>::DescribedCreatable();
	template DescribedCreatable<Hat, Accoutrement, sHat>::DescribedCreatable();

	// Property descriptors (static initializers 007f4fb0..007f5190).
	Reflection::PropDescriptor<Accoutrement, G3D::CoordinateFrame> prop_AttachmentPoint("AttachmentPoint", "Appearance", &Accoutrement::getAttachmentPoint, &Accoutrement::setAttachmentPoint, Reflection::PropertyDescriptor::STREAMING);
	Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentPos("AttachmentPos", "Appearance", &Accoutrement::getAttachmentPos, &Accoutrement::setAttachmentPos, Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentForward("AttachmentForward", "Appearance", &Accoutrement::getAttachmentForward, &Accoutrement::setAttachmentForward, Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentUp("AttachmentUp", "Appearance", &Accoutrement::getAttachmentUp, &Accoutrement::setAttachmentUp, Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentRight("AttachmentRight", "Appearance", &Accoutrement::getAttachmentRight, &Accoutrement::setAttachmentRight, Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<Accoutrement, int> prop_BackendAccoutrementState("BackendAccoutrementState", "Appearance", &Accoutrement::getBackendAccoutrementState, &Accoutrement::setBackendAccoutrementState, Reflection::PropertyDescriptor::STREAMING);

	Accoutrement::Accoutrement()
		: backendAccoutrementState(NOTHING)
	{
		setName("Accoutrement");
	}

	Accoutrement::~Accoutrement()
	{
	}

	const G3D::CoordinateFrame& Accoutrement::getAttachmentPoint() const
	{
		return attachmentPoint;
	}

	// 005b0920. Only caller setDesiredState 005b2510 calls it out of line (as Tool::setDesiredState 005ff900 calls
	// the two-disconnect steps 005fd4c0 / 005fd4e0), while VS2008 /Ob2 inlines a plain body; the rbxgs donor marks
	// it __declspec(noinline) for the same reason. INFERRED: the attribute is not proven to be original source.
	__declspec(noinline) void Accoutrement::downFrom_InCharacter()
	{
		characterChildAdded.disconnect();
		characterChildRemoved.disconnect();
	}

	const G3D::Vector3 Accoutrement::getAttachmentPos() const
	{
		return attachmentPoint.translation;
	}

	const G3D::Vector3 Accoutrement::getAttachmentForward() const
	{
		return attachmentPoint.lookVector();
	}

	const G3D::Vector3 Accoutrement::getAttachmentUp() const
	{
		return attachmentPoint.upVector();
	}

	const G3D::Vector3 Accoutrement::getAttachmentRight() const
	{
		return attachmentPoint.rightVector();
	}

	void Accoutrement::onCameraNear(float distance)
	{
		for (size_t i = 0; i < numChildren(); i++)
		{
			if (ICameraSubject* subject = dynamic_cast<ICameraSubject*>(getChild(i)))
				subject->onCameraNear(distance);
		}
	}

	void Accoutrement::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		for (size_t i = 0; i < numChildren(); i++)
		{
			if (IRenderable* renderable = dynamic_cast<IRenderable*>(getChild(i)))
				renderable->render3dSelect(adorn, selectState);
		}
	}

	void Accoutrement::setBackendAccoutrementState(int value)
	{
		if (value != backendAccoutrementState)
		{
			backendAccoutrementState = (AccoutrementState)value;
			raisePropertyChanged(prop_BackendAccoutrementState);
		}
	}

	// 005b2510: walk one state per pass toward desiredState (backendAccoutrementState +0x154), the inlined
	// setBackendAccoutrementState raising prop_BackendAccoutrementState (00976ccc) through 0040db00. serviceProvider is
	// only read by the donor's RBXASSERT(Network::Players::backendProcessing(...)), absent in this release build.
	void Accoutrement::setDesiredState(AccoutrementState desiredState, const ServiceProvider* serviceProvider)
	{
		do
		{
			if (backendAccoutrementState < desiredState)
			{
				switch (backendAccoutrementState)
				{
				case IN_CHARACTER:
					upTo_Equipped();
					break;
				case IN_WORKSPACE:
					upTo_InCharacter();
					break;
				case HAS_HANDLE:
					upTo_InWorkspace();
					break;
				case NOTHING:
					connectTouchEvent();
					break;
				default:
					break;
				}
				setBackendAccoutrementState(backendAccoutrementState + HAS_HANDLE);
			}
			else if (desiredState < backendAccoutrementState)
			{
				switch (backendAccoutrementState)
				{
				case EQUIPPED:
					downFrom_Equipped();
					break;
				case IN_CHARACTER:
					downFrom_InCharacter();
					break;
				case IN_WORKSPACE:
					downFrom_InWorkspace();
					break;
				case HAS_HANDLE:
					downFrom_HasHandle();
					break;
				default:
					break;
				}
				setBackendAccoutrementState(backendAccoutrementState - HAS_HANDLE);
			}
		} while (desiredState != backendAccoutrementState);
	}

	// 005b1830 (donor Accoutrement::upTo_Equipped)
	void Accoutrement::upTo_Equipped()
	{
		handleTouched.disconnect();

		std::vector<boost::weak_ptr<PartInstance> > parts;
		PartInstance::findParts(this, parts);
		DragUtilities::unJoinFromOutsiders(parts);

		Humanoid* humanoid = Humanoid::modelIsCharacter(getParent());
		PartInstance* head = humanoid->getHead();
		PartInstance* handle = getHandle();
		if (handle)
			handle->setCanCollide(false);   // 0059dd80, 2008 addition to the donor body

		buildWeld(head, handle, humanoid->getTopOfHead(), attachmentPoint, "HeadWeld");
	}

	// 005b1fc0 (donor Accoutrement::downFrom_Equipped)
	void Accoutrement::downFrom_Equipped()
	{
		ModelInstance* character = NULL;

		if (weld)
		{
			PartInstance* part = weld->getPart0();
			if (part)
				character = dynamic_cast<ModelInstance*>(part->getParent());

			weld->setParent(NULL);
			weld.reset();
		}

		if (Humanoid::modelIsCharacter(character))
		{
			G3D::CoordinateFrame cf = character->getLocation();
			G3D::Vector3 pos = cf.translation;
			pos.y += 4.0f;
			pos += cf.lookVector() * 8.0f;

			PartInstance* handle = getHandle();
			if (handle)
			{
				handle->setCanCollide(true);   // 0059dd80, 2008 addition to the donor body
				handle->moveToPoint(pos);
				handle->setRotationalVelocity(G3D::Vector3(1.0f, 1.0f, 1.0f));
			}
		}

		onCameraNear(999.0f);
		connectTouchEvent();
	}

	// 005b1d70 (donor Accoutrement::connectTouchEvent)
	void Accoutrement::connectTouchEvent()
	{
		if (PartInstance* handle = getHandle())
			handleTouched = PartInstance::event_Touched.connect(handle, boost::bind(&Accoutrement::onEvent_HandleTouched, this, _1), 10);
		else
			handleTouched.disconnect();
	}

	// 005b1620 (registry placeholder func_005b1620; the handleTouched bind target of connectTouchEvent 005b1d70, vtable
	// slot reference at 005b1da2). openrbx Accoutrement::onEvent_HandleTouched: IN_WORKSPACE (+0x154 == 2), the touching
	// part's parent (+0x104) through Humanoid::modelIsCharacter 005d9a20 and getTorso 005d8b10, no Accoutrement child
	// yet (findFirstChildOfType<Accoutrement> 005b1520) -> setParent 0055a8f0.
	void Accoutrement::onEvent_HandleTouched(boost::shared_ptr<Instance> other)
	{
		if (backendAccoutrementState == IN_WORKSPACE)
		{
			Instance* character = other->getParent();

			if (Humanoid* humanoid = Humanoid::modelIsCharacter(character))
			{
				if (humanoid->getTorso() && !character->findFirstChildOfType<Accoutrement>())
					setParent(character);
			}
		}
	}

	// 005b1110 (openrbx 0x005baec0): updateDesiredState 005b10a0 unless the child is this; the by-value child
	// shared_ptr is released on return.
	void Accoutrement::onEvent_AddedBackend(boost::shared_ptr<Instance> child)
	{
		if (child.get() != this)
			updateDesiredState();
	}

	// 005b1190 (openrbx 0x005baf40): the removed child being the weld (+0x134) drops the state to NOTHING first.
	void Accoutrement::onEvent_RemovedBackend(boost::shared_ptr<Instance> child)
	{
		if (child.get() != this)
		{
			if (child.get() == weld.get())
				setDesiredState(NOTHING, ServiceProvider::findServiceProvider(this));
			updateDesiredState();
		}
	}

	// 005b15e0 (openrbx 0x005bb390)
	void Accoutrement::dropAllOthers(ModelInstance* model, Accoutrement* accoutrement)
	{
		Workspace* workspace = Workspace::findWorkspace(model);
		if (workspace)
		{
			while (Accoutrement* other = model->findFirstChildOfType<Accoutrement>())
			{
				if (other != accoutrement)
					other->setParent(workspace);
			}
		}
	}

	void Accoutrement::setAttachmentPos(const G3D::Vector3& v)
	{
		setAttachmentPoint(G3D::CoordinateFrame(attachmentPoint.rotation, v));
	}

	Hat::Hat()
	{
		setName("Hat");
	}
}

// Name registrations emitted by this unit (bytes and sX relocation identity proven against the 2008-06 client).
template void RBX::Name::callDoDeclare<RBX::sAccoutrement>();
template void RBX::Name::callDoDeclare<RBX::sHat>();

// 2008-06 native RBX::Accoutrement members (inactive), original unit v8datamodel/Accoutrement.cpp, 005b0820..005b2ebf in
// the application range 005b0000..005bc000. Built against the committed native v8datamodel/Accoutrement.h (read-only).
// Verified by tests/record_native_app_unit5b0_2008.py (receipt app-unit5b0-2008-working.json).
#include "v8xml/XmlElement.h"
#include "Network/Players.h"

namespace RBX
{
	// Property descriptors of the unit (static initializers 007f4fb0..007f5190, counted by appearance-working.json);
	// defined here because setAttachmentPoint raises prop_AttachmentPoint (00976d20).
	// INFERRED: the one definition lives in Accoutrement.cpp (same original unit, external linkage); these are references.
	extern Reflection::PropDescriptor<Accoutrement, G3D::CoordinateFrame> prop_AttachmentPoint;
	extern Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentPos;
	extern Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentForward;
	extern Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentUp;
	extern Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentRight;
	extern Reflection::PropDescriptor<Accoutrement, int> prop_BackendAccoutrementState;

	// @005b0840: name_name 00975338, findAttribute 0057c2b0, getValue 0057c360, "BackendAccoutrementState" 00834a0c,
	// Instance::readProperty 00559170
	// Exact with the public Name::name member read directly: through the inline Name::toString() (marked "guess" in
	// util/Name.h) the string pointer lands in eax and binder in edx, the original has them in edx / eax.
	// Rejected: donor nested ifs with name->toString() (eax/edx swap at 005b0873); a single combined
	// `attrib && getValue && toString() ==` condition (identical codegen, same swap).
	void Accoutrement::readProperty(const XmlElement* propertyElement, IReferenceBinder& binder)
	{
		const Name* name = NULL;
		if (const XmlAttribute* attrib = propertyElement->findAttribute(name_name))
		{
			if (attrib->getValue(name))
			{
				if (name->name == "BackendAccoutrementState")
					return;
			}
		}
		Instance::readProperty(propertyElement, binder);
	}

	// @005b08a0: findFirstChildByName 00557950 ("Handle" 00834a28), dynamic_cast Instance -> PartInstance
	const PartInstance* Accoutrement::getHandleConst() const
	{
		return dynamic_cast<PartInstance*>(findFirstChildByName("Handle"));
	}

	// @005b0b70 (ILocation this): PartInstance::getCoordinateFrame 00598cb0, CoordinateFrame() 004782d0
	const G3D::CoordinateFrame Accoutrement::getLocation() const
	{
		const PartInstance* handle = getHandleConst();
		return handle ? handle->getCoordinateFrame() : G3D::CoordinateFrame();
	}

	// @005b2670: CoordinateFrame != 004765e0, find<Workspace> 00491e50, raiseDrawChanged (Notifier raise 00576940
	// at Workspace +0x344), raisePropertyChanged 0040db00 (prop_AttachmentPoint 00976d20), weld (+0x134) setC1 005e44c0
	void Accoutrement::setAttachmentPoint(const G3D::CoordinateFrame& value)
	{
		if (value != attachmentPoint)
		{
			attachmentPoint = value;
			if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
				workspace->raiseDrawChanged();
			raisePropertyChanged(prop_AttachmentPoint);
			if (weld)
				weld->setC1(attachmentPoint);
		}
	}

	// @005b2750
	void Accoutrement::setAttachmentForward(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = attachmentPoint;
		G3D::Vector3 oldX = c.rotation.getColumn(0);
		G3D::Vector3 oldY = c.rotation.getColumn(1);
		G3D::Vector3 z = -v.direction();
		G3D::Vector3 x = oldY.cross(z);
		x.unitize();
		G3D::Vector3 y = z.cross(x);
		y.unitize();
		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);
		setAttachmentPoint(c);
	}

	// @005b28d0 (copies as in setAttachmentRight; the x87 order needs both copies of the first cross product)
	void Accoutrement::setAttachmentUp(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = attachmentPoint;
		G3D::Vector3 col0 = c.rotation.getColumn(0);
		G3D::Vector3 oldZ = c.rotation.getColumn(2);
		G3D::Vector3 y = v.direction();
		G3D::Vector3 yc = y;
		G3D::Vector3 oldX = col0;
		G3D::Vector3 z = oldX.cross(yc);
		z.unitize();
		G3D::Vector3 yy = y;
		G3D::Vector3 zc = z;
		G3D::Vector3 x = yy.cross(zc);
		x.unitize();
		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);
		setAttachmentPoint(c);
	}

	// @005b2a40 (copies of the direction and the old column are needed for the x87 order the bytes show)
	void Accoutrement::setAttachmentRight(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = attachmentPoint;
		G3D::Vector3 col1 = c.rotation.getColumn(1);
		G3D::Vector3 oldZ = c.rotation.getColumn(2);
		G3D::Vector3 x = v.direction();
		G3D::Vector3 xc = x;
		G3D::Vector3 oldY = col1;
		G3D::Vector3 z = xc.cross(oldY);
		z.unitize();
		G3D::Vector3 xx = x;
		G3D::Vector3 zc = z;
		G3D::Vector3 y = zc.cross(xx);
		y.unitize();
		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);
		setAttachmentPoint(c);
	}

	// The state-machine members and writeUnlocked are declared in v8datamodel/Accoutrement.h (donor shape).

	// @005b1480: writeUnlocked 00976cad; new(0x28) XmlElement(tag_External 00975358, InstanceHandle(this) 00594e00)
	// 00417510; Instance::write 00558c50
	XmlElement* Accoutrement::write()
	{
		if (!writeUnlocked)
			return new XmlElement(tag_External, InstanceHandle(this));
		else
			return Instance::write();
	}

	// Inlined into updateDesiredState 005b10a0: Humanoid::modelIsCharacter 005d9a20, Humanoid::getTorso 005d8b10
	// (neg/sbb/and 4: EQUIPPED with a torso, else NOTHING); IN_WORKSPACE when the parent is no character.
	Accoutrement::AccoutrementState Accoutrement::computeDesiredState(Instance* testParent)
	{
		Humanoid* humanoid = Humanoid::modelIsCharacter(testParent);
		if (!humanoid)
			return IN_WORKSPACE;
		if (!humanoid->getTorso())
			return NOTHING;
		return EQUIPPED;
	}

	// Inlined into updateDesiredState 005b10a0: getHandleConst 005b08a0, Workspace::contextInWorkspace 005a33d0,
	// then the parent (+0x104).
	Accoutrement::AccoutrementState Accoutrement::computeDesiredState()
	{
		if (!getHandleConst())
			return NOTHING;
		if (!Workspace::contextInWorkspace(this))
			return HAS_HANDLE;
		return computeDesiredState(getParent());
	}

	// @005b10a0: getHandleConst, Workspace::contextInWorkspace 005a33d0, Humanoid::modelIsCharacter 005d9a20,
	// Humanoid::getTorso 005d8b10, findServiceProvider 004898d0, setDesiredState 005b2510
	void Accoutrement::updateDesiredState()
	{
		setDesiredState(computeDesiredState(), ServiceProvider::findServiceProvider(this));
	}

	// @005b25f0: findServiceProvider(oldParent / newParent), backendProcessing 00495eb0, Instance::onAncestorChanged 0055acc0
	void Accoutrement::onAncestorChanged(const AncestorChanged& event)
	{
		const ServiceProvider* oldProvider = ServiceProvider::findServiceProvider(event.oldParent);
		const ServiceProvider* newProvider = ServiceProvider::findServiceProvider(event.newParent);
		if (oldProvider)
		{
			if (Network::Players::backendProcessing(oldProvider, true))
				setDesiredState(NOTHING, oldProvider);
			else
				backendAccoutrementState = NOTHING;
		}
		Instance::onAncestorChanged(event);
		if (newProvider && Network::Players::backendProcessing(newProvider, true))
			updateDesiredState();
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class RBX::Notifier<RBX::Workspace,RBX::DrawChanged>;
template class boost::shared_ptr<RBX::Weld>;
template class std::vector<RBX::Listener<RBX::Workspace,RBX::DrawChanged> *,std::allocator<RBX::Listener<RBX::Workspace,RBX::DrawChanged> *> >;

namespace RBX
{
	// INFERRED: askSetParent is defined inline in Accoutrement.h (ICF-folded with askAddChild at 00565ff0).
	// Taking its address forces the out-of-line copy: mov al,1 / ret 4.
	bool (Accoutrement::* const accoutrementAskSetParentAnchor)(const Instance*) const = (bool (Accoutrement::*)(const Instance*) const)0;
}

// 005b1e50: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "util/Name.h"

namespace RBX {

// INFERRED: noinline like downFrom_InCharacter in Accoutrement.cpp; the exe calls 005b1e50 from setDesiredState, joined into one TU MSVC inlines it.
__declspec(noinline) void Accoutrement::upTo_InCharacter()
{
	characterChildAdded = Instance::event_childAdded.connect(getParent(), boost::bind(&Accoutrement::onEvent_AddedBackend, this, _1), 10);
	characterChildRemoved = Instance::event_childRemoved.connect(getParent(), boost::bind(&Accoutrement::onEvent_RemovedBackend, this, _1), 10);
}

}

// INFERRED: the target is a compiler-generated adjustor{68} thunk (sub ecx,0x44; jmp vector deleting dtor)
// for a secondary-base vtable slot.
// INFERRED: as in the same-shape twin, the thunk is produced by defining the
// virtual destructor of Accoutrement out of line.
// INFERRED: assumes the real header declares a virtual ~Accoutrement() that can be defined here.

namespace RBX {

} // namespace RBX

// INFERRED: the target is a compiler-generated adjustor thunk
// (sub ecx,0xc4 ; jmp real vector-deleting dtor) for the secondary base at
// offset 196 of RBX::Accoutrement. Defining the real class's virtual
// destructor out of line makes the compiler emit the vtable and the thunk.
// INFERRED: the header was not visible; I assumed it declares the destructor.

namespace RBX {

} // namespace RBX

// INFERRED: the target is the compiler-generated adjustor{16} thunk
// (this -= 16; jmp Accoutrement::`vector deleting destructor') for the
// secondary-base vtable slot. Defining the real destructor out of line makes
// the compiler emit the deleting-destructor and its adjustor thunk.
namespace RBX {

} // namespace RBX

namespace RBX {

} // namespace RBX

// INFERRED: sub_004306c0 (placeholder name for 004306c0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/DataModel.h"

namespace RBX { class DataModel; }

extern boost::shared_ptr<RBX::DataModel> activeDocDataModel;

boost::shared_ptr<RBX::DataModel> sub_004306c0()
{
    return activeDocDataModel;
}

// 00432790 ??$create@VHat@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VHat@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "util/Object.h"

template boost::shared_ptr<RBX::Hat> RBX::Creatable<RBX::Instance>::create<RBX::Hat>();

// INFERRED: actual ABI is cdecl, out-pointer first plus 6 value args (ret 0), not thiscall.
// INFERRED: layout of the 0x28-byte product; vtable at 0x834b20 comes from the disassembly.
struct Local_005b13d0 {
    virtual void f0();
    int pad4;
    int a8, aC, a10;
    int pad14;
    int a18, a1C, a20;
    int pad24;
};

extern "C" void* fn_006a0920(unsigned size);

extern "C" Local_005b13d0** fn_005b13d0(Local_005b13d0** out, int a2, int a3, int a4, int a5, int a6, int a7)
{
    Local_005b13d0* p = 0;
    void* mem = fn_006a0920(0x28);
    if (mem) {
        p = (Local_005b13d0*)mem;
        // vtable store 0x834b20 implied by virtual class; INFERRED
        p->a8 = a2;
        p->aC = a3;
        p->a10 = a4;
        p->a18 = a5;
        p->a1C = a6;
        p->a20 = a7;
        *out = p;
        return out;
    }
    *out = 0;
    return out;
}

// INFERRED: sub_004325a0 (placeholder name for 004325a0 from the identity tier; body byte-proved against the native headers by the placeholder lane)

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004325a0()
{
	return Creatable<Instance>::create<Accoutrement>();
}

}

// 2008-06 native Notifier<FillToolColor, BrickColor>::raise(event, listener) of the CMainFrame translation unit
// (inactive). Flags: the CMainFrame*.cpp document profile with std-noinline-string: the CMainFrame-unit copy
// 004305f0 calls the MSVCP90 c_str import inside its catch, where an inline-string build matches only the World
// AutoJoin COMDAT twin 005e95c0 (moved here from NotifierRaiseTemplatesB2008.cpp).
//   004305f0 (registry placeholder func_004305f0, 176 B, ret 8): the read-only util/Events.h raise(event, listener)
//   body (listener->onEvent(this, event) in try; catch std::exception -> StandardOut "Exception caught in onEvent. %s"
//   0080b9c4); its caller is raise(BrickColor) 00430e10.
#include "v8datamodel/ToolsPart.h"

namespace RBX
{
	template void Notifier<FillToolColor, BrickColor>::raise(BrickColor, Listener<FillToolColor, BrickColor>*) const;
}

#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
// Out-of-line RefPropDescriptor<Humanoid, PartInstance> constructor instance 005da4e0 (called by the four reference-property
// initializers 007f6314/6374/63d4/6434: Torso, LeftLeg, RightLeg, WalkToPart). It is a member template, so no explicit
// instantiation emits it; /Ob0 plus a never-called function that constructs one keeps the out-of-line copy (same trick as
// HumanoidMaxHealthProp.cpp for 005da980). Includes copied from Humanoid2008Parts.cpp (donor Connector selection).
#include "util/NativeContentProvider.h"
#include "humanoid/Humanoid2008.h"

namespace RBX
{
	Reflection::RefPropDescriptor<Humanoid, PartInstance>* forceRefPropDescriptorCtor()
	{
		return new Reflection::RefPropDescriptor<Humanoid, PartInstance>("Torso", "Data", &Humanoid::getTorso, &Humanoid::setTorso,
		                                                                 Reflection::PropertyDescriptor::UI);
	}
}
