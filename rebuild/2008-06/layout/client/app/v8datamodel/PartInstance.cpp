// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8world/World.h"
#include "tool/Dragger.h"
#include <G3D/g3dmath.h>
#include <G3D/Sphere.h>
#include <G3D/AABox.h>
#include "v8world/AssemblyLayout.h" // 2008 sleepInfo +0x18 / root primitive views (render3dAdorn)
#include "v8world/Controller.h"
#include "AppDraw/Draw.h"
#include "AppDraw/DrawAdorn.h"
#include "RbxGraphics/Adorn.h"
#include "util/Math.h"
#include "v8world/Contact2008.h"    // 2008 Contact slot 8 numConnectors (+0x20) / slot 9 getConnector (+0x24)
#include "v8kernel/Connector2008.h" // ContactConnector::getGeoPair (+0x8), GeoPair2008.h computePosition 00599250
#include "reflection/property.h"
#include "G3D/CoordinateFrame.h"
#include "v8xml/XmlElement.h"
#include "reflection/reflection.h"
#include "CRenderSettings.h"
#include "reflection/enumconverter.h"
#include "PVFrameOps.h"
#include "reflection/Metadata.h"
#include "v8datamodel/Hopper.h"
#include "util/Name.h"
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "util/boost.hpp"
#include <G3D/Vector3.h>
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/Accoutrement.h"
#include "util/Object.h"
#include "v8datamodel/Sparkles.h"
#include "v8tree/Instance.h"
#include "v8tree/PropertyChanged.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/ToolsPart.h"
#include "Network/PhysicsSenders2008.h"
#include <RakPeerInterface.h>
#include <GetTime.h>
#include <algorithm>
#include "util/Object.inl"
#include "AppDraw/Part.h"

namespace RBX
{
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

	// 0097610c
	const Reflection::PropDescriptor<PartInstance, G3D::Color3> PartInstance::prop_Color("Color", "Appearance",
	    &PartInstance::getColor3, &PartInstance::setColor3, Reflection::PropertyDescriptor::LEGACY);
	// 009762d0: "BrickColor" descriptor (initializer 007f4690: getter 004e5b90 getColor, setter setColor 0059df40,
	const Reflection::PropDescriptor<PartInstance, BrickColor> PartInstance::prop_BrickColor("BrickColor", "Appearance",
	    &PartInstance::getColor, &PartInstance::setColor, Reflection::PropertyDescriptor::STANDARD);
	// initializers 007f45d0 / 007f4930 / 007f49f0 / 007f4a50 / 007f4ab0 load the category from it instead of pushing a
	// literal.
	const char* category_Part = "Part";
	// 0097603c: file-local UI "Shape" descriptor (initializer 007f45d0: getter getPartType 005cc410, setter
	Reflection::EnumPropDescriptor<PartInstance, Part::PartType> prop_shapeUi("Shape", category_Part,
	    &PartInstance::getPartType, &PartInstance::setPartTypeUi, Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<PartInstance, G3D::Vector3> prop_SizeUi("Size", category_Part,
	    &PartInstance::getPartSizeUi, &PartInstance::setPartSizeUi, Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<PartInstance, float> prop_Friction("Friction", category_Part, &PartInstance::getFriction,
	    &PartInstance::setFriction, Reflection::PropertyDescriptor::STANDARD);
	// 009760e8: file-local UI "formFactor" descriptor (initializer 007f49f0: getter 00598bd0, setter setFormFactorUi
	Reflection::EnumPropDescriptor<PartInstance, PartInstance::FormFactor> prop_formFactorUi("formFactor",
	    category_Part, &PartInstance::getFormFactor, &PartInstance::setFormFactorUi,
	    Reflection::PropertyDescriptor::UI);
	// 009762ec: file-local "FormFactor" descriptor (initializer 007f4a50, setter 0059df70, getter 00598bd0, STREAMING).
	Reflection::EnumPropDescriptor<PartInstance, PartInstance::FormFactor> prop_formFactor("FormFactor", category_Part,
	    &PartInstance::getFormFactor, &PartInstance::setFormFactorXml, Reflection::PropertyDescriptor::STREAMING);
	// 00975f90: file-local "Elasticity" descriptor (initializer 007f4ab0, setter 0059e0f0).
	Reflection::PropDescriptor<PartInstance, float> prop_Elasticity("Elasticity", category_Part,
	    &PartInstance::getElasticity, &PartInstance::setElasticity, Reflection::PropertyDescriptor::STANDARD);
	// 00975fc8: file-local "DraggingV1" descriptor (initializer 007f4bc0, setter 0059dd20).
	Reflection::PropDescriptor<PartInstance, bool> prop_Dragging("DraggingV1", "Behavior", &PartInstance::getDragging,
	    &PartInstance::setDragging, Reflection::PropertyDescriptor::STREAMING);

	// 00598d20: getter of the "CanCollide" descriptor (initializer 007f4892). Reads Primitive +0xa8 (dragging) and
	// +0xab; the 2008 +0xab flag is the inverted collide flag (setter 0059dd80 stores !value there), which the shared
	// Primitive header currently names canSleep.
	bool PartInstance::getCanCollide() const
	{
		return !primitive.getDragging() && !primitive.getCanSleep();
	}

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

	// 00598d70: out-of-line Primitive::getExtentsWorld 00598b60
	Extents PartInstance::getExtentsWorld() const
	{
		return primitive.getExtentsWorld();
	}

	// 00598d90
	Extents PartInstance::getExtentsLocal() const
	{
		return primitive.getExtentsLocal();
	}

	// 0x975f89..8f run of PartInstance debug bools; tested first by shouldRender3dAdorn 00599fa0 (00599ff6) and by the
	// contact loop of render3dAdorn 0059e4d0 (0059e99e). Zero-initialized like its neighbours.
	bool PartInstance::showContactPoints = false;

	// 00599fa0: IRenderable override (this = PartInstance + 0x1cc). Tests the static bools in the order 00975f89
	// (showContactPoints), 8a highlightSleepParts, 8b highlightAwakeParts, 8d showPartCoord, 8c showAnchoredParts,
	// 8e showUnalignedParts, 8f showSpanningTree (render3dAdorn 0059e4d0 reads 8a/8b at 0059e581/0059e633).
	bool PartInstance::shouldRender3dAdorn() const
	{
		return partType == Part::CYLINDER_PART || SurfacesNeedAdorn || showContactPoints || highlightSleepParts ||
		       highlightAwakeParts || showPartCoord || showAnchoredParts || showUnalignedParts || showSpanningTree;
	}

	// 0059b4f0: Workspace::getWorldIfInWorkspace 005a3390, Array append 0059a190,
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

	// 0059c640
	void PartInstance::findParts(Instance* instance, std::vector<boost::weak_ptr<RBX::PartInstance> >& parts)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
			parts.push_back(shared_from(part));

		for (size_t i = 0; i < instance->numChildren(); i++)
		{
			findParts(instance->getChild(i), parts);
		}
	}

	// 0059d370: GuidItem<Instance>::registerGuid 0049bba0, Primitive::setGuid 005e7450 (guid at +0x8)
	void PartInstance::onGuidChanged()
	{
		registerGuid();
		primitive.setGuid(guid);
	}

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

	// 0059dc70: setter of the UI "Size" descriptor prop_SizeUi (initializer 007f4930).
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
			adjustedUiSize.y = uiSize.y * 5.0f / 6.0f;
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

	// 0059ddc0: Primitive::setAnchor 005e80d0, prop_Anchored 00975fe4
	void PartInstance::setAnchored(bool value)
	{
		if (value != primitive.getAnchor())
		{
			primitive.setAnchor(value);
			raisePropertyChanged(prop_Anchored);
		}
	}

	// 0059deb0
	void PartInstance::setTransparency(float value)
	{
		if (value != transparency)
		{
			transparency = value;
			raisePropertyChanged(prop_Transparency);
		}
	}

	// 0059dee0: alphaModifier +0x328, raises prop_Transparency 00976128. Also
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
	void PartInstance::setColor(BrickColor value)
	{
		if (value != color)
		{
			color = value;
			raisePropertyChanged(prop_BrickColor);
			raisePropertyChanged(prop_Color);
		}
	}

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

	// 0059dfa0: setter of the UI "formFactor" descriptor prop_formFactorUi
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

	void PartInstance::render3dAdorn(Adorn* adorn)
	{
		if (partType == Part::CYLINDER_PART || SurfacesNeedAdorn)
			Draw::partAdorn(
			    getPart(), adorn, Controller::controllerTypeToColor(getTopPVController()->getControllerType()));

		if (highlightSleepParts && primitive.getAssembly())
		{
			Sim::AssemblyState sleepStatus =
			    (Sim::AssemblyState)AssemblyLayout::getSleepStatus(primitive.getAssembly());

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
			Sim::AssemblyState sleepStatus =
			    (Sim::AssemblyState)AssemblyLayout::getSleepStatus(primitive.getAssembly());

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

			DrawAdorn::partSurface(getPart(),
			    Math::getClosestObjectNormalId(G3D::Vector3(0.0f, -1.0f, 0.0f), cframe.rotation), adorn, color);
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

		// 0059e99e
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

	// 0059eb50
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

	// 0059ebe0: setter of the UI "Shape" descriptor prop_shapeUi (initializer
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

	// 0059c4a0
	Reflection::EnumDesc<PartInstance::FormFactor>::EnumDesc()
	    : EnumDescriptor("FormFactor", typeid(PartInstance::FormFactor))
	{
		addPair(PartInstance::SYMETRIC, "Symmetric");
		addPair(PartInstance::BRICK, "Brick");
		addPair(PartInstance::PLATE, "Plate");
		addLegacyName("Block", PartInstance::BRICK);
	}
}

#define NATIVE_PRIMITIVE_NATIVE_BODY

namespace RBX
{
	// 007f4330 (static init, 0x976198): "CFrame" ("Data"), flags 5 (STANDARD), getter 00598cb0, setter 0059d8a0.
	const Reflection::PropDescriptor<PartInstance, G3D::CoordinateFrame> PartInstance::prop_CFrame("CFrame", "Data",
	    &PartInstance::getCoordinateFrame, &PartInstance::setCoordinateFrame, Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<PartInstance, G3D::Vector3> prop_PositionUi("Position", "Data",
	    &PartInstance::getTranslationUi, &PartInstance::setTranslationUi, Reflection::PropertyDescriptor::UI);
	// flags 5 (STANDARD default), category "Data" 0x822490, getters 00599850 / 00599870.
	Reflection::PropDescriptor<PartInstance, G3D::Vector3> prop_Velocity("Velocity", "Data",
	    &PartInstance::getLinearVelocity, &PartInstance::setLinearVelocity, Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<PartInstance, G3D::Vector3> prop_RotVelocity("RotVelocity", "Data",
	    &PartInstance::getRotationalVelocity, &PartInstance::setRotationalVelocity,
	    Reflection::PropertyDescriptor::STANDARD);

	void PartInstance::setCoordinateFrame(const G3D::CoordinateFrame& value)
	{
		Primitive* storage = &primitive;
		const G3D::CoordinateFrame& current = storage->getCoordinateFrame();
		const G3D::CoordinateFrame* source = &value;
		if (*source != current)
		{
			G3D::CoordinateFrame newValue = *source;
			Math::orthonormalizeIfNecessary(newValue.rotation);
			if (newValue != storage->getCoordinateFrame())
			{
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
		if (current.translation != value)
		{
			current.translation = value;
			World* world = Workspace::getWorldIfInWorkspace(this);
			if (world)
				world->destroyJoints(&primitive);
			setCoordinateFrame(current);
			safeMove();
			world = Workspace::getWorldIfInWorkspace(this);
			if (world)
				world->createJoints(&primitive);
		}
	}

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

	// body), updatePV 00599360, Body::setVelocity 00614040, raisePropertyChanged(prop_Velocity 0x97632c).
	void PartInstance::setLinearVelocity(const G3D::Vector3& set)
	{
		Velocity vel = primitive.getBody()->getVelocity();
		if (vel.linear != set)
		{
			vel.linear = set;
			primitive.getBody()->setVelocity(vel);
			raisePropertyChanged(prop_Velocity);
		}
	}

	void PartInstance::setRotationalVelocity(const G3D::Vector3& set)
	{
		Velocity vel = primitive.getBody()->getVelocity();
		if (vel.rotational != set)
		{
			vel.rotational = set;
			primitive.getBody()->setVelocity(vel);
			raisePropertyChanged(prop_RotVelocity);
		}
	}
}

// TypedPropertyDescriptor<G3D::CoordinateFrame>::readValue (0059acb0) / writeValue (0059aeb0)

// INFERRED: 0059aeb0 builds each child in place (tag at +0x10, FLOAT 7 at +0x14, float at +0x18) with no call and no
// EH frame, so the (tag, float) constructor that v8xml/XmlElement.h only declares was inline in the original header.
inline XmlNameValuePair::XmlNameValuePair(const RBX::Name& tag, float value)
    : tag(tag),
      valueType(FLOAT),
      floatValue(value)
{
}

namespace RBX
{
	namespace Reflection
	{
		template<>
		void TypedPropertyDescriptor<G3D::CoordinateFrame>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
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
		void TypedPropertyDescriptor<G3D::CoordinateFrame>::writeValue(
		    const DescribedBase* instance, XmlElement* element) const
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

// INFERRED: RBX::Reflection::EnumPropDescriptor::sub_00448c20 (placeholder name for 00448c20)

namespace RBX
{
	namespace Reflection
	{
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

	}
}

#pragma float_control(precise, off)

// 005991c0: recoveredFrameMultiply 005989d0 then PV::velocityAtPoint 00598a60 (both calls).

void RBX::recoveredPVLocalFrame(const PV& source, const G3D::CoordinateFrame& local, PV& result)
{
	recoveredFrameMultiply(source.position, local, result.position);
	result.velocity = source.velocityAtPoint(result.position.translation);
}

namespace RBX
{
	void PartInstance::onTouchThisStep(boost::shared_ptr<PartInstance> other)
	{
		event_Touched.fire(this, other);
	}
}

template class RBX::Reflection::EnumDesc<enum RBX::PartInstance::FormFactor>;

namespace RBX
{
	namespace Reflection
	{
		template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::GraphicsMode>::sub_00448c20(
		    DescribedBase* instance, int intValue) const;
	}
}

// ---- merged from PartInstance_FormFactor.cpp ----
// 00427720: boost machinery instantiated for the functor whose typeid the binary names here
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('ctor', 'functionN', 'void')]

typedef boost::_bi::bind_t<RBX::worker_thread::work_result,
    RBX::worker_thread::work_result (*)(std::basic_string<char, std::char_traits<char>, std::allocator<char> >),
    boost::_bi::list1<boost::_bi::value<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >
    F;

// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF)
void c2770_V8datamodelMiscS_1(F g)
{
	boost::function0<RBX::worker_thread::work_result, std::allocator<boost::function_base> > f(g);
}

// 005c4b20
typedef boost::_bi::bind_t<RBX::worker_thread::work_result,
    RBX::worker_thread::work_result (*)(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, int),
    boost::_bi::list2<boost::_bi::value<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        boost::_bi::value<int> > >
    PingF;

// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF)
void c2770_V8datamodelMiscS_2(PingF g)
{
	boost::function0<RBX::worker_thread::work_result, std::allocator<boost::function_base> > f(g);
}

template class RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance, enum RBX::PartInstance::FormFactor>;
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,
    enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(char const*, char const*,
    RBX::PartInstance::FormFactor (RBX::PartInstance::*)() const,
    void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,
    enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(char const*, char const*,
    RBX::PartInstance::FormFactor (RBX::PartInstance::*)() const,
    void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,
    enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(char const*, char const*,
    RBX::PartInstance::FormFactor (RBX::PartInstance::*)(), void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,
    enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(char const*, char const*,
    RBX::PartInstance::FormFactor (RBX::PartInstance::*)(),
    void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template void RBX::Name::callDoDeclare<RBX::sLegacyHopperService>();

namespace RBX
{
	const Reflection::EnumPropDescriptor<PartInstance, Part::PartType> PartInstance::prop_shapeXml("shape", "Part",
	    &PartInstance::getPartType, &PartInstance::setPartTypeXml, Reflection::PropertyDescriptor::STREAMING);
	const Reflection::PropDescriptor<PartInstance, G3D::Vector3> PartInstance::prop_Size("size", "Part",
	    &PartInstance::getPartSizeXml, &PartInstance::setPartSizeXml,
	    Reflection::PropertyDescriptor::STREAMING); // 00976148
	const Reflection::PropDescriptor<PartInstance, bool> PartInstance::prop_Anchored("Anchored", "Behavior",
	    &PartInstance::getAnchored, &PartInstance::setAnchored, Reflection::PropertyDescriptor::STANDARD);
	const Reflection::PropDescriptor<PartInstance, bool> PartInstance::prop_CanCollide("CanCollide", "Behavior",
	    &PartInstance::getCanCollide, &PartInstance::setCanCollide, Reflection::PropertyDescriptor::STANDARD);
	Reflection::SignalDesc<PartInstance, void(boost::shared_ptr<Instance>)> PartInstance::event_Touched(
	    "Touched", "part");

	void PartInstance::setLocked(Instance* object, bool value)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(object))
		{
			if (value != part->locked)
			{
				part->locked = value;
				part->raisePropertyChanged(prop_Locked);
			}
		}
		else
		{
			for (unsigned int i = 0; i < object->numChildren(); ++i)
				setLocked(object->getChild(i), value);
		}
	}

}

#undef _RELEASEASSERT

namespace RBX
{
	PartInstance::PartInstance()
	    : Base("Part"),
	      partType(Part::BLOCK_PART),
	      formFactor(BRICK),
	      color(BrickColor::lego_194),
	      transparency(0.0f),
	      reflectance(0.0f),
	      locked(false),
	      surfaces(this),
	      renderImportance(0.0f),
	      primitive(Geometry::GEOMETRY_BLOCK),
	      myWorld(NULL),
	      alphaModifier(1.0f),
	      PersistentPart(this, &PartInstance::computePersistentPart),
	      SurfacesNeedAdorn(this, &PartInstance::computeSurfacesNeedAdorn)
	{
		primitive.setSurfaceType(NORM_Y, STUDS);
		primitive.setSurfaceType(NORM_Y_NEG, INLET);
		primitive.setGridSize(G3D::Vector3(4.0f, 1.2f, 2.0f));
		primitive.setFriction(0.3f);
		primitive.setElasticity(0.5f);
		primitive.setAnchor(false);
		primitive.setCanSleep(false);
		primitive.setOwner(this);
		registerGuid();
		primitive.setGuid(guid);
	}

	PartInstance* PartInstance::fromPrimitive(Primitive* p)
	{
		if (p)
			return static_cast<PartInstance*>(p->getOwner());
		else
			return NULL;
	}

	void PartInstance::primitivesToParts(
	    const G3D::Array<Primitive*>& primitives, G3D::Array<boost::shared_ptr<PartInstance> >& parts)
	{
		for (int i = 0; i < primitives.size(); i++)
		{
			PartInstance* part = fromPrimitive(primitives[i]);
			parts.append(shared_from(part));
		}
	}

}

template class RBX::ComputeProp<RBX::Part, RBX::PartInstance>;
template class std::_Container_base_aux_alloc_real<
    std::allocator<RBX::Listener<RBX::PartInstance, RBX::CanAggregateChanged>*> >;
template class std::vector<RBX::Listener<RBX::PartInstance, RBX::CanAggregateChanged>*,
    std::allocator<RBX::Listener<RBX::PartInstance, RBX::CanAggregateChanged>*> >;

namespace RBX
{
	Reflection::SignalDesc<PartInstance, void()> PartInstance::event_OutfitChanged("OutfitChanged");

	void PartInstance::outfitChanged()
	{
		event_OutfitChanged.fire(this);
	}
}

// 00432520 ??$create@VAccoutrement@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VAccoutrement@RBX@@@boost@@XZ: explicit template instantiation

// 005c3370 ?create@Creator@?$FactoryProduct@VSparkles@RBX@@VInstance@2@$1?sSparkles@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@b: explicit template instantiation

namespace RBX
{
	// reflection/property.h declares Property(const Property&) without a body; the original copies the event's two
	// dwords inline at 0040a1dd (same unit-local definition as AppUnit460_2008MarshaledEventData.cpp).
	inline Reflection::Property::Property(const Property& other) : ConstProperty(other) {}

	inline PropertyChanged::PropertyChanged(const PropertyChanged& other) : property(other.property) {}

	inline CanAggregateChanged::CanAggregateChanged(const CanAggregateChanged& other) : canClump(other.canClump) {}

	template void Notifier<Instance, PropertyChanged>::raise(
	    PropertyChanged, Listener<Instance, PropertyChanged>*) const;
	template void Notifier<Instance, PropertyChanged>::raise(PropertyChanged) const throw();
	template void Notifier<PartInstance, CanAggregateChanged>::raise(CanAggregateChanged) const throw();
	template void Notifier<Selection, SelectionChanged>::raise(
	    SelectionChanged, Listener<Selection, SelectionChanged>*) const;
	// Notifier<FillToolColor, BrickColor>::raise(event, listener) 004305f0 moved to FillToolColorRaise.cpp (std-noinline-string).
}

template class RBX::Reflection::BoundFuncDesc<class RBX::Lighting, class G3D::Vector3 __cdecl(void), 0>;
template class RBX::Reflection::BoundFuncDesc<class RBX::Lighting, double __cdecl(void), 0>;
template boost::shared_ptr<RBX::Accoutrement> RBX::Creatable<RBX::Instance>::create<RBX::Accoutrement>();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Sparkles, RBX::Instance,
    RBX::sSparkles>::Creator::create() const;

namespace RBX
{
	bool PartInstance::highlightSleepParts = false; // 00975f8a
	bool PartInstance::highlightAwakeParts = false; // INFERRED: 00975f8b (next byte), zero
	bool PartInstance::showAnchoredParts = false;   // 00975f8c
	bool PartInstance::showPartCoord = false;       // INFERRED: 00975f8d/8e, zero
	bool PartInstance::showUnalignedParts = false;  // 00975f8e
	bool PartInstance::showSpanningTree = false;    // 00975f8f
	bool Workspace::showWorldCoord = false;         // 00976899
	bool Workspace::showHashGrid = false;           // INFERRED: zero

	const Reflection::PropDescriptor<PartInstance, float> PartInstance::prop_RenderImportance("RenderImportance",
	    "Behavior", &PartInstance::getRenderImportance, &PartInstance::setRenderImportance,
	    Reflection::PropertyDescriptor::LEGACY); // 0097626c
	const Reflection::PropDescriptor<PartInstance, float> PartInstance::prop_Transparency("Transparency", "Appearance",
	    &PartInstance::getTransparencyXml, &PartInstance::setTransparency,
	    Reflection::PropertyDescriptor::STANDARD); // 00976128 (init 007f46f0)
	const Reflection::PropDescriptor<PartInstance, float> PartInstance::prop_Reflectance("Reflectance", "Appearance",
	    &PartInstance::getReflectance, &PartInstance::setReflectance,
	    Reflection::PropertyDescriptor::STANDARD); // 0097601c (init 007f4750)
	const Reflection::PropDescriptor<PartInstance, bool> PartInstance::prop_Locked("Locked", "Behavior",
	    &PartInstance::getPartLocked, &PartInstance::setPartLocked,
	    Reflection::PropertyDescriptor::STANDARD); // 009760cc (init 007f47b0)

	namespace Network
	{
		InterpolatingPhysicsReceiver::PartItem::PartItem(const boost::shared_ptr<PartInstance>& part)
		    : part(part),
		      interval(0.0),
		      head(0),
		      count(0)
		{
		}
	}
}

namespace
{
	float physicsResetValue = 2.0f; // 0093cc40 (INFERRED copy; the exe shares one mutable float with resetPhysicsItem)
}

namespace RBX
{
	namespace Network
	{
		PhysicsSender::PartItem::PartItem(boost::shared_ptr<PartInstance> part)
		    : part(part),
		      lastFrame(),
		      accumulated(physicsResetValue),
		      lastSendStep(-1)
		{
		}
	}
}

namespace
{
	void resetPhysicsItem(RBX::Network::PhysicsSender::PartItem& item)
	{
		item.lastFrame = item.part->getCoordinateFrame();
		item.accumulated = physicsResetValue;
		item.lastSendStep = 0;
	}

	bool isCharacterPart(const boost::shared_ptr<RBX::PartInstance>& part, RBX::ModelInstance* character)
	{
		for (RBX::Instance* node = part->getParent(); node; node = node->getParent())
			if (node == character)
				return true;
		return false;
	}
}

#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY

namespace RBX
{
	Reflection::EnumPropDescriptor<PartInstance, Part::PartType>* forcePartTypeProp()
	{
		return new Reflection::EnumPropDescriptor<PartInstance, Part::PartType>("Shape", "Part",
		    &PartInstance::getPartType, &PartInstance::setPartTypeUi, Reflection::PropertyDescriptor::UI);
	}

	Reflection::EnumPropDescriptor<PartInstance, PartInstance::FormFactor>* forceFormFactorProp()
	{
		return new Reflection::EnumPropDescriptor<PartInstance, PartInstance::FormFactor>("formFactor", "Part",
		    &PartInstance::getFormFactor, &PartInstance::setFormFactorUi, Reflection::PropertyDescriptor::UI);
	}

	Reflection::PropDescriptor<PartInstance, G3D::CoordinateFrame>* forceCFrameProp()
	{
		return new Reflection::PropDescriptor<PartInstance, G3D::CoordinateFrame>("CFrame", "Data",
		    &PartInstance::getCoordinateFrame, &PartInstance::setCoordinateFrame,
		    Reflection::PropertyDescriptor::STANDARD);
	}
}

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

namespace RBX
{
	namespace Reflection
	{
		template<>
		EnumDesc<Part::PartType>::EnumDesc() : EnumDescriptor("PartType", typeid(Part::PartType))
		{
			addPair(Part::BALL_PART, "Ball");
			addPair(Part::BLOCK_PART, "Block");
			addPair(Part::CYLINDER_PART, "Cylinder");
		}

	} // namespace Reflection
} // namespace RBX
#pragma float_control(pop)

namespace RBX
{
	template const Name& FactoryProduct<PartInstance, PVInstance, sPart>::getClassName() const;
}


// ---- merged from PartInstanceMethods.cpp ----
#include "v8world/Joints2008.h"
namespace RBX { extern const char sSnap[]; }
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#include "AppDraw/HitTest.h"
#include "v8datamodel/SpawnerService.h"
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/ClickDetector.h"
#include "util/Object.h"
#include "v8datamodel/Hopper.h"
#include "util/Name.h"
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "util/boost.hpp"
#include "v8datamodel/Filters.h"
#include <G3D/AABox.h>
#include <G3D/CollisionDetection.h>

// INFERRED: the shared native util/SurfaceType.h currently stops at GLUE = 4 (proposal sent to its owner: add
// computeSurfacesNeedAdorn 00599640 (cmp eax, 6 / 8 / 7 for ROTATE / ROTATE_P / ROTATE_V) and WorldJointRotate 00645e40.
// Unit-local stand-ins at global scope: once RBX::ROTATE.. exist, lookup inside namespace RBX finds those first.
namespace
{
	const RBX::SurfaceType ROTATE = static_cast<RBX::SurfaceType>(6);
	const RBX::SurfaceType ROTATE_V = static_cast<RBX::SurfaceType>(7);
	const RBX::SurfaceType ROTATE_P = static_cast<RBX::SurfaceType>(8);
}

namespace RBX
{
	// 0059b970: the vtable stores, the ContentId (+0x3c8) / Primitive (+0x228) / IRenderable (+0x1cc) / Notifier member
	// teardown and the tail call of ~DescribedCreatable<PartInstance, PVInstance, sPart> (00598df0 / 00599ea0).
	PartInstance::~PartInstance() {}

	// 00598de0
	Surfaces& PartInstance::getSurfaces()
	{
		return surfaces;
	}

	// 005995f0
	bool PartInstance::nonNullInWorkspace(boost::shared_ptr<PartInstance> part)
	{
		return part.get() && part->myWorld;
	}

	// 00598c70 (BoundFuncDesc "BreakJoints" initializer 007f44be)
	void PartInstance::destroyJoints()
	{
		World* world = Workspace::getWorldIfInWorkspace(this);
		if (world)
			world->destroyJoints(&primitive);
	}

	// 00598c90 (BoundFuncDesc "MakeJoints" initializer 007f44fe)
	void PartInstance::join()
	{
		World* world = Workspace::getWorldIfInWorkspace(this);
		if (world)
			world->createJoints(&primitive);
	}

	// 00599640: SurfaceType 6 / 7 / 8 tests through Surfaces::operator[] 005ecc00 and Surface::getSurfaceType 005f1290
	bool PartInstance::computeSurfacesNeedAdorn() const
	{
		for (int i = 0; i < 6; i++)
		{
			Surface& current = surfaces[(NormalId)i];
			if (current.getSurfaceType() == ROTATE || current.getSurfaceType() == ROTATE_P ||
			    current.getSurfaceType() == ROTATE_V)
				return true;
		}
		return false;
	}

	// 00599730: parentState * *legacyOffset (scoped_ptr +0x19c), then Primitive::setGridCorner 005e8500
	void PartInstance::legacyTraverseState(const G3D::CoordinateFrame& parentState)
	{
		G3D::CoordinateFrame myState = parentState * *legacyOffset;
		primitive.setGridCorner(myState);
	}

	// 00599770: the IControllable override (this = PartInstance + 0x130)
	bool PartInstance::isControllable() const
	{
		for (int i = 0; i < 6; i++)
		{
			Surface& current = surfaces[(NormalId)i];
			if ((current.getSurfaceType() == ROTATE_P || current.getSurfaceType() == ROTATE_V) &&
			    current.isControllable())
				return true;
		}
		return false;
	}

	// 005997c0: PersistentPart +0x398, IsControllable +0x141, SurfacesNeedAdorn +0x3b1, then IRenderable 005dd540
	void PartInstance::onSurfaceChanged(RBX::NormalId surfId)
	{
		PersistentPart.setDirty();
		IsControllable.setDirty();
		SurfacesNeedAdorn.setDirty();
		shouldRenderSetDirty();
	}

	// 005997f0
	void PartInstance::setPhysics(const G3D::CoordinateFrame& value)
	{
		if (value != getCoordinateFrame())
		{
			primitive.setCoordinateFrame(value);
			PersistentPart.setDirty();
			onExtentsChanged();
		}
	}

	// 00598cb0
	const G3D::CoordinateFrame& PartInstance::getCoordinateFrame() const
	{
		return primitive.getCoordinateFrame();
	}

	// 00598cd0: Geometry grid size (Primitive geometry +0x9c, i.e. PartInstance +0x2c4)
	const G3D::Vector3& PartInstance::getPartSizeXml() const
	{
		return primitive.getGeometry()->getGridSize();
	}

	// 00598ce0
	G3D::Vector3 PartInstance::getPartSizeUi() const
	{
		return getPartSizeXml();
	}

	// 00598d10: Primitive dragging +0xa8 (+0x2d0)
	bool PartInstance::getDragging() const
	{
		return primitive.getDragging();
	}

	// 00598d40: Primitive anchored +0xa9 (+0x2d1)
	bool PartInstance::getAnchored() const
	{
		return primitive.getAnchor();
	}

	// 00598d50: Primitive friction +0xb0 (+0x2d8)
	float PartInstance::getFriction() const
	{
		return primitive.getFriction();
	}

	// 00598d60: Primitive elasticity +0xb4 (+0x2dc)
	float PartInstance::getElasticity() const
	{
		return primitive.getElasticity();
	}

	// 005993e0
	G3D::CoordinateFrame PartInstance::worldSnapLocation() const
	{
		G3D::Vector3 halfSize = getPartSizeXml() * 0.5f;

		G3D::Vector3 snapInPart;
		snapInPart.y = -halfSize.y;
		snapInPart.x = halfSize.x - G3D::iRound(floorf(halfSize.x));
		snapInPart.z = halfSize.z - G3D::iRound(floorf(halfSize.z));

		G3D::CoordinateFrame localSnapLocation(snapInPart);
		return primitive.getCoordinateFrame() * localSnapLocation;
	}

	// 005994c0: Math::snapToGrid 005def40 with Dragger::dragSnap 00640470, Math::fuzzyEq 005de2a0
	bool PartInstance::aligned() const
	{
		G3D::CoordinateFrame myCoord = worldSnapLocation();
		G3D::CoordinateFrame myCoordSnapped = Math::snapToGrid(myCoord, Dragger::dragSnap());

		return Math::fuzzyEq(myCoord, myCoordSnapped, 0.00001, 0.00001);
	}

	// 00599220
	Vector6<SurfaceType> Surfaces::surf6() const
	{
		Vector6<SurfaceType> answer;
		for (int i = 0; i < 6; i++)
			answer[i] = (*const_cast<Surfaces*>(this))[(NormalId)i].getSurfaceType();
		return answer;
	}

	// 00599690: Part(type, size, Color4, surf6, cframe) 00598ad0
	Part PartInstance::computePersistentPart() const
	{
		const G3D::CoordinateFrame& cframe = primitive.getCoordinateFrame();
		float transparency = 1.0f - alpha();

		return Part(partType, getPartSizeXml(), G3D::Color4(getColor3(), transparency), surfaces.surf6(), cframe);
	}

	// 00599eb0: Math::iRoundVector3 005de090, BRICK * 1.2f (00832a18) / PLATE * 0.4f (00827278)
	G3D::Vector3 PartInstance::uiToXmlSize(const G3D::Vector3& uiSize) const
	{
		G3D::Vector3 gridUiSize = Math::iRoundVector3(uiSize.max(G3D::Vector3(1.0f, 1.0f, 1.0f)));
		G3D::Vector3 xmlSize = gridUiSize;

		switch (formFactor)
		{
		case BRICK:
			xmlSize.y *= 1.2f;
			break;
		case PLATE:
			xmlSize.y *= 0.4f;
			break;
		}

		return xmlSize;
	}

	// 0059aa90: ComputeProp<Part, PartInstance>::getValue 00599b70
	const Part& PartInstance::getPart() const
	{
		const Part& part = PersistentPart.getValueRef();
		part.coordinateFrame = primitive.getCoordinateFrame();
		return part;
	}

	// 00599f80: Primitive myOwner +0xa4 is the IMoving base at PartInstance +0x1c0
	const RBX::PartInstance* PartInstance::fromPrimitiveConst(const Primitive* p)
	{
		if (p)
			return static_cast<const PartInstance*>(p->getOwner());
		else
			return NULL;
	}

	// 0059a040: __RTDynamicCast, then the recursion over Instance::numChildren 0048ae20
	bool PartInstance::getLocked(Instance* instance)
	{
		PartInstance* thisPart = dynamic_cast<PartInstance*>(instance);

		if (thisPart)
		{
			return thisPart->locked;
		}
		else
		{
			for (size_t i = 0; i < instance->numChildren(); i++)
			{
				if (getLocked(instance->getChild(i)))
					return true;
			}
			return false;
		}
	}

	// 0059ab80: PVInstance::onParentControllerChanged 00608d10, Primitive::setController 005e85e0
	void PartInstance::onParentControllerChanged()
	{
		PVInstance::onParentControllerChanged();
		PersistentPart.setDirty();
		primitive.setController(getTopPVController());
	}

	// 0059b4d0: Notifier<PartInstance, CanAggregateChanged>::raise 0059b220, IRenderable::shouldRenderSetDirty 005dd540
	void PartInstance::onCanAggregateChanged(bool canAggregate)
	{
		Notifier<PartInstance, CanAggregateChanged>::raise(canAggregate);
		shouldRenderSetDirty();
	}

	// 0059aae0
	void PartInstance::onAncestorChanged(const AncestorChanged& event)
	{
		Instance::onAncestorChanged(event);

		World* world = Workspace::getWorldIfInWorkspace(this);
		if (world != myWorld)
		{
			if (myWorld)
			{
				setMovingManager(NULL);
				myWorld->removePrimitive(&primitive);
			}

			myWorld = world;

			if (world)
			{
				world->insertPrimitive(&primitive);
				setMovingManager(Workspace::getMyWorkspaceFast(this));
				primitive.setController(getTopPVController());
			}
		}
	}

	// 00598c60: `jmp PVInstance::onChildAdded` 00608a60
	void PartInstance::onChildAdded(Instance* child)
	{
		PVInstance::onChildAdded(child);
	}

	// 0059abb0: Draw::selectionBox 00677030
	void PartInstance::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		Draw::selectionBox(getPart(), adorn, selectState);
	}

	// 0059abe0: HitTest::hitTest 00677380
	bool PartInstance::hitTest(const G3D::Ray& worldRay, G3D::Vector3& worldHitPoint)
	{
		const G3D::CoordinateFrame& cframe = primitive.getCoordinateFrame();
		G3D::Ray rayInPartCoords = cframe.toObjectSpace(worldRay);
		G3D::Vector3 hitPointInPartCoords;

		if (HitTest::hitTest(getPart(), rayInPartCoords, hitPointInPartCoords, 1.0f))
		{
			const G3D::CoordinateFrame& cframe = primitive.getCoordinateFrame();
			worldHitPoint = cframe.pointToWorldSpace(hitPointInPartCoords);
			return true;
		}
		else
		{
			return false;
		}
	}

	// 0059aa40: SignalDesc::findSignalInstance 0056b620 on event_Touched 00976164
	bool PartInstance::reportTouches() const
	{
		return !event_Touched.empty(this);
	}

	double Workspace::getUnknown0x410() const
	{
		return unknown0x410;
	}

	// 005a0100
	double Workspace::getUnknown0x418() const
	{
		return unknown0x418;
	}

	// 005a0110
	double Workspace::getUnknown0x420() const
	{
		return unknown0x420;
	}

	// 005a0120
	double Workspace::getUnknownSum() const
	{
		return unknown0x420 + unknown0x418 + unknown0x410;
	}
}

// 0048ad70: ServiceProvider::callDoGetClassIndex<RBX::SpawnerService>, a 5-byte jump to 0048a4c0. The functions that pass this thunk to call_once then declare the class name "SpawnerService", the name of RBX::SpawnerService

// 004ac320: forwarding thunk generated from its proven jump target

// INFERRED: sSnap is declared in v8datamodel/JointInstance.h and defined nowhere in the native tree; its value is read from the image.
namespace RBX
{
	const char sSnap[] = "Snap";
}

// 005c0be0 ?create@Creator@?$FactoryProduct@VClickDetector@RBX@@VInstance@2@$1?sClickDetector@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObje: explicit template instantiation


template void RBX::ServiceProvider::callDoGetClassIndex<RBX::SpawnerService>();
template void RBX::Name::callDoDeclare<RBX::sSnap>();
template class RBX::Reflection::BoundFuncDesc<class RBX::ChangeHistoryService,
    struct RBX::Reflection::Tuple __cdecl(void), 0>;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ClickDetector, RBX::Instance,
    RBX::sClickDetector>::Creator::create() const;

namespace RBX
{
	static inline const G3D::Vector3& partSizeXml(const Primitive& primitive)
	{
		return primitive.getGeometry()->getGridSize();
	} // dnr: internal-linkage helpers = the inline getters; a referenced inline member is emitted select-any and dups V8datamodelMiscN

	static inline const G3D::CoordinateFrame& partCoordinateFrame(const Primitive& primitive)
	{
		return primitive.getCoordinateFrame();
	}

	bool PartInstance::resize(NormalId normal, int amount)
	{
		if (amount == 0)
			return false;
		G3D::Vector3 oldSize = partSizeXml(primitive);
		const G3D::CoordinateFrame& current = partCoordinateFrame(primitive);
		G3D::CoordinateFrame oldFrame = current;
		G3D::Vector3 ui;
		G3D::Vector3 delta;
		float sign = normal < 3 ? 1.0f : -1.0f;
		if (partType == Part::BLOCK_PART)
			delta[normal % 3] = static_cast<float>(amount);
		else
			delta = G3D::Vector3(static_cast<float>(amount), static_cast<float>(amount), static_cast<float>(amount));
		ui = oldSize;
		switch (formFactor)
		{
		case BRICK:
			ui.y *= 5.0f / 6.0f;
			break;
		case PLATE:
			ui.y *= 2.5f;
			break;
		}
		G3D::Vector3 newUiSize = ui + delta;
		G3D::Vector3 convertedSize = uiToXmlSize(newUiSize);
		G3D::Vector3 t;
		{
			G3D::Vector3 xmlDelta = convertedSize - oldSize;
			t = oldFrame.vectorToWorldSpace(xmlDelta) * 0.5f * sign;
			t += oldFrame.translation;
		}
		G3D::CoordinateFrame desired(oldFrame.rotation, t);
		setCoordinateFrame(desired);
		{
			G3D::Vector3 finalSize = uiToXmlSize(newUiSize);
			setPartSizeXml(finalSize);
		}
		safeMove(); // 0059e33e calls 0059b4f0 ?safeMove@PartInstance@RBX@@AAEXXZ (not join 00598c90)
		if (Math::fuzzyEq(partCoordinateFrame(primitive), desired, 0.00001f, 0.00001f))
			return true;
		setCoordinateFrame(oldFrame);
		setPartSizeXml(oldSize);
		return false;
	}
}

template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,
    enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(char const*, char const*,
    RBX::PartInstance::FormFactor (RBX::PartInstance::*)() const,
    void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,
    enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(char const*, char const*,
    RBX::PartInstance::FormFactor (RBX::PartInstance::*)() const,
    void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,
    enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(char const*, char const*,
    RBX::PartInstance::FormFactor (RBX::PartInstance::*)(), void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,
    enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(char const*, char const*,
    RBX::PartInstance::FormFactor (RBX::PartInstance::*)(),
    void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('ctor', 'functionN', 'void')]

typedef boost::_bi::bind_t<RBX::worker_thread::work_result, RBX::worker_thread::work_result (*)(std::string),
    boost::_bi::list1<boost::_bi::value<std::string> > >
    F;
template boost::function0<RBX::worker_thread::work_result, std::allocator<boost::function_base> >::function0(
    F, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);

typedef boost::_bi::bind_t<RBX::worker_thread::work_result, RBX::worker_thread::work_result (*)(std::string, int),
    boost::_bi::list2<boost::_bi::value<std::string>, boost::_bi::value<int> > >
    PingF;
template boost::function0<RBX::worker_thread::work_result, std::allocator<boost::function_base> >::function0(
    PingF, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<PingF>::value)>::value), int>::type);

template class RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance, enum RBX::PartInstance::FormFactor>;
template void RBX::Name::callDoDeclare<RBX::sLegacyHopperService>();

#pragma float_control(precise, off)

#undef _RELEASEASSERT

namespace RBX
{
	Surface* PartInstance::getSurface(const G3D::Ray& source, int& faceIndex)
	{
		const G3D::CoordinateFrame& frame = primitive.getCoordinateFrame();
		G3D::Ray ray = frame.toObjectSpace(source);
		const G3D::Vector3& size = primitive.getGridSize();
		float x = size.x * 0.5f;
		float y = size.y * 0.5f;
		float z = size.z * 0.5f;
		Extents bounds(G3D::Vector3(-x, -y, -z), G3D::Vector3(x, y, z));
		const G3D::Vector3& low = bounds.min();
		const G3D::Vector3& high = bounds.max();
		G3D::Vector3 point(0.0f, 0.0f, 0.0f);
		G3D::CollisionDetection::collisionLocationForMovingPointFixedAABox(
		    ray.origin, ray.direction, G3D::AABox(low, high), point);
		for (int i = 0; i < 3; ++i)
		{
			if (point[i] == high[i])
			{
				faceIndex = i;
				return &surfaces[static_cast<NormalId>(i)];
			}
			if (point[i] == low[i])
			{
				faceIndex = i + 3;
				return &surfaces[static_cast<NormalId>(i + 3)];
			}
		}
		return NULL;
	}
}

#undef _RELEASEASSERT

namespace RBX
{
	bool PartInstance::lockedInPlace() const
	{
		bool above = false, below = false;
		const Primitive* p = &primitive;
		Joint* joint = p->getFirstJoint();
		while (joint)
		{
			Edge* edge = joint;
			int type;
			if ((edge->getEdgeType() == Edge::JOINT &&
			        ((type = joint->getJointType()) == Joint::WELD_JOINT || type == Joint::SNAP_JOINT)) ||
			    (edge->getEdgeType() == Edge::JOINT && joint->getJointType() == Joint::MOTOR_JOINT))
			{
				NormalId normal = p == edge->getPrimitive(0)
				                      ? Matrix3ToNormalId(joint->getJointCoord(0).rotation)
				                      : normalIdOpposite(Matrix3ToNormalId(joint->getJointCoord(1).rotation));
				if (normal == NORM_Y)
					above = true;
				else if (normal == NORM_Y_NEG)
					below = true;
			}
			joint = p->getNextJoint(joint);
		}
		return above && below;
	}
}

// PartInstance::setName 00598c20 split out of AppUnit598PartInstance.cpp: its Primitive::setUnknown0x14 declaration comes from the scratch header
#undef _RELEASEASSERT

// INFERRED: the shared native util/SurfaceType.h currently stops at GLUE = 4 (proposal sent to its owner: add
// computeSurfacesNeedAdorn 00599640 (cmp eax, 6 / 8 / 7 for ROTATE / ROTATE_P / ROTATE_V) and WorldJointRotate 00645e40.
// Unit-local stand-ins at global scope: once RBX::ROTATE.. exist, lookup inside namespace RBX

namespace RBX
{
	// 00598c20
	void PartInstance::setName(const std::string& name)
	{
		Instance::setName(name);
		if (name == "Torso")
			primitive.setUnknown0x14(5);
		else
			primitive.setUnknown0x14(1);
	}
}
