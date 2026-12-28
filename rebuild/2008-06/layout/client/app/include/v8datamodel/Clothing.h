// Clothing.h
// Declares __declspec, Clothing, Shirt and related types.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8tree/Instance.h"
#include "util/TextureId.h"
#include "v8datamodel/BrickColor.h"

namespace RBX
{
	class Humanoid;
	class PartInstance;

	extern const char sShirt[];        // 0083c190 "Shirt"
	extern const char sPants[];        // 0083c198 "Pants"
	extern const char sShirtGraphic[]; // 0083c1a0 "ShirtGraphic"
	extern const char sClothing[];     // 0083c1b0 "Clothing"
	extern const char sSkin[];         // 0083c1bc "Skin"

	// Second base of CharacterAppearance at +0x130 (RTTI base list of 0083ca6c: IModelModifier mdisp 0x130).
	// Its only virtual is the destructor (each class's +0x130 vtable has one slot, an adjustor thunk to the
	// scalar deleting destructor, e.g. 005d5890 -> 005d58a0). No IModelModifier vtable exists in the binary
	// and the factory constructors/destructors store none, hence novtable. native ModelInstance.h keeps a
	// vector<IModelModifier*>; this definition belongs there or in its own header (proposal).
#ifndef RBX_IMODELMODIFIER_DEFINED
#define RBX_IMODELMODIFIER_DEFINED
	class __declspec(novtable) IModelModifier
	{
	public:
		virtual ~IModelModifier() {}
	};
#endif

	// CharacterAppearance: abstract, no vtable or class descriptor in the binary; the FactoryProduct
	// constructors (e.g. 005d3e50) call Instance::Instance directly and the destructors (005d3bc0) jump to
	// Instance::~Instance, so neither CharacterAppearance nor IModelModifier stores a vtable (novtable).
	class __declspec(novtable) CharacterAppearance : public Instance, public IModelModifier
	{
	protected:
		// 005d3b50: BoundProp changed callback of every appearance property.
		void dataChanged(const Reflection::PropertyDescriptor&);
		virtual bool askSetParent(const Instance* instance) const;       // slot 3, 005d7640
		virtual void onAncestorChanged(const AncestorChanged& event);    // slot 4, 005d4c40
		virtual void apply(Humanoid* humanoid) = 0;                      // slot 16
	};

	class Clothing : public DescribedCreatable<Clothing, CharacterAppearance, sClothing>
	{
		friend struct NativeClothingLayout;  // tests/NativeClothingLayout.cpp
	protected:
		TextureId outfit1;                                               // +0x134 "Outfit1" (Pants template)
		TextureId outfit2;                                               // +0x154 "Outfit2" (Shirt template)
	public:
		static Reflection::BoundProp<TextureId, 1> prop_Outfit1;
		static Reflection::BoundProp<TextureId, 1> prop_Outfit2;
		Clothing();
		// Read inline by ViewNew::Part::updateMesh 004ef930 (size checks +0x148 / +0x168, copies of +0x134 / +0x154).
		const TextureId& getOutfit1() const { return outfit1; }
		const TextureId& getOutfit2() const { return outfit2; }
		void resetLimbs();                                               // 005d4b00 (called from onAncestorChanged)
	private:
		// Limb lookups called only by resetLimbs (analog names; no symbols): thiscall, parent (+0x104)
		// findFirstChildByName(literal) 00557950 -> shared_from_dynamic_cast<PartInstance> 005d42f0 -> raw pointer.
		PartInstance* getTorso();                                        // 005d4510 "Torso" (00832a1c)
		PartInstance* getLeftLeg();                                      // 005d4640 "Left Leg" (0083c4b8)
		PartInstance* getRightLeg();                                     // 005d4770 "Right Leg" (0083c4c4)
		PartInstance* getLeftArm();                                      // 005d48a0 "Left Arm" (0083c4d0)
		PartInstance* getRightArm();                                     // 005d49d0 "Right Arm" (0083c4dc)
	protected:
		virtual void apply(Humanoid* humanoid);                          // 005d3a30
	};

	class Shirt : public DescribedCreatable<Shirt, Clothing, sShirt>
	{
	public:
		// 004939b0: inline (a COMDAT of the Network/Player.cpp unit 0048c000..00498000, called out of line by
		// create<Shirt> 00494250; stores the Shirt vtable 00822114 after DescribedCreatable<Shirt> 004933c0).
		Shirt() {}
		TextureId getTemplate() const;                                   // 005d3a00 (+0x154)
		void setTemplate(TextureId value);                               // 005d40c0 (prop_Outfit2)
	};

	class Pants : public DescribedCreatable<Pants, Clothing, sPants>
	{
	public:
		// 00493920: inline (a COMDAT of the Network/Player.cpp unit, called out of line by create<Pants> 004941d0;
		// stores the Pants vtable 00822044 after DescribedCreatable<Pants> 004932c0).
		Pants() {}
		TextureId getTemplate() const;                                   // 005d3b90 (+0x134)
		void setTemplate(TextureId value);                               // 005d4120 (prop_Outfit1)
	};

	class ShirtGraphic : public DescribedCreatable<ShirtGraphic, CharacterAppearance, sShirtGraphic>
	{
		friend struct NativeClothingLayout;  // tests/NativeClothingLayout.cpp
	protected:
		TextureId graphic;                                               // +0x134 "Graphic"
	public:
		static Reflection::BoundProp<TextureId, 1> prop_Graphic;
		ShirtGraphic();
	protected:
		virtual void apply(Humanoid* humanoid);                          // 005d4240
	};

	class Skin : public DescribedCreatable<Skin, CharacterAppearance, sSkin>
	{
		friend struct NativeClothingLayout;  // tests/NativeClothingLayout.cpp
	protected:
		BrickColor skinColor;                                            // +0x134 "SkinColor", default 226
	public:
		static Reflection::BoundProp<BrickColor, 1> prop_SkinColor;
		Skin();
	protected:
		virtual void apply(Humanoid* humanoid);                          // 005d3aa0
	};
}
