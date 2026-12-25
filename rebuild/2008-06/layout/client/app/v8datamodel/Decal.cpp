// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/NativeContentProvider.h"
#include "ViewNew/PartChunk.h"
#include "RenderLib/ViewBase2008.h"
#include "RenderLib/Material2008.h"
#include "AppUnit594_2008/TextureIdType2008.h" // Type::singleton<TextureId> = singleton<ContentId> (005978a0)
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

	void Decal::setTexture(TextureId value)
	{
		if (texture != value)
		{
			texture = value;
			raisePropertyChanged(prop_Texture);
		}
	}

	void Decal::setSpecular(
	    float value) // 00598690 (`specular != value` first: fld value; fcom [this+0x164]); 0 <= value
	{
		if (specular != value && value >= 0.0f)
		{
			specular = value;
			raisePropertyChanged(prop_Specular);
		}
	}

	void Decal::setShiny(float value) // 005986d0: 0 < value (test ah, 5)
	{
		if (shiny != value && value > 0.0f)
		{
			shiny = value;
			raisePropertyChanged(prop_Shiny);
		}
	}

	void Texture::setStudsPerTileU(float value) // 00598710
	{
		if (studsPerTile.x != value && value > 0.0f)
		{
			studsPerTile.x = value;
			raisePropertyChanged(prop_StudsPerTileU);
		}
	}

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

// INFERRED: opaque forward declarations; the function only forwards the two arguments.
namespace G3D
{
	class TextureManager;
}

extern "C" void* __fastcall fn_007ae4b0(void* self, int unusedEdx, G3D::TextureManager& mgr,
    const std::string& name); // RenderNew::MegaTextureProxy::MegaTextureProxy
extern "C" void* __fastcall fn_007b8fb0(void* self, int unusedEdx, G3D::TextureManager& mgr,
    const std::string& name); // Render::MegaTextureProxy::MegaTextureProxy

// INFERRED: global render factory type selector at 0x942ec4 (0 = RenderNew, 1 = Render)
extern int g_renderFactoryType;

extern "C" void* fn_00551a30(G3D::TextureManager& mgr, const std::string& name)
{
	if (g_renderFactoryType == 0)
	{
		void* mem = ::operator new(0x64);
		return mem ? fn_007ae4b0(mem, 0, mgr, name) : 0;
	}
	if (g_renderFactoryType == 1)
	{
		void* mem = ::operator new(0x58);
		return mem ? fn_007b8fb0(mem, 0, mgr, name) : 0;
	}
	const char* msg = "Invalid factory type";
	throw std::exception(msg);
}

// INFERRED: boost::function-style functor manager for a small (8-byte)
// trivially copyable functor stored in the function buffer.
// INFERRED: type_info of the functor lives at 0x00941700.
extern "C" const std::type_info fn_data_00941700;

union FunctionBufferLike {
	struct
	{
		unsigned int a;
		unsigned int b;
	} words;

	const std::type_info* type;
	void* obj_ptr;
};

extern "C" void fn_004e7100(const FunctionBufferLike* in, FunctionBufferLike* out, int op)
{
	switch (op)
	{
	case 3: // get type
		out->type = &fn_data_00941700;
		return;
	case 0: // clone
		if (out)
		{
			out->words.a = in->words.a;
			out->words.b = in->words.b;
		}
		return;
	case 1: // destroy (trivial)
		return;
	default: // check type tag
		if (*out->type == fn_data_00941700)
			out->obj_ptr = (void*)in;
		else
			out->obj_ptr = 0;
		return;
	}
}

namespace G3D
{
	class TextureManager;
}

// INFERRED: global selecting the render factory (0 = RenderNew, 1 = Render); name guessed.
extern int g_renderFactoryType; // 0x00942ec4

// RBX::RenderNew::TextureProxy::TextureProxy(TextureManager&, const std::string&, bool)
extern "C" void* __fastcall fn_00551e30(
    void* self, int unusedEdx, G3D::TextureManager& tm, const std::string& name, bool flag);
// RBX::Render::TextureProxy::TextureProxy(TextureManager&, const std::string&, bool)
extern "C" void* __fastcall fn_00551b30(
    void* self, int unusedEdx, G3D::TextureManager& tm, const std::string& name, bool flag);

// INFERRED: target is an unnamed TextureProxy factory; returns the new proxy (base pointer).
extern "C" void* fn_00551920(G3D::TextureManager& tm, const std::string& name, bool flag)
{
	if (g_renderFactoryType == 0)
	{
		void* p = ::operator new(0x60);
		return p ? fn_00551e30(p, 0, tm, name, flag) : 0;
	}
	if (g_renderFactoryType == 1)
	{
		void* p = ::operator new(0x54);
		return p ? fn_00551b30(p, 0, tm, name, flag) : 0;
	}
	const char* msg = "Invalid factory type";
	throw std::exception(msg);
}

template class boost::any::holder<RBX::TextureId>;
template boost::any::any(const RBX::TextureId&);
template boost::any& boost::any::operator=(const RBX::TextureId&);
template RBX::TextureId* boost::any_cast<RBX::TextureId>(boost::any*);
template const RBX::TextureId& boost::any_cast<const RBX::TextureId&>(const boost::any&);

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX

extern RBX::RenderBase::MaterialBase* createPartMaterial();
extern RBX::TextureProxyBase* createPartTexture(G3D::TextureManager*, const std::string&, bool);
extern "C" float g_009326f8;

namespace RBX
{
	namespace ViewNew
	{
		G3D::ReferenceCountedPointer<RenderBase::MaterialBase> Decal::getMaterial()
		{
			ContentProvider::Status status;
			try
			{
				if (materialInvalid && partInstance)
				{
					std::string filename;
					ServiceProvider::find<ContentProvider>(partInstance.get())
					    ->requestContentFile(decal->getTexture(), &status, filename);
					if (status == 1)
					{
						material = createPartMaterial();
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
	}
}

namespace RBX
{
	namespace Reflection
	{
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
}

namespace RBX
{
	const char sFaceInstance[] = "FaceInstance";

	FaceInstance::FaceInstance() : face(NORM_Z_NEG) {}

	bool FaceInstance::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const PartInstance*>(instance) != NULL;
	}

	const Reflection::EnumPropDescriptor<FaceInstance, NormalId> FaceInstance::prop_Face("Face", "Data",
	    &FaceInstance::getFace, &FaceInstance::setFace,
	    Reflection::PropertyDescriptor::STANDARD); // 0097b57c (init 007f7600)

	// 005ef400
	void FaceInstance::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(getParent()))
		{
			DrawAdorn::partSurface(part->getPart(), face, adorn, G3D::Color4(G3D::Color3::orange()));
		}
	}

	void FaceInstance::setFace(NormalId value)
	{
		if (face != value)
		{
			face = value;
			raisePropertyChanged(prop_Face);
		}
	}
}
