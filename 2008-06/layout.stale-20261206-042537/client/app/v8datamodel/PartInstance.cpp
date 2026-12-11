// 2008-06 native recovery (inactive): PartInstance property accessors/setters with no other out-of-line definition.
// Layout from native-headers/part-embedded/v8datamodel/PartInstance.h (Primitive embedded at +0x228, IRenderable at
// +0x1cc). Bodies follow the donor tools/rbxgs PartInstance.cpp shape, corrected to the 2008 bytes.
#undef _RELEASEASSERT
// The 2008 Body / Contact / ContactConnector / GeoPair path of part-embedded v8world/Primitive.h (render3dAdorn
// showContactPoints loop: Contact slots 8 / 9, ContactConnector +0x8, GeoPair::computePosition 00599250).
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8world/World.h"
#include "tool/Dragger.h"
#include <G3D/g3dmath.h>
#include <G3D/Sphere.h>
#include <G3D/AABox.h>
#include "v8world/AssemblyLayout.h"  // 2008 sleepInfo +0x18 / root primitive views (render3dAdorn)
#include "v8world/Controller.h"
#include "AppDraw/Draw.h"
#include "AppDraw/DrawAdorn.h"
#include "RbxGraphics/Adorn.h"
#include "util/Math.h"
#include "v8world/Contact2008.h"     // 2008 Contact slot 8 numConnectors (+0x20) / slot 9 getConnector (+0x24)
#include "v8kernel/Connector2008.h"  // ContactConnector::getGeoPair (+0x8), GeoPair2008.h computePosition 00599250

namespace RBX
{
	// Unit-local redeclaration (pattern of BlockBlockContactStep.cpp): Sim::AssemblyState copied from the donor
	// tools/rbxgs v8world/Assembly.h. That header reaches the donor IPipelined -> Kernel -> Body.h, which cannot sit
	// next to the 2008 Body2008.h this unit takes through NATIVE_PRIMITIVE_NATIVE_BODY (C2011); the 2008 values are the
	// same (AssemblyLayout::getSleepStatus, jump tables 0059eb28 / 0059eb3c).
	namespace Sim
	{
		enum AssemblyState
		{
			ANCHORED,
			RECURSIVE_WAKE_PENDING,
			WAKE_PENDING,
			AWAKE,
			SLEEPING_CHECKING,
			SLEEPING_DEEPLY
		};
	}

	// 0097610c: "Color" descriptor (initializer 007f4630, getter getColor3, setter setColor3 0059e3d0, LEGACY). Moved
	// here from InitStatics_PartInstance.cpp (batch 28): taking &setColor3 emits the inline setColor3 COMDAT 0059e3d0 in
	// the unit that defines setColor 0059df40, which the original inlines into it (BrickColor::closest 005b62e0, then the
	// color +0x1e4 compare and both raisePropertyChanged calls).
	// dup5: public: static class RBX::Reflection::PropDescriptor<class RBX::PartInstance,class G3D::Color3> cons defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here
	// 009762d0: "BrickColor" descriptor (initializer 007f4690: getter 004e5b90 getColor, setter setColor 0059df40,
	// strings 0082f710 / 008329ac, flags 5 = the default STANDARD; donor v8datamodel/PartInstance.cpp prop_BrickColor).
	// dup5: public: static class RBX::Reflection::PropDescriptor<class RBX::PartInstance,class RBX::BrickColor>  defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here
	// 0094a248: donor `const char* category_Part = "Part";` (a writable pointer in .data, value 008329ec "Part"): the
	// initializers 007f45d0 / 007f4930 / 007f49f0 / 007f4a50 / 007f4ab0 load the category from it instead of pushing a
	// literal.
	// dup5: char const * const RBX::category_Part defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here
	// 0097603c: file-local UI "Shape" descriptor (initializer 007f45d0: getter getPartType 005cc410, setter
	// setPartTypeUi 0059ebe0, EnumPropDescriptor ctor 0059d130, "Shape" 00833148, UI; donor prop_shapeUi).
	// dup5: class RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::Part::PartType> RBX::pro defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here
	// 00976250: file-local UI "Size" descriptor raised by setPartSizeXml (initializer 007f4930; donor prop_SizeUi).
	// dup5: class RBX::Reflection::PropDescriptor<class RBX::PartInstance,class G3D::Vector3> RBX::prop_SizeUi defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here
	// 009761b8: file-local "Friction" descriptor raised by setFriction (donor prop_Friction).
	// dup5: class RBX::Reflection::PropDescriptor<class RBX::PartInstance,float> RBX::prop_Friction defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here
	// 009760e8: file-local UI "formFactor" descriptor (initializer 007f49f0: getter 00598bd0, setter setFormFactorUi
	// 0059dfa0, "formFactor" 008331b0, UI; donor prop_formFactorUi).
	// dup5: class RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::PartInstance::FormFactor defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here
	// 009762ec: file-local "FormFactor" descriptor (initializer 007f4a50, setter 0059df70, getter 00598bd0, STREAMING).
	// dup5: class RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::PartInstance::FormFactor defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here
	// 00975f90: file-local "Elasticity" descriptor (initializer 007f4ab0, setter 0059e0f0).
	// dup5: class RBX::Reflection::PropDescriptor<class RBX::PartInstance,float> RBX::prop_Elasticity defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here
	// 00975fc8: file-local "DraggingV1" descriptor (initializer 007f4bc0, setter 0059dd20).
	// dup5: class RBX::Reflection::PropDescriptor<class RBX::PartInstance,bool> RBX::prop_Dragging defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 00598d20: getter of the "CanCollide" descriptor (initializer 007f4892). Reads Primitive +0xa8 (dragging) and
	// +0xab; the 2008 +0xab flag is the inverted collide flag (setter 0059dd80 stores !value there), which the shared
	// Primitive header currently names canSleep.
	// dup5: public: bool __thiscall RBX::PartInstance::getCanCollide(void)const  defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059dd80: setter of the "CanCollide" descriptor (initializer 007f487b); Primitive 005e75e0, prop 00976000.
	// dup5: public: void __thiscall RBX::PartInstance::setCanCollide(bool) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 00598d70: out-of-line Primitive::getExtentsWorld 00598b60
	// dup5: public: virtual class RBX::Extents __thiscall RBX::PartInstance::getExtentsWorld(void)const  defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 00598d90
	// dup5: public: virtual class RBX::Extents __thiscall RBX::PartInstance::getExtentsLocal(void)const  defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 00975f89: debug flag (rbxgs patch name showContactPoints), the byte before highlightSleepParts 00975f8a in the
	// 0x975f89..8f run of PartInstance debug bools; tested first by shouldRender3dAdorn 00599fa0 (00599ff6) and by the
	// contact loop of render3dAdorn 0059e4d0 (0059e99e). Zero-initialized like its neighbours.
	// dup5: public: static bool RBX::PartInstance::showContactPoints defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 00599fa0: IRenderable override (this = PartInstance + 0x1cc). Tests the static bools in the order 00975f89
	// (showContactPoints), 8a highlightSleepParts, 8b highlightAwakeParts, 8d showPartCoord, 8c showAnchoredParts,
	// 8e showUnalignedParts, 8f showSpanningTree (render3dAdorn 0059e4d0 reads 8a/8b at 0059e581/0059e633).
	// dup5: public: virtual bool __thiscall RBX::PartInstance::shouldRender3dAdorn(void)const  defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059b4f0: Workspace::getWorldIfInWorkspace 005a3390, Array append 0059a190,
	// Dragger::safeMoveNoDrop 00610930 with World contact manager (+0x84 in the 2008 World: native-headers/engine-world,
	// as Humanoid::getContactManager 005d77b0 reads), Vector3::zero 0096f044.
	// dup5: private: void __thiscall RBX::PartInstance::safeMove(void) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059c640 ?findParts@PartInstance@RBX@@SAXPAVInstance@2@AAV?$vector@V?$weak_ptr@VPartInstance@RBX@@@boost@@...@Z
	// (registry name; self-recursive, PartInstance unit neighbours 0059c3b0 vector<weak_ptr<PartInstance> >::push_back
	// and setPartSizeXml 0059db90): shared_from 00618a40, weak_ptr temporary, numChildren 0048ae20 per iteration,
	// inline getChild over children (+0x108). Donor PartInstance.cpp shape.
	// dup5: public: static void __cdecl RBX::PartInstance::findParts(class RBX::Instance *,class std::vector<cla defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059d370: GuidItem<Instance>::registerGuid 0049bba0, Primitive::setGuid 005e7450 (guid at +0x8)
	// dup5: public: virtual void __thiscall RBX::PartInstance::onGuidChanged(void) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059db90: Vector3::xxx 00518630, getGridCorner 005e82e0 / setGridSize 005e8470 / setGridCorner 005e8500,
	// prop_Size 00976148 then prop_SizeUi 00976250, PersistentPart (+0x398) dirty, onExtentsChanged (vtable +0x50).
	// dup5: public: void __thiscall RBX::PartInstance::setPartSizeXml(class G3D::Vector3 const &) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059dc70 (registry placeholder func_0059dc70): setter of the UI "Size" descriptor prop_SizeUi (initializer 007f4930).
	// Donor PartInstance::setPartSizeUi; BRICK y * 5/6 (00826e60), PLATE y * 2.5 (008288c0), uiToXmlSize 00599eb0,
	// setPartSizeXml 0059db90, safeMove 0059b4f0. INFERRED: destroyJoints 00598c70 / join 00598c90 (AppUnit598PartInstance.cpp)
	// are expanded inline (getWorldIfInWorkspace 005a3390, World::destroyJoints 005ea4c0 / createJoints 005ea5d0 on the
	// embedded primitive +0x228), as the original unit inlines its own definitions.
	// dup5: public: void __thiscall RBX::PartInstance::setPartSizeUi(class G3D::Vector3 const &) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059dd20: setter of prop_Dragging (00975fc8); Primitive::setDragging 005e8050, dragging at Primitive +0xa8 (+0x2d0).
	// dup5: public: void __thiscall RBX::PartInstance::setDragging(bool) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059dd50: setter of the "RenderImportance" descriptor (initializer 007f48d0); renderImportance +0x224,
	// prop_RenderImportance 0097626c.
	// dup5: public: void __thiscall RBX::PartInstance::setRenderImportance(float) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059ddf0: setter of the "Locked" descriptor (initializer 007f47b0); locked +0x1f0, prop_Locked 009760cc.
	// dup5: public: void __thiscall RBX::PartInstance::setPartLocked(bool) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059ddc0: Primitive::setAnchor 005e80d0, prop_Anchored 00975fe4
	// dup5: public: void __thiscall RBX::PartInstance::setAnchored(bool) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059deb0: setter of the "Transparency" descriptor (initializer 007f46fb, getter 00598be0 reads +0x1e8).
	// The identity registry (library-replay) labels this row setAlphaModifier; the descriptor and the +0x1e8 store
	// prove it is setTransparency (transparency +0x1e8, prop_Transparency 00976128). The real setAlphaModifier is the
	// next row 0059dee0 (+0x328, the field onCameraNear 0059e430 writes).
	// dup5: public: void __thiscall RBX::PartInstance::setTransparency(float) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059dee0 (registry placeholder func_0059dee0): alphaModifier +0x328, raises prop_Transparency 00976128. Also
	// inlined into onCameraNear 0059e430, render3dAdorn 0059e80d and 0062d241.
	// dup5: public: void __thiscall RBX::PartInstance::setAlphaModifier(float) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059e430: ICameraSubject override (this = PartInstance + 0x3fc; vtordisp thunk 0059ec90). Constants
	// 0081e380 = 3.0f, 00826e74 = 6.0f, 00819bac = 0.5f; setAlphaModifier inlined.
	// dup5: public: virtual void __thiscall RBX::PartInstance::onCameraNear(float) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059df40: color +0x1e4, prop_BrickColor 009762d0 then prop_Color 0097610c
	// dup5: public: void __thiscall RBX::PartInstance::setColor(class RBX::BrickColor) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059df10: setter of the "Reflectance" descriptor (initializer 007f4750); reflectance +0x1ec, prop_Reflectance 0097601c.
	// dup5: public: void __thiscall RBX::PartInstance::setReflectance(float) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059df70: setter of prop_formFactor (009762ec, initializer 007f4a50); formFactor +0x1e0.
	// dup5: public: void __thiscall RBX::PartInstance::setFormFactorXml(enum RBX::PartInstance::FormFactor) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059dfa0 (registry placeholder func_0059dfa0): setter of the UI "formFactor" descriptor prop_formFactorUi
	// (initializer 007f49f0). Donor PartInstance::setFormFactorUi: setFormFactorXml 0059df70 inlined, the grid size
	// (+0x2c4 geometry +4: getPartSizeUi 00598ce0 inlined), G3D::max(1.0, iRound(y)) through fistp/fild, uiToXmlSize
	// 00599eb0, setPartSizeXml 0059db90, safeMove 0059b4f0. INFERRED: destroyJoints / join expanded inline (see above).
	// dup5: public: void __thiscall RBX::PartInstance::setFormFactorUi(enum RBX::PartInstance::FormFactor) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059e090: clamp to [0, 2] (0081c434 = 2.0f), Primitive::setFriction 005e7600, prop_Friction 009761b8
	// dup5: public: void __thiscall RBX::PartInstance::setFriction(float) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059e0f0: clamp to [0, 1], Primitive::setElasticity 005e7640 (elasticity Primitive +0xb4), prop_Elasticity 00975f90
	// dup5: public: void __thiscall RBX::PartInstance::setElasticity(float) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// The out-of-line GeoPair::computePosition 00599250 (GeoPair2008.h inline, emitted here by the showContactPoints
	// loop) compiles byte-identical to the target, but the proof binder rejects it: its jump-table label $LN10 binds
	// to 0064373a instead of the original 005992b1 (a tool label-identity limit, no codegen difference).

	// 0059e4d0: IRenderable override (this = PartInstance + 0x1cc, like shouldRender3dAdorn 00599fa0). Donor rbxgs
	// PartInstance::render3dAdorn with the 2008 callees: getTopPVController 0059a9e0, Controller::controllerTypeToColor
	// 00614f80, getPart 0059aa90, Draw::partAdorn 006770f0 / selectionBox(Color4) 00676e00, Primitive::getAssembly
	// 005e7570 (called twice per sleep block), the 2008 Clump sleep state [[assembly+0x18]] (AssemblyLayout view),
	// Color3 purple 00514940 / orange 005149b0 / yellow 00514980 / red 005148b0 (2008: AWAKE red, SLEEPING_CHECKING
	// orange, the donor has them the other way round; jump tables 0059eb28 / 0059eb3c), renderCoordinateFrame 00608aa0,
	// gray 00514a20, Math::getClosestObjectNormalId 005de560, DrawAdorn::partSurface 00677630, aligned 005994c0,
	// setAlphaModifier(0.3f) inlined (0059e7f0..0059e821, 0082711c), main primitive [[assembly+0x24]+0x1c],
	// Adorn slots +0x38 setObjectToWorldMatrix / +0x40 box / +0x44 sphere, Sphere 00501d10, Vector3::zero 004782a0,
	// Vector3::one 00599190, AABox 00518ed0, Color4::clear 007baf10, green 005148e0, 0.25f 0083a3e4.
	// dup5: public: virtual void __thiscall RBX::PartInstance::render3dAdorn(class RBX::Adorn *) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059eb50 (registry placeholder func_0059eb50): setter of prop_shapeXml (009760a8, "shape", initializer 007f4570,
	// STREAMING); also called by setPartTypeUi 0059ebe0. Donor PartInstance::setPartTypeXml: partType +0x1dc,
	// Primitive::setPrimitiveType 005e86f0 (BLOCK_PART -> GEOMETRY_BLOCK 2, else GEOMETRY_BALL 1), the inlined
	// setFormFactorXml(SYMETRIC) (formFactor +0x1e0, prop_formFactor 009762ec), prop_shapeXml then prop_shapeUi
	// (0097603c), PersistentPart (+0x398) dirty, IRenderable::shouldRenderSetDirty 005dd540 (+0x1cc), onExtentsChanged
	// (vtable +0x50).
	// dup5: public: void __thiscall RBX::PartInstance::setPartTypeXml(enum RBX::Part::PartType) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059ebe0 (registry placeholder func_0059ebe0): setter of the UI "Shape" descriptor prop_shapeUi (initializer
	// 007f45d0). Donor PartInstance::setPartTypeUi: setPartTypeXml 0059eb50, then for a non-block part the grid size
	// (getPartSizeUi 00598ce0 inlined) through uiToXmlSize 00599eb0 into setPartSizeXml 0059db90 and safeMove 0059b4f0;
	// safeMove again. INFERRED: destroyJoints / join expanded inline (see setPartSizeUi).
	// dup5: public: void __thiscall RBX::PartInstance::setPartTypeUi(enum RBX::Part::PartType) defined in native-classes/PartInstanceProperties.cpp (obj PartInstanceProperties.obj); definition dropped here

	// 0059c4a0 (registry placeholder func_0059c4a0): EnumDesc<PartInstance::FormFactor> constructor, called by its
	// doSingleton 0059c780 (local static 00976490, guard 00976578). EnumDescriptor("FormFactor" 00832df0, typeid
	// 0094ab60) 0056c590, vtable 00832db8, addPair 0064d530 "Symmetric" 00832de4 / "Brick" 00832ddc / "Plate"
	// 00832dd4, then the inline addLegacyName("Block" 00832dcc, BRICK): Name::declare 00553f90, map operator[] 005644a0.
	Reflection::EnumDesc<PartInstance::FormFactor>::EnumDesc()
		: EnumDescriptor("FormFactor", typeid(PartInstance::FormFactor))
	{
		addPair(PartInstance::SYMETRIC, "Symmetric");
		addPair(PartInstance::BRICK, "Brick");
		addPair(PartInstance::PLATE, "Plate");
		addLegacyName("Block", PartInstance::BRICK);
	}
}

// Template member emitted by this unit (0059bc70 deleting-dtor thunk 0059c0f0, body byte-identical to the 2008-06 client).
template class RBX::Reflection::EnumDesc<enum RBX::PartInstance::FormFactor>;

// 2008 Body layout (native-headers/v8kernel/Body2008.h, pv +0x94, velocity +0xc4) for the velocity setters 0059da10 / 0059dad0.
#define NATIVE_PRIMITIVE_NATIVE_BODY

namespace RBX {
// 007f4330 (static init, 0x976198): "CFrame" ("Data"), flags 5 (STANDARD), getter 00598cb0, setter 0059d8a0.
// dup5: public: static class RBX::Reflection::PropDescriptor<class RBX::PartInstance,class G3D::CoordinateFr defined in native-classes/PartInstanceCoordinate.cpp (obj PartInstanceCoordinate.obj); definition dropped here
// dup5: class RBX::Reflection::PropDescriptor<class RBX::PartInstance,class G3D::Vector3> RBX::prop_Position defined in native-classes/PartInstanceCoordinate.cpp (obj PartInstanceCoordinate.obj); definition dropped here
// 007f43f0 / 007f4450 (static init, 0x97632c / 0x976310): openrbx PartInstance.cpp prop_Velocity / prop_RotVelocity,
// flags 5 (STANDARD default), category "Data" 0x822490, getters 00599850 / 00599870.
// dup5: class RBX::Reflection::PropDescriptor<class RBX::PartInstance,class G3D::Vector3> RBX::prop_Velocity defined in native-classes/PartInstanceCoordinate.cpp (obj PartInstanceCoordinate.obj); definition dropped here
// dup5: class RBX::Reflection::PropDescriptor<class RBX::PartInstance,class G3D::Vector3> RBX::prop_RotVeloc defined in native-classes/PartInstanceCoordinate.cpp (obj PartInstanceCoordinate.obj); definition dropped here

// dup5: public: void __thiscall RBX::PartInstance::setCoordinateFrame(class G3D::CoordinateFrame const &) defined in native-classes/PartInstanceCoordinate.cpp (obj PartInstanceCoordinate.obj); definition dropped here
// dup5: public: void __thiscall RBX::PartInstance::setTranslationUi(class G3D::Vector3 const &) defined in native-classes/PartInstanceCoordinate.cpp (obj PartInstanceCoordinate.obj); definition dropped here
// Body getters through the embedded primitive's body (+0x2c8), each an updatePV 00599360 call then a field
// address/value of the 2008 Body (Body2008.h: mass +0x8c, pv +0x94; pv.position.translation +0xb8, pv.velocity
// linear +0xc4 / rotational +0xd0). Identities: 00599830 is the getter of prop_PositionUi (static init 007f4390
// stores it), 00599850 / 00599870 the getters of prop_Velocity / prop_RotVelocity (007f43f0 / 007f4450); 00598cc0
// is the float() BoundFuncDesc target of the static init 007f4530 (descriptor 0x976288; openrbx PartInstance
// "GetMass" -> getMass). Registry placeholders func_00599830/50/70, func_00598cc0.
// 00598cc0
// dup5: public: float __thiscall RBX::PartInstance::getMass(void) defined in native-classes/PartInstanceCoordinate.cpp (obj PartInstanceCoordinate.obj); definition dropped here
// 00599830
// dup5: public: class G3D::Vector3 const & __thiscall RBX::PartInstance::getTranslationUi(void)const  defined in native-classes/PartInstanceCoordinate.cpp (obj PartInstanceCoordinate.obj); definition dropped here
// 00599850
// dup5: public: class G3D::Vector3 const & __thiscall RBX::PartInstance::getLinearVelocity(void)const  defined in native-classes/PartInstanceCoordinate.cpp (obj PartInstanceCoordinate.obj); definition dropped here
// 00599870
// dup5: public: class G3D::Vector3 const & __thiscall RBX::PartInstance::getRotationalVelocity(void)const  defined in native-classes/PartInstanceCoordinate.cpp (obj PartInstanceCoordinate.obj); definition dropped here
// 0059da10 (registry func_0059da10): openrbx PartInstance::setLinearVelocity; body +0x2c8 (embedded primitive's
// body), updatePV 00599360, Body::setVelocity 00614040, raisePropertyChanged(prop_Velocity 0x97632c).
// dup5: public: void __thiscall RBX::PartInstance::setLinearVelocity(class G3D::Vector3 const &) defined in native-classes/PartInstanceCoordinate.cpp (obj PartInstanceCoordinate.obj); definition dropped here
// 0059dad0 (registry func_0059dad0): openrbx PartInstance::setRotationalVelocity (prop_RotVelocity 0x976310).
// dup5: public: void __thiscall RBX::PartInstance::setRotationalVelocity(class G3D::Vector3 const &) defined in native-classes/PartInstanceCoordinate.cpp (obj PartInstanceCoordinate.obj); definition dropped here
}

// TypedPropertyDescriptor<G3D::CoordinateFrame>::readValue (0059acb0) / writeValue (0059aeb0)
#include "reflection/property.h"
#include "G3D/CoordinateFrame.h"
#include "v8xml/XmlElement.h"

// INFERRED: 0059aeb0 builds each child in place (tag at +0x10, FLOAT 7 at +0x14, float at +0x18) with no call and no
// EH frame, so the (tag, float) constructor that v8xml/XmlElement.h only declares was inline in the original header.
inline XmlNameValuePair::XmlNameValuePair(const RBX::Name& tag, float value)
	: tag(tag),
	  valueType(FLOAT),
	  floatValue(value)
{
}

namespace RBX {
namespace Reflection {

template<>
void TypedPropertyDescriptor<G3D::CoordinateFrame>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		G3D::CoordinateFrame frame;
		float value;
		element->findFirstChildByTag(tag_X)->getValue(value);
		frame.translation.x = value;
		element->findFirstChildByTag(tag_Y)->getValue(value);
		frame.translation.y = value;
		element->findFirstChildByTag(tag_Z)->getValue(value);
		frame.translation.z = value;
		element->findFirstChildByTag(tag_R00)->getValue(value);
		frame.rotation[0][0] = value;
		element->findFirstChildByTag(tag_R01)->getValue(value);
		frame.rotation[0][1] = value;
		element->findFirstChildByTag(tag_R02)->getValue(value);
		frame.rotation[0][2] = value;
		element->findFirstChildByTag(tag_R10)->getValue(value);
		frame.rotation[1][0] = value;
		element->findFirstChildByTag(tag_R11)->getValue(value);
		frame.rotation[1][1] = value;
		element->findFirstChildByTag(tag_R12)->getValue(value);
		frame.rotation[1][2] = value;
		element->findFirstChildByTag(tag_R20)->getValue(value);
		frame.rotation[2][0] = value;
		element->findFirstChildByTag(tag_R21)->getValue(value);
		frame.rotation[2][1] = value;
		element->findFirstChildByTag(tag_R22)->getValue(value);
		frame.rotation[2][2] = value;
		getset->setValue(instance, frame);
	}
}


// 0059aeb0
template<>
void TypedPropertyDescriptor<G3D::CoordinateFrame>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	G3D::CoordinateFrame frame = getValue(instance);
	element->addChild(new XmlElement(tag_X, frame.translation.x));
	element->addChild(new XmlElement(tag_Y, frame.translation.y));
	element->addChild(new XmlElement(tag_Z, frame.translation.z));
	element->addChild(new XmlElement(tag_R00, frame.rotation[0][0]));
	element->addChild(new XmlElement(tag_R01, frame.rotation[0][1]));
	element->addChild(new XmlElement(tag_R02, frame.rotation[0][2]));
	element->addChild(new XmlElement(tag_R10, frame.rotation[1][0]));
	element->addChild(new XmlElement(tag_R11, frame.rotation[1][1]));
	element->addChild(new XmlElement(tag_R12, frame.rotation[1][2]));
	element->addChild(new XmlElement(tag_R20, frame.rotation[2][0]));
	element->addChild(new XmlElement(tag_R21, frame.rotation[2][1]));
	element->addChild(new XmlElement(tag_R22, frame.rotation[2][2]));
}

}
}

// INFERRED: RBX::Reflection::EnumPropDescriptor::sub_00448c20 (placeholder name for 00448c20 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/reflection.h"
#include "CRenderSettings.h"
#include "reflection/enumconverter.h"

namespace RBX { namespace Reflection {

template<class Class, typename Enum>
bool EnumPropDescriptor<Class, Enum>::sub_00448c20(DescribedBase* instance, int intValue) const
{
	if (enumDescPtr->isValue(intValue))
	{
		setValue(instance, static_cast<Enum>(intValue));
		return true;
	}
	return false;
}

template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::GraphicsMode>::sub_00448c20(DescribedBase* instance, int intValue) const;

}}

#pragma float_control(precise, off)
#include "../../../../native-classes/PVFrameOps.h"

// 00598a60 ?velocityAtPoint@PV@RBX@@QBE?AVVelocity@2@ABVVector3@G3D@@@Z: core util/PV.h defines PV::velocityAtPoint
// inline in the class, so a second body here was C2084. The compiler keeps the call below out of line and emits the
// header body as a COMDAT, which is byte-exact against 00598a60 (005991c0 calls it), so no body is written here.

// 005991c0: recoveredFrameMultiply 005989d0 then PV::velocityAtPoint 00598a60 (both calls).

// dup5: void __cdecl RBX::recoveredPVLocalFrame(class RBX::PV const &,class G3D::CoordinateFrame const &,cla defined in native-classes/PVFrameOps.cpp (obj PVFrameOps.obj); definition dropped here
