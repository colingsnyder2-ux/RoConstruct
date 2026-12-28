// MaterialFactory2008.h
// Creates the materials of the 3D view.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
namespace G3D { class TextureManager; }
#include "RbxGraphics/TextureProxyBase2008.h"
#include "RenderLib/Material2008.h"
#include "v8datamodel/BrickColor.h"
// 2008-06 native RBX::ViewNew::MaterialFactory: destructor declaration only (inactive). Named *2008.h so it never
// shadows the donor RbxView/MaterialFactory.h (a later source base).
//   Evidence: new 0x10 before the ctor 004f0920(G3D::TextureManager*) in the ViewRbxGfx ctor (004d9ac1) and the ViewG3D
//   ctor; out-of-line non-virtual dtor 004d7460 (no vptr: it releases four G3D ReferenceCountedPointers at +0xc,
//   +0x8, +0x4, +0x0 through ReferenceCountedObject_zeroWeakPointers 0045ad90 and slot 0); the ViewBase dtor 004d8920
//   calls it and then operator delete for the auto_ptr<MaterialFactory> member.
//   NO LAYOUT IS DERIVED HERE: the real class is 0x10 bytes, the ctor fills +0x4 / +0x8 from the texture-proxy factory
//   00551920(textureManager, name, true / false) and +0x0 from 00551a30, and the pointee type of +0xc is not derived.
//   The class is declared without members, so this header must never be used for `new`, sizeof or member access: it
//   only lets std::auto_ptr<MaterialFactory> call the out-of-line destructor. The ctor is not declared (its callers,
//   the ViewRbxGfx / ViewG3D ctors, stay blocked on the Lighting service).

namespace RBX
{
	namespace ViewNew
	{
		class MaterialFactory
		{
			// INFERRED: four reference-counted fields from destructor 004d7460; names follow donor.
			G3D::ReferenceCountedPointer<TextureProxyBase> megaTexture;
			G3D::ReferenceCountedPointer<TextureProxyBase> surfacesTexture;
			G3D::ReferenceCountedPointer<TextureProxyBase> fileMeshTexture;
			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> fileMeshMaterial;
		public:
			// INFERRED: 004d9aa3 passes textureManager to constructor 004f0920.
			MaterialFactory(G3D::TextureManager*);
			~MaterialFactory();                                          // 004d7460
			// INFERRED: 12-byte material-cache key used by the 2008 comparator.
			struct Attributes
			{
				BrickColor color;
				float transparency;
				float reflectance;
				bool operator<(const Attributes& other) const;
			};
			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> getMegaMaterial(Attributes attributes); // 004f1a60
			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> getMaterial(Attributes attributes);     // 004f1c60
			G3D::ReferenceCountedPointer<TextureProxyBase> getSurfacesTexture(G3D::Color3 tint);
		};
	}
}
