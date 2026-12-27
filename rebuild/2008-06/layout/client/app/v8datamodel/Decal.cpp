// Decal.cpp
// Decal and Texture instances and the renderer chunk that draws them on a part face.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/NativeContentProvider.h"
#include "ViewNew/PartChunk.h"
#include "RenderLib/ViewBase2008.h"
#include "RenderLib/Material2008.h"
#include "AppUnit594_2008/TextureIdType2008.h" // Type::singleton<TextureId> = singleton<ContentId> (005978a0)
#include "util/SoundIdType.h"
#include "v8datamodel/Decal.h"
#include "script/ScriptContext.h"
#include "util/Sound.h"
#include "reflection/reflection.inl"
#include "util/TextureId.h"
#include "v8datamodel/FaceInstance.h"
#include "v8datamodel/PartInstance.h"
#include "AppDraw/DrawAdorn.h"

namespace RBX
{
	char sDecal[] = "Decal";     // 00949c68 (pushed by classDescriptor 00598020)
	char sTexture[] = "Texture"; // 00949c70 (pushed by classDescriptor 00598090)

	// Dynamic initializers 007f4190, 007f41d0, 007f4210, 007f4250, 007f4290 (this order; "Appearance" 008329ac,
	// Functionality 5 = STANDARD).
	const Reflection::PropDescriptor<Decal, TextureId> Decal::prop_Texture(
	    "Texture", "Appearance", &Decal::getTexture, &Decal::setTexture, Reflection::PropertyDescriptor::STANDARD);
	const Reflection::PropDescriptor<Decal, float> Decal::prop_Specular(
	    "Specular", "Appearance", &Decal::getSpecular, &Decal::setSpecular, Reflection::PropertyDescriptor::STANDARD);
	const Reflection::PropDescriptor<Decal, float> Decal::prop_Shiny(
	    "Shiny", "Appearance", &Decal::getShiny, &Decal::setShiny, Reflection::PropertyDescriptor::STANDARD);
	const Reflection::PropDescriptor<Texture, float> Texture::prop_StudsPerTileU("StudsPerTileU", "Appearance",
	    &Texture::getStudsPerTileU, &Texture::setStudsPerTileU, Reflection::PropertyDescriptor::STANDARD);
	const Reflection::PropDescriptor<Texture, float> Texture::prop_StudsPerTileV("StudsPerTileV", "Appearance",
	    &Texture::getStudsPerTileV, &Texture::setStudsPerTileV, Reflection::PropertyDescriptor::STANDARD);

	Decal::Decal() : specular(0.0f), shiny(20.0f)
	{
		setName("Decal");
	} // 00598400

	Texture::Texture() : studsPerTile(2.0f, 2.0f)
	{
		setName("Texture");
	} // 00598870

	// Sets the texture and notifies if it changed.
	void Decal::setTexture(TextureId value)
	{
		if (texture != value)
		{
			texture = value;
			raisePropertyChanged(prop_Texture);
		}
	}

	// Sets specularity if changed and not negative.
	void Decal::setSpecular(
	    float value) // 00598690 (`specular != value` first: fld value; fcom [this+0x164]); 0 <= value
	{
		if (specular != value && value >= 0.0f)
		{
			specular = value;
			raisePropertyChanged(prop_Specular);
		}
	}

	// Sets shininess if changed and positive.
	void Decal::setShiny(float value) // 005986d0: 0 < value (test ah, 5)
	{
		if (shiny != value && value > 0.0f)
		{
			shiny = value;
			raisePropertyChanged(prop_Shiny);
		}
	}

	// Sets the horizontal tile size if changed and positive.
	void Texture::setStudsPerTileU(float value) // 00598710
	{
		if (studsPerTile.x != value && value > 0.0f)
		{
			studsPerTile.x = value;
			raisePropertyChanged(prop_StudsPerTileU);
		}
	}

	// Sets the vertical tile size if changed and positive.
	void Texture::setStudsPerTileV(float value) // 00598750
	{
		if (studsPerTile.y != value && value > 0.0f)
		{
			studsPerTile.y = value;
			raisePropertyChanged(prop_StudsPerTileV);
		}
	}

	namespace Lua
	{
		boost::shared_ptr<boost::mutex> ThreadRef::syncSingleton(new boost::mutex());
	}

	template<>
	bool StringConverter<Soundscape::SoundId>::convertToValue(const std::string& text, Soundscape::SoundId& value)
	{
		value = Soundscape::SoundId(text);
		return true;
	}

	namespace Reflection
	{
		// Converts a stored string value into a sound ID.
		template<>
		Soundscape::SoundId& Value::convert<Soundscape::SoundId>()
		{
			if (isType<std::string>())
			{
				value = Soundscape::SoundId(boost::any_cast<std::string>(value));
				_type = &Type::singleton<Soundscape::SoundId>();
			}
			return genericConvert<Soundscape::SoundId>();
		}
	}
}

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX

namespace RBX
{
	namespace RenderBase
	{
		MaterialBase* createMaterial();
	}
}

extern RBX::TextureProxyBase* createPartTexture(G3D::TextureManager*, const std::string&, bool);
extern "C" float g_009326f8;

namespace RBX
{
	namespace ViewNew
	{
		// Loads the decal texture and builds its render material when needed.
		G3D::ReferenceCountedPointer<RenderBase::MaterialBase> Decal::getMaterial()
		{
			RequestResult status;
			try
			{
				if (materialInvalid && partInstance)
				{
					std::string filename;
					ServiceProvider::find<ContentProvider>(partInstance.get())
					    ->requestContentFile(decal->getTexture(), status, filename);
					if (status == Succeeded)
					{
						material = RenderBase::createMaterial();
						TextureProxyBase* texture = createPartTexture(view->textureManager.get(), filename, false);
						// INFERRED: original loads PartInstance +0x328; semantic field name unconfirmed.
						float transparency = partInstance->getAlphaModifier();
						material->appendLevel(TextureProxyBaseRef(texture), G3D::Color3::WHITE, decal->getSpecular(),
						    decal->getShiny(), 0.0f, 1.0f - transparency);
						texture->setFloatProperty(g_009326f8);
						materialInvalid = false;
					}
					else if (status == 2)
					{
						material = NULL;
						materialInvalid = false;
					}
				}
			}
			catch (...)
			{
			}
			return material;
		}

		// Rebuilds the mesh or material depending on which decal property changed.
		void Decal::onDecalPropertyChanged(const Reflection::PropertyDescriptor* descriptor)
		{
			if (*descriptor == FaceInstance::prop_Face)
				invalidateMesh();
			else if (*descriptor == RBX::Decal::prop_Texture || *descriptor == RBX::Decal::prop_Specular ||
			         *descriptor == RBX::Decal::prop_Shiny)
				invalidateMaterial();
		}

		// Builds the render chunk and watches the decal for parent and property changes.
		Decal::Decal(RBX::Decal* decal, PartInstance* partInstance, ViewBase* view)
		    : PartChunk(-0.2f, shared_from(partInstance), view),
		      decal(shared_from(decal))
		{
			decalAncestorChangedConnection = Instance::event_ancestryChanged.connect(
			    decal, boost::bind(&Decal::onDecalAncestorChanged, this, _1), 10);
			decalPropertyChangedConnection = Instance::event_propertyChanged.connect(
			    decal, boost::bind(&Decal::onDecalPropertyChanged, this, _1), 10);
		}

		Decal::~Decal() {}
	}

	namespace Reflection
	{
		// Returns the value as a texture ID, parsing it from a string if needed.
		template<>
		TextureId& Value::genericConvert<TextureId>()
		{
			TextureId* id = boost::any_cast<TextureId>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				Soundscape::SoundId v;
				if (StringConverter<Soundscape::SoundId>::convertToValue(*boost::any_cast<std::string>(&value), v))
				{
					value = v;
					_type = &Type::singleton<ContentId>();
					return *boost::any_cast<TextureId>(&value);
				}
			}
			throw std::runtime_error(G3D::format(
			    "Unable to cast %s to %s", _type->tag.name.c_str(), Type::singleton<ContentId>().tag.name.c_str()));
		}

		// Converts a stored string value into a texture ID.
		template<>
		TextureId& Value::convert<TextureId>()
		{
			if (isType<std::string>())
			{
				value = TextureId(boost::any_cast<std::string>(value));
				_type = &Type::singleton<ContentId>();
			}
			return genericConvert<TextureId>();
		}
	}

	const char sFaceInstance[] = "FaceInstance";

	FaceInstance::FaceInstance() : face(NORM_Z_NEG) {}

	bool FaceInstance::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const PartInstance*>(instance) != NULL;
	}

	const Reflection::EnumPropDescriptor<FaceInstance, NormalId> FaceInstance::prop_Face("Face", "Data",
	    &FaceInstance::getFace, &FaceInstance::setFace,
	    Reflection::PropertyDescriptor::STANDARD); // 0097b57c (init 007f7600)

	// Highlights the decorated face of the parent part in orange when selected.
	// 005ef400
	void FaceInstance::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(getParent()))
		{
			DrawAdorn::partSurface(part->getPart(), face, adorn, G3D::Color4(G3D::Color3::orange()));
		}
	}

	// Sets which face of the part is targeted.
	void FaceInstance::setFace(NormalId value)
	{
		if (face != value)
		{
			face = value;
			raisePropertyChanged(prop_Face);
		}
	}
}
