// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Clothing.h"
#include "v8datamodel/PartInstance.h"
#include "humanoid/Humanoid2008.h"
#include "Network/Players.h"
#include "v8datamodel/ChangeHistoryService.h"

#include "v8datamodel/ModelInstance.h" // complete type for the askSetParent dynamic_cast (005d7640)
#include "v8datamodel/Decal.h" // native Decal (ShirtGraphic::apply 005d4240, findFirstChildOfType<Decal> 005d41a0)
#include <string>
#include "v8datamodel/BodyColors.h"
#include "util/Object.h"

namespace RBX
{
	const char sShirt[] = "Shirt";
	const char sPants[] = "Pants";
	const char sShirtGraphic[] = "ShirtGraphic";
	const char sClothing[] = "Clothing";
	const char sSkin[] = "Skin";

	// Factory/reflection template members (the generic definitions are not in the shared headers yet).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D()
	{
	}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className()
	{
		return Name::declare<N>();
	}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const
	{
		return className();
	}

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable() : Reflection::Described<C, N, FactoryProduct<C, D, N> >()
	{
	}

	template<>
	Reflection::ClassDescriptor& Reflection::Described<Clothing, sClothing,
	    FactoryProduct<Clothing, CharacterAppearance, sClothing> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), sClothing);
		return descriptor;
	}

	template<>
	Reflection::ClassDescriptor& Reflection::Described<ShirtGraphic, sShirtGraphic,
	    FactoryProduct<ShirtGraphic, CharacterAppearance, sShirtGraphic> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), sShirtGraphic);
		return descriptor;
	}

	template<>
	Reflection::ClassDescriptor& Reflection::Described<Skin, sSkin,
	    FactoryProduct<Skin, CharacterAppearance, sSkin> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), sSkin);
		return descriptor;
	}

	template<>
	Reflection::ClassDescriptor& Reflection::Described<Shirt, sShirt,
	    FactoryProduct<Shirt, Clothing, sShirt> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Clothing::classDescriptor(), sShirt);
		return descriptor;
	}

	template<>
	Reflection::ClassDescriptor& Reflection::Described<Pants, sPants,
	    FactoryProduct<Pants, Clothing, sPants> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Clothing::classDescriptor(), sPants);
		return descriptor;
	}

	template class FactoryProduct<Clothing, CharacterAppearance, sClothing>;
	template class FactoryProduct<ShirtGraphic, CharacterAppearance, sShirtGraphic>;
	template class FactoryProduct<Skin, CharacterAppearance, sSkin>;
	template class FactoryProduct<Shirt, Clothing, sShirt>;
	template class FactoryProduct<Pants, Clothing, sPants>;
	template DescribedCreatable<Clothing, CharacterAppearance, sClothing>::DescribedCreatable();
	template DescribedCreatable<ShirtGraphic, CharacterAppearance, sShirtGraphic>::DescribedCreatable();
	template DescribedCreatable<Skin, CharacterAppearance, sSkin>::DescribedCreatable();
	template DescribedCreatable<Shirt, Clothing, sShirt>::DescribedCreatable();
	template DescribedCreatable<Pants, Clothing, sPants>::DescribedCreatable();

	// Property descriptors (static initializers 007f6010..007f6120).
	Reflection::BoundProp<TextureId, 1> ShirtGraphic::prop_Graphic("Graphic", "Appearance", &ShirtGraphic::graphic,
	    static_cast<void (ShirtGraphic::*)(const Reflection::PropertyDescriptor&)>(&ShirtGraphic::dataChanged),
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Clothing::prop_Outfit1("Outfit1", "Appearance", &Clothing::outfit1,
	    static_cast<void (Clothing::*)(const Reflection::PropertyDescriptor&)>(&Clothing::dataChanged),
	    Reflection::PropertyDescriptor::LEGACY);
	Reflection::BoundProp<TextureId, 1> Clothing::prop_Outfit2("Outfit2", "Appearance", &Clothing::outfit2,
	    static_cast<void (Clothing::*)(const Reflection::PropertyDescriptor&)>(&Clothing::dataChanged),
	    Reflection::PropertyDescriptor::LEGACY);
	static Reflection::PropDescriptor<Shirt, TextureId> prop_ShirtTemplate("ShirtTemplate", "Appearance",
	    &Shirt::getTemplate, &Shirt::setTemplate, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Pants, TextureId> prop_PantsTemplate("PantsTemplate", "Appearance",
	    &Pants::getTemplate, &Pants::setTemplate, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<BrickColor, 1> Skin::prop_SkinColor("SkinColor", "Appearance", &Skin::skinColor,
	    static_cast<void (Skin::*)(const Reflection::PropertyDescriptor&)>(&Skin::dataChanged),
	    Reflection::PropertyDescriptor::STANDARD);

	bool CharacterAppearance::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const ModelInstance*>(instance) != NULL;
	}

	void CharacterAppearance::dataChanged(const Reflection::PropertyDescriptor&)
	{
		if (Network::Players::backendProcessing(this, false))
		{
			if (Humanoid* humanoid = Humanoid::modelIsCharacter(getParent()))
				apply(humanoid);
		}
	}

	void CharacterAppearance::onAncestorChanged(const AncestorChanged& event)
	{
		Instance::onAncestorChanged(event);
		if (event.child == this)
		{
			if (Clothing* clothing = dynamic_cast<Clothing*>(this))
				clothing->resetLimbs();
			else if (Network::Players::backendProcessing(this, false))
			{
				if (Humanoid* humanoid = Humanoid::modelIsCharacter(getParent()))
					apply(humanoid);
			}
		}
	}

	// Clothing
	Clothing::Clothing()
	{
		setName("Clothing");
	}

	// 005d3a30 (99 B; also slot 16 of the Shirt / Pants vtables). PartInstance::outfitChanged() 0059e3a0 fires the
	// PartInstance event "OutfitChanged" (descriptor 009761d4 built by 007f4b90; name provisional).
	void Clothing::apply(Humanoid* humanoid)
	{
		if (PartInstance* part = humanoid->getLeftLeg())
			part->outfitChanged();
		if (PartInstance* part = humanoid->getRightLeg())
			part->outfitChanged();
		if (PartInstance* part = humanoid->getTorso())
			part->outfitChanged();
		if (PartInstance* part = humanoid->getLeftArm())
			part->outfitChanged();
		if (PartInstance* part = humanoid->getRightArm())
			part->outfitChanged();
	}

	PartInstance* Clothing::getTorso() // 005d4510
	{
		boost::shared_ptr<PartInstance> part;
		if (getParent())
			part = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Torso"));
		return part.get();
	}

	PartInstance* Clothing::getLeftLeg() // 005d4640
	{
		boost::shared_ptr<PartInstance> part;
		if (getParent())
			part = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Left Leg"));
		return part.get();
	}

	PartInstance* Clothing::getRightLeg() // 005d4770
	{
		boost::shared_ptr<PartInstance> part;
		if (getParent())
			part = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Right Leg"));
		return part.get();
	}

	PartInstance* Clothing::getLeftArm() // 005d48a0
	{
		boost::shared_ptr<PartInstance> part;
		if (getParent())
			part = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Left Arm"));
		return part.get();
	}

	PartInstance* Clothing::getRightArm() // 005d49d0
	{
		boost::shared_ptr<PartInstance> part;
		if (getParent())
			part = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Right Arm"));
		return part.get();
	}

	// 005d4b00 (93 B): outfitChanged (0059e3a0) on each limb; the last call is a tail jump.
	void Clothing::resetLimbs()
	{
		if (PartInstance* part = getLeftLeg())
			part->outfitChanged();
		if (PartInstance* part = getRightLeg())
			part->outfitChanged();
		if (PartInstance* part = getTorso())
			part->outfitChanged();
		if (PartInstance* part = getLeftArm())
			part->outfitChanged();
		if (PartInstance* part = getRightArm())
			part->outfitChanged();
	}

	// Shirt / Pants
	// Shirt() 004939b0 / Pants() 00493920 are inline in Clothing.h (emitted by the Network/Player.cpp unit).
	TextureId Shirt::getTemplate() const
	{
		return outfit2;
	}

	// 005d40c0
	void Shirt::setTemplate(TextureId value)
	{
		prop_Outfit2.setValue(this, value);
	}

	TextureId Pants::getTemplate() const
	{
		return outfit1;
	}

	void Pants::setTemplate(TextureId value)
	{
		prop_Outfit1.setValue(this, value);
	} // 005d4120, as above

	// ShirtGraphic
	ShirtGraphic::ShirtGraphic()
	{
		setName("Shirt Graphic"); // literal 0083c8f8 has a space
	}

	// 005d4240: Instance::findFirstChildOfType<Decal> (005d41a0) and the native Decal.h.
	void ShirtGraphic::apply(Humanoid* humanoid)
	{
		if (PartInstance* torso = humanoid->getTorso())
			if (Decal* decal = torso->findFirstChildOfType<Decal>())
				decal->setTexture(graphic);
	}

	// Skin
	Skin::Skin() : skinColor(BrickColor::lego_226)
	{
		setName("Skin");
	}

	void Skin::apply(Humanoid* humanoid)
	{
		if (PartInstance* part = humanoid->getHead())
			part->setColor(skinColor);
		if (PartInstance* part = humanoid->getLeftLeg())
			part->setColor(skinColor);
		if (PartInstance* part = humanoid->getRightLeg())
			part->setColor(skinColor);
		if (PartInstance* part = humanoid->getTorso())
			part->setColor(skinColor);
		if (PartInstance* part = humanoid->getLeftArm())
			part->setColor(skinColor);
		if (PartInstance* part = humanoid->getRightArm())
			part->setColor(skinColor);
	}
}

extern "C" void __fastcall fn_005d3bc0(void* self);

// INFERRED: base dtor is fn_005d3bc0 (FactoryProduct<Hole,Feature,...>), string member at +0x134
struct Local_005d5690_Base
{
	char pad[0x134];

	__forceinline ~Local_005d5690_Base() { fn_005d3bc0(this); }
};

struct Local_005d5690 : Local_005d5690_Base
{
	std::string s;

	__forceinline ~Local_005d5690() {}
};

extern "C" void __fastcall fn_005d5690(Local_005d5690* self, int unusedEdx)
{
	self->~Local_005d5690();
}

template void RBX::Name::callDoDeclare<RBX::sShirtGraphic>();
template void RBX::Name::callDoDeclare<RBX::sClothing>();
template void RBX::Name::callDoDeclare<RBX::sSkin>();

namespace RBX
{
	const char sBodyColors[] = "BodyColors";

	template<>
	Reflection::ClassDescriptor& Reflection::Described<BodyColors, sBodyColors,
	    FactoryProduct<BodyColors, CharacterAppearance, sBodyColors> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), sBodyColors);
		return descriptor;
	}

	template class FactoryProduct<BodyColors, CharacterAppearance, sBodyColors>;
	template DescribedCreatable<BodyColors, CharacterAppearance, sBodyColors>::DescribedCreatable();

	Reflection::BoundProp<BrickColor, 1> BodyColors::prop_HeadColor("HeadColor", "Appearance", &BodyColors::headColor,
	    static_cast<void (BodyColors::*)(const Reflection::PropertyDescriptor&)>(&BodyColors::dataChanged),
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<BrickColor, 1> BodyColors::prop_LeftArmColor("LeftArmColor", "Appearance",
	    &BodyColors::leftArmColor,
	    static_cast<void (BodyColors::*)(const Reflection::PropertyDescriptor&)>(&BodyColors::dataChanged),
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<BrickColor, 1> BodyColors::prop_RightArmColor("RightArmColor", "Appearance",
	    &BodyColors::rightArmColor,
	    static_cast<void (BodyColors::*)(const Reflection::PropertyDescriptor&)>(&BodyColors::dataChanged),
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<BrickColor, 1> BodyColors::prop_TorsoColor("TorsoColor", "Appearance",
	    &BodyColors::torsoColor,
	    static_cast<void (BodyColors::*)(const Reflection::PropertyDescriptor&)>(&BodyColors::dataChanged),
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<BrickColor, 1> BodyColors::prop_LeftLegColor("LeftLegColor", "Appearance",
	    &BodyColors::leftLegColor,
	    static_cast<void (BodyColors::*)(const Reflection::PropertyDescriptor&)>(&BodyColors::dataChanged),
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<BrickColor, 1> BodyColors::prop_RightLegColor("RightLegColor", "Appearance",
	    &BodyColors::rightLegColor,
	    static_cast<void (BodyColors::*)(const Reflection::PropertyDescriptor&)>(&BodyColors::dataChanged),
	    Reflection::PropertyDescriptor::STANDARD);

	BodyColors::BodyColors()
	    : headColor(BrickColor::lego_226),
	      leftArmColor(BrickColor::lego_226),
	      rightArmColor(BrickColor::lego_226),
	      torsoColor(BrickColor::lego_28),
	      leftLegColor(BrickColor::lego_23),
	      rightLegColor(BrickColor::lego_23)
	{
		setName("Body Colors");
	}

	void BodyColors::apply(Humanoid* humanoid)
	{
		if (Instance* parent = getParent())
			if (ModelInstance* model = dynamic_cast<ModelInstance*>(parent))
				if (model->findModifierOfType<Skin>())
					return;
		if (PartInstance* part = humanoid->getHead())
			part->setColor(headColor);
		if (PartInstance* part = humanoid->getLeftLeg())
			part->setColor(leftLegColor);
		if (PartInstance* part = humanoid->getRightLeg())
			part->setColor(rightLegColor);
		if (PartInstance* part = humanoid->getTorso())
			part->setColor(torsoColor);
		if (PartInstance* part = humanoid->getLeftArm())
			part->setColor(leftArmColor);
		if (PartInstance* part = humanoid->getRightArm())
			part->setColor(rightArmColor);
	}
}

template void RBX::Name::callDoDeclare<RBX::sBodyColors>();

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Shirt, RBX::Clothing, RBX::sShirt>::Creator::create()
    const;
