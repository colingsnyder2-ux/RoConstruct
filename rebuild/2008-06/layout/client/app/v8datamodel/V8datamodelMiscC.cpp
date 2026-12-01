#include "v8datamodel/PartInstance.h"
#include "util/Math.h"

namespace RBX {
inline const G3D::Vector3& PartInstance::getPartSizeXml() const { return primitive.getGeometry()->getGridSize(); }
inline const G3D::CoordinateFrame& PartInstance::getCoordinateFrame() const { return primitive.getCoordinateFrame(); }
// 0059e150
bool PartInstance::resize(NormalId normal,int amount) {
 if(amount==0)return false;
 G3D::Vector3 oldSize=getPartSizeXml();
 const G3D::CoordinateFrame& current=getCoordinateFrame();
 G3D::CoordinateFrame oldFrame=current;
 G3D::Vector3 ui;
 G3D::Vector3 delta;
 float sign=normal<3?1.0f:-1.0f;
 if(partType==Part::BLOCK_PART)delta[normal%3]=static_cast<float>(amount);
 else delta=G3D::Vector3(static_cast<float>(amount),static_cast<float>(amount),static_cast<float>(amount));
 ui=oldSize; switch(formFactor) {case BRICK:ui.y*=5.0f/6.0f;break;case PLATE:ui.y*=2.5f;break;}
 G3D::Vector3 newUiSize=ui+delta;
 G3D::Vector3 convertedSize=uiToXmlSize(newUiSize);
 G3D::Vector3 t;
 {G3D::Vector3 xmlDelta=convertedSize-oldSize; t=oldFrame.vectorToWorldSpace(xmlDelta)*0.5f*sign; t+=oldFrame.translation;}
 G3D::CoordinateFrame desired(oldFrame.rotation,t);
 setCoordinateFrame(desired);
 {G3D::Vector3 finalSize=uiToXmlSize(newUiSize); setPartSizeXml(finalSize);}
 safeMove(); // 0059e33e calls 0059b4f0 ?safeMove@PartInstance@RBX@@AAEXXZ (not join 00598c90)
 if(Math::fuzzyEq(getCoordinateFrame(),desired,0.00001f,0.00001f))return true;
 setCoordinateFrame(oldFrame); setPartSizeXml(oldSize); return false;
}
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

// 00432790: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8datamodel/Accoutrement.h"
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

// 00432810 ?create@Creator@?$FactoryProduct@VHat@RBX@@VAccoutrement@2@$1?sHat@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@boost@@: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Hat, RBX::Accoutrement, RBX::sHat>::Creator::create() const;
