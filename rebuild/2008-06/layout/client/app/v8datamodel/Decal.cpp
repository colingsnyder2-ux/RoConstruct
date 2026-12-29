// Decal.cpp
// Decal and Texture instances and the renderer chunk that draws them on a part face.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/NativeContentProvider.h"
#include "ViewNew/PartChunk.h"
#include "RenderLib/ViewBase.h"
#include "RenderLib/Material.h"
#include "v8datamodel/TextureIdType.h" // Type::singleton<TextureId> = singleton<ContentId>
#include "util/SoundIdType.h"
#include "v8datamodel/Decal.h"
#include "script/ScriptContext.h"
#include "util/Sound.h"
#include "AppDraw/DrawAdorn.h"
#include "rbxview/TextureProxyFactory.h"
#include "v8tree/ServiceFind.h"

namespace RBX
{
	char sDecal[] = "Decal";
	char sTexture[] = "Texture";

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
	}

	Texture::Texture() : studsPerTile(2.0f, 2.0f)
	{
		setName("Texture");
	}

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
	    float value)
	{
		if (specular != value && value >= 0.0f)
		{
			specular = value;
			raisePropertyChanged(prop_Specular);
		}
	}

	// Sets shininess if changed and positive.
	void Decal::setShiny(float value) // 0 < value (test ah, 5)
	{
		if (shiny != value && value > 0.0f)
		{
			shiny = value;
			raisePropertyChanged(prop_Shiny);
		}
	}

	// Sets the horizontal tile size if changed and positive.
	void Texture::setStudsPerTileU(float value)
	{
		if (studsPerTile.x != value && value > 0.0f)
		{
			studsPerTile.x = value;
			raisePropertyChanged(prop_StudsPerTileU);
		}
	}

	// Sets the vertical tile size if changed and positive.
	void Texture::setStudsPerTileV(float value)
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

extern "C" float g_textureDetailFactor;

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
					ServiceProvider::create<ContentProvider>(partInstance.get())
					    ->requestContentFile(decal->getTexture(), status, filename);
					if (status == Succeeded)
					{
						material = RenderBase::createMaterial();
						TextureProxyBase* texture = createPartTexture(view->textureManager.get(), filename, false);
						// INFERRED: original loads PartInstance +0x328; semantic field name unconfirmed.
						float transparency = partInstance->getAlphaModifier();
						material->appendLevel(TextureProxyBaseRef(texture), G3D::Color3::WHITE, decal->getSpecular(),
						    decal->getShiny(), 0.0f, 1.0f - transparency);
						texture->setFloatProperty(g_textureDetailFactor);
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
	    Reflection::PropertyDescriptor::STANDARD);

	// Highlights the decorated face of the parent part in orange when selected.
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

#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	char sSpecialShape[] = "SpecialMesh"; // 0094afac (pushed by classDescriptor 0059f7e0)

	// Registers the mesh type names.
	Reflection::EnumDesc<SpecialShape::MeshType>::EnumDesc()
	    : EnumDescriptor("MeshType", typeid(SpecialShape::MeshType))
	{
		addPair(SpecialShape::HEAD_MESH, "Head");
		addPair(SpecialShape::TORSO_MESH, "Torso");
		addPair(SpecialShape::WEDGE_MESH, "Wedge");
		addPair(SpecialShape::BRICK_MESH, "Brick");
		addPair(SpecialShape::SPHERE_MESH, "Sphere");
		addPair(SpecialShape::CYLINDER_MESH, "Cylinder");
		addPair(SpecialShape::FILE_MESH, "FileMesh");
	}

	static Reflection::EnumPropDescriptor<SpecialShape, SpecialShape::MeshType> desc_meshType("MeshType",
	    "Data", &SpecialShape::getMeshType, &SpecialShape::setMeshType,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<SpecialShape, G3D::Vector3> desc_scale("Scale", "Data",
	    &SpecialShape::getScale, &SpecialShape::setScale, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<SpecialShape, MeshId> desc_meshId("MeshId", "Data",
	    &SpecialShape::getMeshId, &SpecialShape::setMeshId, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<SpecialShape, TextureId> desc_textureId("TextureId", "Data",
	    &SpecialShape::getTextureId, &SpecialShape::setTextureId, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<SpecialShape, G3D::Vector3> desc_vertColor("VertexColor", "Data",
	    &SpecialShape::getVertColor, &SpecialShape::setVertColor, Reflection::PropertyDescriptor::STANDARD);

	SpecialShape::SpecialShape() : meshType(HEAD_MESH), scale(1.0f, 1.0f, 1.0f), vertColor(1.0f, 1.0f, 1.0f)
	{
		setName("Mesh");
	}

	bool SpecialShape::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const PartInstance*>(instance) != 0;
	}

	// Sets the mesh shape type.
	void SpecialShape::setMeshType(MeshType value)
	{
		if (meshType != value)
		{
			meshType = value;
			raisePropertyChanged(desc_meshType);
		}
	}

	// Sets the mesh scale.
	void SpecialShape::setScale(const G3D::Vector3& value)
	{
		if (scale != value)
		{
			scale = value;
			raisePropertyChanged(desc_scale);
		}
	}

	// Sets the mesh colour tint.
	void SpecialShape::setVertColor(const G3D::Vector3& value)
	{
		if (vertColor != value)
		{
			vertColor = value;
			raisePropertyChanged(desc_vertColor);
		}
	}

	// Sets the mesh asset and switches to file mesh.
	void SpecialShape::setMeshId(const MeshId& value)
	{
		if (meshId != value)
		{
			meshId = value;
			raisePropertyChanged(desc_meshId);
			setMeshType(FILE_MESH);
		}
	}

	// Sets the texture asset and switches to file mesh.
	void SpecialShape::setTextureId(const TextureId& value)
	{
		if (textureId != value)
		{
			textureId = value;
			raisePropertyChanged(desc_textureId);
			setMeshType(FILE_MESH);
		}
	}

	// Returns the parent part's transparency alpha, or zero without a part.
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
