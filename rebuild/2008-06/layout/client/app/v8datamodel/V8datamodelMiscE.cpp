// Original descriptor initializer 007f4b90; signal dispatcher 0059e3a0.
#include "v8datamodel/PartInstance.h"

namespace RBX {
Reflection::SignalDesc<PartInstance, void()> PartInstance::event_OutfitChanged("OutfitChanged");
void PartInstance::outfitChanged() { event_OutfitChanged.fire(this); }
}

#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ResizeTool.h"
#include "StandardVerbs.h"

namespace RBX {
char sResizeTool[] = "Resize";
ResizeTool::ResizeTool(Workspace* w) : Named<ArrowToolBase, sResizeTool>(w), overHandle(false), moveAxis(0), movePerp(0) {}

template<> MouseCommand* TToolVerb<ResizeTool, RunStateVerb>::newMouseCommand() {
    return new ResizeTool(dataModel->getWorkspace());
}

template<> const Name& Named<ArrowToolBase, sResizeTool>::getName() const {
    return NativeToolName<ResizeTool>::get();
}
}

// ownerless:005ee970 - SurfaceEnumPropDescriptor setIndexValue implementation
// draft for identity-session function at 005ee970
// Related to: RBX::Controller::$00W4InputType::?$SurfaceEnumPropDescriptor
// Uses call_once with EnumDesc singleton at 0x5ed690, flag at 0x97b120
#undef _RELEASEASSERT
#include "v8datamodel/Surfaces.h"
#include "reflection/reflection.h"

namespace RBX
{
	template<NormalId face, typename Enum>
	class SurfaceEnumPropDescriptor : public Reflection::EnumPropertyDescriptor
	{
	private:
		template<typename GetFunction, typename SetFunction>
		class GetSetImpl : public Reflection::TypedPropertyDescriptor<Enum>::GetSet
		{
		private:
			GetFunction get;
			SetFunction set;
		public:
			GetSetImpl(GetFunction get, SetFunction set) : get(get), set(set) {}
			virtual bool isReadOnly() const { return false; }
			virtual bool isWriteOnly() const { return false; }
			virtual Enum getValue(const Reflection::DescribedBase* object) const
			{
				PartInstance* o = (PartInstance*)object;
				return (o->getSurfaces()[face].*get)();
			}
			virtual void setValue(Reflection::DescribedBase* object, const Enum& value) const
			{
				PartInstance* o = (PartInstance*)object;
				(o->getSurfaces()[face].*set)(value);
			}
		};
		std::auto_ptr<typename Reflection::TypedPropertyDescriptor<Enum>::GetSet> getset;
	public:
		template<typename GetFunction, typename SetFunction>
		SurfaceEnumPropDescriptor(char const* name, char const* category, GetFunction get, SetFunction set,
			Reflection::PropertyDescriptor::Functionality flags)
			: Reflection::EnumPropertyDescriptor(PartInstance::classDescriptor(), Reflection::EnumDesc<Enum>::singleton(), name, category, flags),
			  getset(new GetSetImpl<GetFunction, SetFunction>(get, set))
		{
		}
		virtual bool isReadOnly() const { return getset->isReadOnly(); }
		virtual bool isWriteOnly() const { return getset->isWriteOnly(); }
		virtual void getVariant(const Reflection::DescribedBase* instance, Reflection::Value& value) const
		{
			value = getset->getValue(instance);
		}
		virtual bool setIndexValue(Reflection::DescribedBase* instance, unsigned index) const
		{
			Enum val;
			if (Reflection::EnumDesc<Enum>::singleton().convertToValue(index, val))
			{
				getset->setValue(instance, val);
				return true;
			}
			return false;
		}
	};

	template SurfaceEnumPropDescriptor<NORM_Y, SurfaceType>::SurfaceEnumPropDescriptor(const char*, const char*, SurfaceType (Surface::*)() const, void (Surface::*)(SurfaceType), Reflection::PropertyDescriptor::Functionality);
	template SurfaceEnumPropDescriptor<NORM_Y, Controller::InputType>::SurfaceEnumPropDescriptor(const char*, const char*, Controller::InputType (Surface::*)() const, void (Surface::*)(Controller::InputType), Reflection::PropertyDescriptor::Functionality);
}

// 2008-06 native RBX::Tool (inactive): state-walk members of the original Tool unit 005fd3a0..006004d0.
// Statement order from donor tools/rbxgs v8datamodel/Tool.cpp (roc_espclaude_cc7153d713b9aac6.cpp.i).
#include "v8datamodel/Tool.h"

namespace RBX
{
	// 005fd3d0: single-instruction tail call. INFERRED: fn_00642fc0 is the unresolved target of the
	// original 5-byte jmp; the name is not in the identity registry, so the member is kept as sub_005fd3d0.
	extern void fn_00642fc0();
	void Tool::sub_005fd3d0()
	{
		fn_00642fc0();
	}

	// 0097b7e0 is the C-linkage data symbol _prop_BackendToolState (identity registry), defined static in
	// native-classes/Tool.cpp. extern "C" reproduces that reference name.
	extern "C" { extern Reflection::PropDescriptor<Tool, int> prop_BackendToolState; }

	// The original unit defines these three helpers with empty bodies (donor 139563-139565). Local
	// inline empty stand-ins reproduce the inlined-to-nothing switch cases and the original 7/6-entry
	// jump tables without redefining Tool members from the separate Tool.cpp unit.
	namespace { inline void emptyUpToWorkspace() {} inline void emptyUpToActivated() {}
	           inline void emptyDownFromWorkspace() {} }

	// 005ff900: walk backendToolState one step at a time toward the desired state.
	// setBackendToolState is inlined here (it lives in the separate Tool.cpp unit); the donor body is
	// switch-on-backendToolState with all 7 up / 6 down enum cases.
	void Tool::setDesiredState(ToolState desiredState, const ServiceProvider* serviceProvider)
	{
		do
		{
			int next;

			if ((int)desiredState > (int)backendToolState)
			{
				switch (backendToolState)
				{
				case HAS_TORSO:    upTo_Equipped();     break;
				case IN_CHARACTER: upTo_HasTorso();     break;
				case IN_WORKSPACE: upTo_InCharacter();  break;
				case HAS_HANDLE:   emptyUpToWorkspace();   break;
				case NOTHING:      connectTouchEvent();    break;
				case EQUIPPED:     emptyUpToActivated();    break;
				case ACTIVATED:    emptyUpToActivated();    break;
				}
				next = (int)backendToolState + 1;
			}
			else if ((int)desiredState < (int)backendToolState)
			{
				switch (backendToolState)
				{
				case EQUIPPED:     downFrom_Equipped();    break;
				case HAS_TORSO:    downFrom_HasTorso();    break;
				case IN_CHARACTER: downFrom_InCharacter(); break;
				case IN_WORKSPACE: emptyDownFromWorkspace();  break;
				case HAS_HANDLE:   handleTouched.disconnect(); break; // downFrom_HasHandle() inlined
				case NOTHING:      emptyDownFromWorkspace(); break;
				}
				next = (int)backendToolState - 1;
			}
			else
			{
				continue;
			}

			// inlined setBackendToolState(next)
			if (next != (int)backendToolState)
			{
				setBackendToolStateNoReplicate(next);
				raisePropertyChanged(prop_BackendToolState);
			}
		}
		while ((int)desiredState != (int)backendToolState);
	}
}

// INFERRED: the target is the compiler-generated vtordisp thunk
// (sub ecx,[ecx-4]; jmp Accoutrement::getLocation @005b0b70). It is emitted
// automatically for the ILocation virtual-base override, so the only source
// to define is the real member below.
#include "v8datamodel/Accoutrement.h"

namespace RBX
{
	// @005b0b70 (ILocation this): PartInstance::getCoordinateFrame 00598cb0, CoordinateFrame() 004782d0
	const G3D::CoordinateFrame Accoutrement::getLocation() const
	{
		const PartInstance* handle = getHandleConst();
		return handle ? handle->getCoordinateFrame() : G3D::CoordinateFrame();
	}
}

// 00432790: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "boost/shared_ptr.hpp"
#include "util/Name.h"

namespace RBX {

template<>
template<>
boost::shared_ptr<Hat> __cdecl Creatable<Instance>::create<Hat>()
{
	return boost::shared_ptr<Hat>(new Hat(), Creatable<Instance>::Deleter());
}

}

// 005b0830 ?getAttachmentPoint@Accoutrement@RBX@@QBEABVCoordinateFrame@G3D@@XZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone

G3D::CoordinateFrame const & RBX::Accoutrement::getAttachmentPoint() const
{
    return attachmentPoint;
}

namespace RBX {
void Accoutrement::downFrom_InCharacter()
{
	characterChildAdded.disconnect();
	characterChildRemoved.disconnect();
}
}

namespace RBX {
void Accoutrement::dropAllOthers(ModelInstance* model, Accoutrement* accoutrement)
{
	Workspace* workspace = Workspace::findWorkspace(model);
	if (workspace)
	{
		Accoutrement* item = model->findFirstChildOfType<Accoutrement>();
		if (item)
		{
			do
			{
				if (item != accoutrement)
					item->setParent(workspace);
				item = model->findFirstChildOfType<Accoutrement>();
			} while (item);
		}
	}
}
}

namespace RBX
{
	const char sHat[] = "Hat";

	// INFERRED: same local template member definitions as native-classes/Accoutrement.cpp (generic ones are not in shared headers).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	template<> Reflection::ClassDescriptor& Reflection::Described<Hat, sHat,
		FactoryProduct<Hat, Accoutrement, sHat> >::classDescriptor() {
		static Reflection::ClassDescriptor descriptor(Accoutrement::classDescriptor(), sHat);
		return descriptor;
	}

	template class FactoryProduct<Hat, Accoutrement, sHat>;
	template DescribedCreatable<Hat, Accoutrement, sHat>::DescribedCreatable();
}

#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/JointInstance.h"

namespace RBX
{
	extern Reflection::PropDescriptor<Accoutrement, G3D::CoordinateFrame> prop_AttachmentPoint;

	void Accoutrement::setAttachmentPoint(const G3D::CoordinateFrame& value)
	{
		if (value != attachmentPoint)
		{
			attachmentPoint = value;

			if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
				workspace->raiseDrawChanged();

			raisePropertyChanged(prop_AttachmentPoint);

			// INFERRED: weld member at +0x134 is an AutoJoint*
			if (weld)
				weld->setC1(attachmentPoint);
		}
	}
}
