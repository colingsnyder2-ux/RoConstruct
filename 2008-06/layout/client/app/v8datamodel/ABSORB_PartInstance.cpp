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
	// STOPGAP: preserve target's right-to-left getValue evaluation in Vector3 property equality.
	namespace Reflection
	{
		template <>
		bool TypedPropertyDescriptor<G3D::Vector3>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
	}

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
	const Reflection::PropDescriptor<PartInstance, G3D::Color3> PartInstance::prop_Color(
		"Color", "Appearance", &PartInstance::getColor3, &PartInstance::setColor3, Reflection::PropertyDescriptor::LEGACY);
	// 009762d0: "BrickColor" descriptor (initializer 007f4690: getter 004e5b90 getColor, setter setColor 0059df40,
	// strings 0082f710 / 008329ac, flags 5 = the default STANDARD; donor v8datamodel/PartInstance.cpp prop_BrickColor).
	const Reflection::PropDescriptor<PartInstance, BrickColor> PartInstance::prop_BrickColor(
		"BrickColor", "Appearance", &PartInstance::getColor, &PartInstance::setColor, Reflection::PropertyDescriptor::STANDARD);
	// 0094a248: donor `const char* category_Part = "Part";` (a writable pointer in .data, value 008329ec "Part"): the
	// initializers 007f45d0 / 007f4930 / 007f49f0 / 007f4a50 / 007f4ab0 load the category from it instead of pushing a
	// literal.
	const char* category_Part = "Part";
	// 0097603c: file-local UI "Shape" descriptor (initializer 007f45d0: getter getPartType 005cc410, setter
	// setPartTypeUi 0059ebe0, EnumPropDescriptor ctor 0059d130, "Shape" 00833148, UI; donor prop_shapeUi).
	Reflection::EnumPropDescriptor<PartInstance, Part::PartType> prop_shapeUi(
		"Shape", category_Part, &PartInstance::getPartType, &PartInstance::setPartTypeUi, Reflection::PropertyDescriptor::UI);
	// 00976250: file-local UI "Size" descriptor raised by setPartSizeXml (initializer 007f4930; donor prop_SizeUi).
	Reflection::PropDescriptor<PartInstance, G3D::Vector3> prop_SizeUi(
		"Size", category_Part, &PartInstance::getPartSizeUi, &PartInstance::setPartSizeUi, Reflection::PropertyDescriptor::UI);
	// 009761b8: file-local "Friction" descriptor raised by setFriction (donor prop_Friction).
	Reflection::PropDescriptor<PartInstance, float> prop_Friction(
		"Friction", category_Part, &PartInstance::getFriction, &PartInstance::setFriction, Reflection::PropertyDescriptor::STANDARD);
	// 009760e8: file-local UI "formFactor" descriptor (initializer 007f49f0: getter 00598bd0, setter setFormFactorUi
	// 0059dfa0, "formFactor" 008331b0, UI; donor prop_formFactorUi).
	Reflection::EnumPropDescriptor<PartInstance, PartInstance::FormFactor> prop_formFactorUi(
		"formFactor", category_Part, &PartInstance::getFormFactor, &PartInstance::setFormFactorUi, Reflection::PropertyDescriptor::UI);
	// 009762ec: file-local "FormFactor" descriptor (initializer 007f4a50, setter 0059df70, getter 00598bd0, STREAMING).
	Reflection::EnumPropDescriptor<PartInstance, PartInstance::FormFactor> prop_formFactor(
		"FormFactor", category_Part, &PartInstance::getFormFactor, &PartInstance::setFormFactorXml, Reflection::PropertyDescriptor::STREAMING);
	// 00975f90: file-local "Elasticity" descriptor (initializer 007f4ab0, setter 0059e0f0).
	Reflection::PropDescriptor<PartInstance, float> prop_Elasticity(
		"Elasticity", category_Part, &PartInstance::getElasticity, &PartInstance::setElasticity, Reflection::PropertyDescriptor::STANDARD);
	// 00975fc8: file-local "DraggingV1" descriptor (initializer 007f4bc0, setter 0059dd20).
	Reflection::PropDescriptor<PartInstance, bool> prop_Dragging(
		"DraggingV1", "Behavior", &PartInstance::getDragging, &PartInstance::setDragging, Reflection::PropertyDescriptor::STREAMING);

	// 00598d20: getter of the "CanCollide" descriptor (initializer 007f4892). Reads Primitive +0xa8 (dragging) and
	// +0xab; the 2008 +0xab flag is the inverted collide flag (setter 0059dd80 stores !value there), which the shared
	// Primitive header currently names canSleep.
	// dedup: RBX::PartInstance::getCanCollide defined in Fn_00598d20.obj




	// 0059dd80: setter of the "CanCollide" descriptor (initializer 007f487b); Primitive 005e75e0, prop 00976000.
	void PartInstance::setCanCollide(bool value)
	{
		value = !value;
		if (value != primitive.getCanSleep())
		{
			primitive.setCanSleep(value);
			raisePropertyChanged(prop_CanCollide);
		}
	}

	// 00598d90
	// dedup: RBX::PartInstance::getExtentsLocal defined in Fn_00598d90.obj




	// 00975f89: debug flag (rbxgs patch name showContactPoints), the byte before highlightSleepParts 00975f8a in the
	// 0x975f89..8f run of PartInstance debug bools; tested first by shouldRender3dAdorn 00599fa0 (00599ff6) and by the
	// contact loop of render3dAdorn 0059e4d0 (0059e99e). Zero-initialized like its neighbours.
	bool PartInstance::showContactPoints = false;

	// 0059b4f0: Workspace::getWorldIfInWorkspace 005a3390, Array append 0059a190,
	// Dragger::safeMoveNoDrop 00610930 with World contact manager (+0x84 in the 2008 World: native-headers/engine-world,
	// as Humanoid::getContactManager 005d77b0 reads), Vector3::zero 0096f044.
	void PartInstance::safeMove()
	{
		if (World* world = Workspace::getWorldIfInWorkspace(this))
		{
			G3D::Array<Primitive*> temp;
			temp.append(&primitive);
			Dragger::safeMoveNoDrop(temp, G3D::Vector3::zero(), world->getContactManager());
		}
	}

	// 0059c640 ?findParts@PartInstance@RBX@@SAXPAVInstance@2@AAV?$vector@V?$weak_ptr@VPartInstance@RBX@@@boost@@...@Z
	// (registry name; self-recursive, PartInstance unit neighbours 0059c3b0 vector<weak_ptr<PartInstance> >::push_back
	// and setPartSizeXml 0059db90): shared_from 00618a40, weak_ptr temporary, numChildren 0048ae20 per iteration,
	// inline getChild over children (+0x108). Donor PartInstance.cpp shape.
	void PartInstance::findParts(Instance* instance, std::vector<boost::weak_ptr<RBX::PartInstance>>& parts)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
			parts.push_back(shared_from(part));

		for (size_t i = 0; i < instance->numChildren(); i++)
		{
			findParts(instance->getChild(i), parts);
		}
	}

	// 0059d370: GuidItem<Instance>::registerGuid 0049bba0, Primitive::setGuid 005e7450 (guid at +0x8)
	// dedup: RBX::PartInstance::onGuidChanged defined in Fn_0059d370.obj





	// 0059db90: Vector3::xxx 00518630, getGridCorner 005e82e0 / setGridSize 005e8470 / setGridCorner 005e8500,
	// prop_Size 00976148 then prop_SizeUi 00976250, PersistentPart (+0x398) dirty, onExtentsChanged (vtable +0x50).
	void PartInstance::setPartSizeXml(const G3D::Vector3& rbxSize)
	{
		if (rbxSize != primitive.getGridSize())
		{
			G3D::Vector3 newRbxSize = partType == Part::BLOCK_PART ? rbxSize : rbxSize.xxx();
			if (legacyOffset.get())
			{
				G3D::CoordinateFrame oldCorner = primitive.getGridCorner();
				primitive.setGridSize(newRbxSize);
				primitive.setGridCorner(oldCorner);
			}
			else
			{
				primitive.setGridSize(newRbxSize);
			}
			raisePropertyChanged(prop_Size);
			raisePropertyChanged(prop_SizeUi);
			PersistentPart.setDirty();
			onExtentsChanged();
		}
	}

	// 0059dc70 (registry placeholder func_0059dc70): setter of the UI "Size" descriptor prop_SizeUi (initializer 007f4930).
	// Donor PartInstance::setPartSizeUi; BRICK y * 5/6 (00826e60), PLATE y * 2.5 (008288c0), uiToXmlSize 00599eb0,
	// setPartSizeXml 0059db90, safeMove 0059b4f0. INFERRED: destroyJoints 00598c70 / join 00598c90 (AppUnit598PartInstance.cpp)
	// are expanded inline (getWorldIfInWorkspace 005a3390, World::destroyJoints 005ea4c0 / createJoints 005ea5d0 on the
	// embedded primitive +0x228), as the original unit inlines its own definitions.
	void PartInstance::setPartSizeUi(const G3D::Vector3& uiSize)
	{
		if (World* world = Workspace::getWorldIfInWorkspace(this))
			world->destroyJoints(&primitive);

		G3D::Vector3 adjustedUiSize = uiSize;

		switch (formFactor)
		{
		case BRICK:
			adjustedUiSize.y = uiSize.y * 5.0f/6.0f;
			break;
		case PLATE:
			adjustedUiSize.y = uiSize.y * 2.5f;
			break;
		}

		setPartSizeXml(uiToXmlSize(adjustedUiSize));
		safeMove();

		if (World* world = Workspace::getWorldIfInWorkspace(this))
			world->createJoints(&primitive);
	}

	// 0059dd20: setter of prop_Dragging (00975fc8); Primitive::setDragging 005e8050, dragging at Primitive +0xa8 (+0x2d0).
	void PartInstance::setDragging(bool value)
	{
		if (value != primitive.getDragging())
		{
			primitive.setDragging(value);
			raisePropertyChanged(prop_Dragging);
		}
	}

	// 0059dd50: setter of the "RenderImportance" descriptor (initializer 007f48d0); renderImportance +0x224,
	// prop_RenderImportance 0097626c.
	void PartInstance::setRenderImportance(float value)
	{
		if (value != getRenderImportance())
		{
			renderImportance = value;
			raisePropertyChanged(prop_RenderImportance);
		}
	}

	// 0059ddf0: setter of the "Locked" descriptor (initializer 007f47b0); locked +0x1f0, prop_Locked 009760cc.
	void PartInstance::setPartLocked(bool value)
	{
		if (value != getPartLocked())
		{
			locked = value;
			raisePropertyChanged(prop_Locked);
		}
	}

	// 0059dee0 (registry placeholder func_0059dee0): alphaModifier +0x328, raises prop_Transparency 00976128. Also
	// inlined into onCameraNear 0059e430, render3dAdorn 0059e80d and 0062d241.
	void PartInstance::setAlphaModifier(float value)
	{
		if (value != alphaModifier)
		{
			alphaModifier = value;
			raisePropertyChanged(prop_Transparency);
		}
	}

	// 0059e430: ICameraSubject override (this = PartInstance + 0x3fc; vtordisp thunk 0059ec90). Constants
	// 0081e380 = 3.0f, 00826e74 = 6.0f, 00819bac = 0.5f; setAlphaModifier inlined.
	void PartInstance::onCameraNear(float distance)
	{
		if (distance < 3.0f)
			setAlphaModifier(0.0f);
		else if (distance < 6.0f)
			setAlphaModifier(0.5f);
		else
			setAlphaModifier(1.0f);
	}

	// 0059df40: color +0x1e4, prop_BrickColor 009762d0 then prop_Color 0097610c
	// dedup: RBX::PartInstance::setColor defined in Fn_0059df40.obj









	// 0059df10: setter of the "Reflectance" descriptor (initializer 007f4750); reflectance +0x1ec, prop_Reflectance 0097601c.
	void PartInstance::setReflectance(float value)
	{
		if (value != getReflectance())
		{
			reflectance = value;
			raisePropertyChanged(prop_Reflectance);
		}
	}

	// 0059df70: setter of prop_formFactor (009762ec, initializer 007f4a50); formFactor +0x1e0.
	void PartInstance::setFormFactorXml(FormFactor value)
	{
		if (value != getFormFactor())
		{
			formFactor = value;
			raisePropertyChanged(prop_formFactor);
		}
	}

	// 0059dfa0 (registry placeholder func_0059dfa0): setter of the UI "formFactor" descriptor prop_formFactorUi
	// (initializer 007f49f0). Donor PartInstance::setFormFactorUi: setFormFactorXml 0059df70 inlined, the grid size
	// (+0x2c4 geometry +4: getPartSizeUi 00598ce0 inlined), G3D::max(1.0, iRound(y)) through fistp/fild, uiToXmlSize
	// 00599eb0, setPartSizeXml 0059db90, safeMove 0059b4f0. INFERRED: destroyJoints / join expanded inline (see above).
	void PartInstance::setFormFactorUi(FormFactor value)
	{
		if (partType != Part::BLOCK_PART)
			value = SYMETRIC;

		if (value != getFormFactor())
		{
			if (World* world = Workspace::getWorldIfInWorkspace(this))
				world->destroyJoints(&primitive);

			setFormFactorXml(value);

			G3D::Vector3 uiSize = primitive.getGeometry()->getGridSize();
			uiSize.y = G3D::max<float>(1.0, G3D::iRound(uiSize.y));

			G3D::Vector3 xmlSize = uiToXmlSize(uiSize);
			setPartSizeXml(xmlSize);
			safeMove();

			if (World* world = Workspace::getWorldIfInWorkspace(this))
				world->createJoints(&primitive);
		}
	}

	// 0059e090: clamp to [0, 2] (0081c434 = 2.0f), Primitive::setFriction 005e7600, prop_Friction 009761b8
	void PartInstance::setFriction(float friction)
	{
		float newFriction = G3D::clamp(friction, 0.0f, 2.0f);
		if (newFriction != primitive.getFriction())
		{
			primitive.setFriction(newFriction);
			raisePropertyChanged(prop_Friction);
		}
	}

	// 0059e0f0: clamp to [0, 1], Primitive::setElasticity 005e7640 (elasticity Primitive +0xb4), prop_Elasticity 00975f90
	void PartInstance::setElasticity(float elasticity)
	{
		float newElasticity = G3D::clamp(elasticity, 0.0f, 1.0f);
		if (newElasticity != primitive.getElasticity())
		{
			primitive.setElasticity(newElasticity);
			raisePropertyChanged(prop_Elasticity);
		}
	}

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
	void PartInstance::render3dAdorn(Adorn* adorn)
	{
		if (partType == Part::CYLINDER_PART || SurfacesNeedAdorn)
			Draw::partAdorn(getPart(), adorn, Controller::controllerTypeToColor(getTopPVController()->getControllerType()));

		if (highlightSleepParts && primitive.getAssembly())
		{
			Sim::AssemblyState sleepStatus = (Sim::AssemblyState)AssemblyLayout::getSleepStatus(primitive.getAssembly());

			if (sleepStatus != Sim::ANCHORED && sleepStatus != Sim::AWAKE)
			{
				G3D::Color3 sleepColor;

				switch (sleepStatus)
				{
				case Sim::RECURSIVE_WAKE_PENDING:
				case Sim::WAKE_PENDING:
					sleepColor = G3D::Color3::purple();
					break;
				case Sim::SLEEPING_CHECKING:
					sleepColor = G3D::Color3::orange();
					break;
				case Sim::SLEEPING_DEEPLY:
					sleepColor = G3D::Color3::yellow();
					break;
				default:
					sleepColor = sleepColor;
					break;
				}

				Draw::selectionBox(getPart(), adorn, sleepColor);
			}
		}

		if (highlightAwakeParts && primitive.getAssembly())
		{
			Sim::AssemblyState sleepStatus = (Sim::AssemblyState)AssemblyLayout::getSleepStatus(primitive.getAssembly());

			if (sleepStatus != Sim::ANCHORED && sleepStatus != Sim::SLEEPING_DEEPLY)
			{
				G3D::Color3 wakeColor;

				switch (sleepStatus)
				{
				case Sim::AWAKE:
					wakeColor = G3D::Color3::red();
					break;
				case Sim::SLEEPING_CHECKING:
					wakeColor = G3D::Color3::orange();
					break;
				case Sim::RECURSIVE_WAKE_PENDING:
				case Sim::WAKE_PENDING:
					wakeColor = G3D::Color3::purple();
					break;
				default:
					wakeColor = wakeColor;
					break;
				}

				Draw::selectionBox(getPart(), adorn, wakeColor);
			}
		}

		if (showPartCoord)
			renderCoordinateFrame(adorn);

		if (showAnchoredParts && primitive.getAnchor())
		{
			float transparency = 1.0f - alpha();
			G3D::Color4 color(G3D::Color3::gray(), transparency);
			const G3D::CoordinateFrame& cframe = primitive.getCoordinateFrame();

			DrawAdorn::partSurface(getPart(), Math::getClosestObjectNormalId(G3D::Vector3(0.0f, -1.0f, 0.0f), cframe.rotation), adorn, color);
		}

		if (showUnalignedParts && !aligned())
			Draw::selectionBox(getPart(), adorn, G3D::Color3::yellow());

		if (showSpanningTree)
		{
			setAlphaModifier(0.3f);

			Assembly* assembly = primitive.getAssembly();
			if (assembly && &primitive == AssemblyLayout::getRootPrimitive(assembly))
			{
				adorn->setObjectToWorldMatrix(G3D::CoordinateFrame(primitive.getCoordinateFrame().translation));

				if (primitive.getAnchor())
				{
					adorn->sphere(G3D::Sphere(G3D::Vector3::zero(), 0.5f), G3D::Color3::green(), G3D::Color4::clear());
				}
				else
				{
					G3D::Vector3 boxSize = G3D::Vector3::one() * 0.25f;
					adorn->box(G3D::AABox(-boxSize, boxSize), G3D::Color3::green(), G3D::Color4::clear());
				}
			}
		}

		// 0059e99e..0059eb0d: per contact (Primitive::getContact 005e7af0, count at Primitive +0x20), per connector
		// (Contact slot 8 numConnectors +0x20, slot 9 getConnector +0x24): GeoPair::computePosition 00599250 on
		// connector +0x8, CoordinateFrame(position) through slot +0x38, then slot +0x44 with an inlined Sphere (vtable
		// 00827404, inlined Vector3::zero static 0096f044 / guard 0096f050, radius 0.5f 00819bac), Color4(Color3::red()
		// 005148b0) and Color4::clear() 007baf10.
		if (showContactPoints)
		{
			for (int i = 0; i < primitive.getNumContacts(); ++i)
			{
				Contact* contact = primitive.getContact(i);
				for (int j = 0; j < contact->numConnectors(); ++j)
				{
					G3D::Vector3 position = contact->getConnector(j)->getGeoPair().computePosition();
					adorn->setObjectToWorldMatrix(G3D::CoordinateFrame(position));
					adorn->sphere(G3D::Sphere(G3D::Vector3::zero(), 0.5f), G3D::Color3::red(), G3D::Color4::clear());
				}
			}
		}
	}

	// 0059eb50 (registry placeholder func_0059eb50): setter of prop_shapeXml (009760a8, "shape", initializer 007f4570,
	// STREAMING); also called by setPartTypeUi 0059ebe0. Donor PartInstance::setPartTypeXml: partType +0x1dc,
	// Primitive::setPrimitiveType 005e86f0 (BLOCK_PART -> GEOMETRY_BLOCK 2, else GEOMETRY_BALL 1), the inlined
	// setFormFactorXml(SYMETRIC) (formFactor +0x1e0, prop_formFactor 009762ec), prop_shapeXml then prop_shapeUi
	// (0097603c), PersistentPart (+0x398) dirty, IRenderable::shouldRenderSetDirty 005dd540 (+0x1cc), onExtentsChanged
	// (vtable +0x50).
	void PartInstance::setPartTypeXml(Part::PartType _type)
	{
		if (getPartType() != _type)
		{
			partType = _type;
			primitive.setPrimitiveType(_type == Part::BLOCK_PART ? Geometry::GEOMETRY_BLOCK : Geometry::GEOMETRY_BALL);

			if (partType != Part::BLOCK_PART)
				setFormFactorXml(SYMETRIC);

			raisePropertyChanged(prop_shapeXml);
			raisePropertyChanged(prop_shapeUi);

			PersistentPart.setDirty();
			shouldRenderSetDirty();
			onExtentsChanged();
		}
	}

	// 0059ebe0 (registry placeholder func_0059ebe0): setter of the UI "Shape" descriptor prop_shapeUi (initializer
	// 007f45d0). Donor PartInstance::setPartTypeUi: setPartTypeXml 0059eb50, then for a non-block part the grid size
	// (getPartSizeUi 00598ce0 inlined) through uiToXmlSize 00599eb0 into setPartSizeXml 0059db90 and safeMove 0059b4f0;
	// safeMove again. INFERRED: destroyJoints / join expanded inline (see setPartSizeUi).
	void PartInstance::setPartTypeUi(Part::PartType _type)
	{
		if (getPartType() != _type)
		{
			if (World* world = Workspace::getWorldIfInWorkspace(this))
				world->destroyJoints(&primitive);

			setPartTypeXml(_type);

			if (_type != Part::BLOCK_PART)
			{
				G3D::Vector3 uiSize = primitive.getGeometry()->getGridSize();
				G3D::Vector3 xmlSize = uiToXmlSize(uiSize);
				setPartSizeXml(xmlSize);
				safeMove();
			}

			safeMove();

			if (World* world = Workspace::getWorldIfInWorkspace(this))
				world->createJoints(&primitive);
		}
	}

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
const Reflection::PropDescriptor<PartInstance, G3D::CoordinateFrame> PartInstance::prop_CFrame(
    "CFrame", "Data", &PartInstance::getCoordinateFrame, &PartInstance::setCoordinateFrame,
    Reflection::PropertyDescriptor::STANDARD);
Reflection::PropDescriptor<PartInstance, G3D::Vector3> prop_PositionUi(
    "Position", "Data", &PartInstance::getTranslationUi, &PartInstance::setTranslationUi,
    Reflection::PropertyDescriptor::UI);
// 007f43f0 / 007f4450 (static init, 0x97632c / 0x976310): openrbx PartInstance.cpp prop_Velocity / prop_RotVelocity,
// flags 5 (STANDARD default), category "Data" 0x822490, getters 00599850 / 00599870.
Reflection::PropDescriptor<PartInstance, G3D::Vector3> prop_Velocity(
    "Velocity", "Data", &PartInstance::getLinearVelocity, &PartInstance::setLinearVelocity,
    Reflection::PropertyDescriptor::STANDARD);
Reflection::PropDescriptor<PartInstance, G3D::Vector3> prop_RotVelocity(
    "RotVelocity", "Data", &PartInstance::getRotationalVelocity, &PartInstance::setRotationalVelocity,
    Reflection::PropertyDescriptor::STANDARD);

void PartInstance::setCoordinateFrame(const G3D::CoordinateFrame& value)
{
    Primitive* storage = &primitive;
    const G3D::CoordinateFrame& current = storage->getCoordinateFrame();
    const G3D::CoordinateFrame* source = &value;
    if (*source != current) {
        G3D::CoordinateFrame newValue = *source;
        Math::orthonormalizeIfNecessary(newValue.rotation);
        if (newValue != storage->getCoordinateFrame()) {
            storage->setCoordinateFrame(newValue);
            PersistentPart.setDirty();
            onExtentsChanged();
        }
        raisePropertyChanged(prop_CFrame);
        raisePropertyChanged(prop_PositionUi);
    }
}
void PartInstance::setTranslationUi(const G3D::Vector3& value)
{
    G3D::CoordinateFrame current = primitive.getCoordinateFrame();
    if (current.translation != value) {
        current.translation = value;
        World* world = Workspace::getWorldIfInWorkspace(this);
        if (world) world->destroyJoints(&primitive);
        setCoordinateFrame(current);
        safeMove();
        world = Workspace::getWorldIfInWorkspace(this);
        if (world) world->createJoints(&primitive);
    }
}
// Body getters through the embedded primitive's body (+0x2c8), each an updatePV 00599360 call then a field
// address/value of the 2008 Body (Body2008.h: mass +0x8c, pv +0x94; pv.position.translation +0xb8, pv.velocity
// linear +0xc4 / rotational +0xd0). Identities: 00599830 is the getter of prop_PositionUi (static init 007f4390
// stores it), 00599850 / 00599870 the getters of prop_Velocity / prop_RotVelocity (007f43f0 / 007f4450); 00598cc0
// is the float() BoundFuncDesc target of the static init 007f4530 (descriptor 0x976288; openrbx PartInstance
// "GetMass" -> getMass). Registry placeholders func_00599830/50/70, func_00598cc0.
// 00598cc0
float PartInstance::getMass()
{
    return primitive.getBody()->getMass();
}
// 00599830
const G3D::Vector3& PartInstance::getTranslationUi() const
{
    return primitive.getBody()->getPos();
}
// 00599850
const G3D::Vector3& PartInstance::getLinearVelocity() const
{
    return primitive.getBody()->getVelocity().linear;
}
// 00599870
const G3D::Vector3& PartInstance::getRotationalVelocity() const
{
    return primitive.getBody()->getVelocity().rotational;
}
// 0059da10 (registry func_0059da10): openrbx PartInstance::setLinearVelocity; body +0x2c8 (embedded primitive's
// body), updatePV 00599360, Body::setVelocity 00614040, raisePropertyChanged(prop_Velocity 0x97632c).
void PartInstance::setLinearVelocity(const G3D::Vector3& set)
{
    Velocity vel = primitive.getBody()->getVelocity();
    if (vel.linear != set) {
        vel.linear = set;
        primitive.getBody()->setVelocity(vel);
        raisePropertyChanged(prop_Velocity);
    }
}
// 0059dad0 (registry func_0059dad0): openrbx PartInstance::setRotationalVelocity (prop_RotVelocity 0x976310).
void PartInstance::setRotationalVelocity(const G3D::Vector3& set)
{
    Velocity vel = primitive.getBody()->getVelocity();
    if (vel.rotational != set) {
        vel.rotational = set;
        primitive.getBody()->setVelocity(vel);
        raisePropertyChanged(prop_RotVelocity);
    }
}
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

void RBX::recoveredPVLocalFrame(const PV& source, const G3D::CoordinateFrame& local, PV& result)
{
    recoveredFrameMultiply(source.position, local, result.position);
    result.velocity = source.velocityAtPoint(result.position.translation);
}

#include <new>

namespace RBX {

// INFERRED: minimal stand-in for RBX::TextureId (only used as template argument here)
class TextureId {};

namespace Reflection {

// INFERRED: base descriptor class; its vtable (0x80b730) is restored at the end
// of the inlined destructor chain. Layout: vptr at +0, 0x18 bytes of state.
class PropertyDescriptor
{
public:
    PropertyDescriptor();                 // INFERRED: defined elsewhere
    virtual ~PropertyDescriptor() {}
    char pad[0x18];
};

// INFERRED: BoundProp owns a heap buffer at +0x1c which is freed on destruction.
template<class V, int replicate>
class BoundProp : public PropertyDescriptor
{
public:
    BoundProp();                          // INFERRED: defined elsewhere
    ~BoundProp()
    {
        if (owned)
            operator delete(owned);
    }
    void* owned;
};

} // namespace Reflection

class Sky
{
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;

} // namespace RBX

namespace RBX {
    class TextureId {};

    namespace Reflection {
        // INFERRED: base descriptor with a virtual destructor, 0x18 bytes (vptr + 5 ints).
        class PropDescriptorBase {
        public:
            int pad[5];
            PropDescriptorBase() {}
            virtual ~PropDescriptorBase() throw() {}
        };

        // INFERRED: owning buffer member (string/vector-like) at offset 0x18.
        struct OwnedBuffer {
            void* p;
            OwnedBuffer() : p(0) {}
            ~OwnedBuffer() throw() { if (p) ::operator delete(p); }
        };

        template<class T, int N>
        class BoundProp : public PropDescriptorBase {
        public:
            OwnedBuffer owned;
            BoundProp() {}
        };
    }

    Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

#include <boost/weak_ptr.hpp>
#include <vector>

namespace RBX {
void collectDragParts(const std::vector<Instance*>& instances, std::vector<boost::weak_ptr<PartInstance> >& parts)
{
    for (unsigned i = 0; i < instances.size(); ++i)
        PartInstance::findParts(instances[i], parts);
}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::vector<RBX::Instance *,std::allocator<RBX::Instance *> >;

// RBX::PartInstance::onTouchThisStep (placeholder func_0059d7f0, 171 B) of the PartInstance unit 00598000..005a0000.
// Identity: the only caller is Workspace::step 005a2580 (005a26a2), which walks the touch / touch-other part Arrays
// and passes touchOtherParts[i] by value to touchParts[i]; the body fires PartInstance::event_Touched (00976164)
// through SignalDesc fire 0049d200 on the SignalSource subobject (+0x14) with the part converted to
// shared_ptr<Instance>. Statement shape from the 2007 analog (tools/openrbx v8datamodel/PartInstance.cpp).

namespace RBX
{
	// 0059d7f0
	void PartInstance::onTouchThisStep(boost::shared_ptr<PartInstance> other)
	{
		event_Touched.fire(this, other);
	}
}

#include "util/NativeContentProvider.h"
#include "v8datamodel/DataModel.h"
#include "tool/ShootTools.h"

namespace RBX {
boost::shared_ptr<PartInstance> SlingshotTool::createProjectile() {
 std::vector<boost::shared_ptr<Instance> > result;
 ServiceProvider::create<ContentProvider>(workspace)->load(ContentId::fromAssets("Fonts\\SlingshotPellet.rbxm"), result);
 return boost::shared_static_cast<PartInstance>(result.front());
}
}

// 2008-06 native SpecialShape::getAlpha (inactive). Flags copied from SpecialShape.cpp (the SpecialShape unit). Its
// declaration `const float getAlpha() const;` is in v8datamodel/custommesh.h (the header its caller
// ViewNewPartMaterial.cpp uses), not yet in native-headers/v8datamodel/SpecialShape.h, so the body lives in this small
// unit on custommesh.h instead of SpecialShape.cpp (whose guarded SPECIALSHAPE_HEADER_DECLARES_GETALPHA copy was moved here).
#include "v8datamodel/custommesh.h"

namespace RBX
{
	// 0059eca0 (registry placeholder func_0059eca0): donor custommesh.cpp getAlpha, the first body of the SpecialShape unit
	// (just before the FactoryProduct<SpecialShape> destructor 0059ece0). Parent +0x104, dynamic_cast to PartInstance
	// (??_R0 0092dd50), then PartInstance::alpha() = 1 - (1 - transparency +0x1e8) * alphaModifier +0x328 (the
	// part-embedded PartInstance layout).
	const float SpecialShape::getAlpha() const
	{
		Instance* parent = getParent();
		if (!parent)
			return 0.0f;

		if (PartInstance* part = dynamic_cast<PartInstance*>(parent))
			return part->alpha();

		return 0.0f;
	}
}
