// Decal.cpp
// Decal, Texture, FaceInstance, SpecialShape, Surface, Feature, and VelocityMotor.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/PartChunk.h"
#include "RenderLib/ViewBase.h"
#include "script/ScriptContext.h"
#include "util/Sound.h"
#include "AppDraw/DrawAdorn.h"
#include "RenderLib/TextureProxy.h"
#include "v8tree/ServiceFind.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/Lighting.h"
#include "v8datamodel/Sky.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/DebrisService.h"
#include "humanoid/Humanoid.h"
#include "Network/Players.h"
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/Seat.h"
#include "v8world/Assembly.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Feature.h"
#include "AppDraw/Draw.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/GameSettings.h"
#include "reflection/Metadata.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/Backpack.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/ScriptMouseCommand.h"
#include "StandardVerbs.h"
#include "tool/DecalTool.h"
#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/DataModel.h"

namespace RBX
{
	namespace Soundscape { class SoundId; }
	namespace Reflection
	{
		template<> inline const Type& Type::singleton<TextureId>() { return Type::singleton<ContentId>(); }
		template<> inline const Type& Type::singleton<Soundscape::SoundId>() { return Type::singleton<ContentId>(); }
	}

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

namespace G3D
{
	void setPixel(GImage&, int, int, Color4uint8);
	bool rotateAndPasteSubImage(GImage&, GImage&, int, int, int, int, int, int, int);
	void smoothRegion(GImage&, int, int, int, int, int);
}

using namespace G3D;

namespace RBX
{
	// Returns true if the cached file is at least as new as the source, deleting it if stale.
	bool isCachedFileCurrent(const std::string& cachedFile, const std::string& sourceFile)
	{
		struct _stat cachedStat;
		if (_stat(cachedFile.c_str(), &cachedStat) != 0)
			return false;

		struct _stat sourceStat;
		_stat(sourceFile.c_str(), &sourceStat);

		bool current = cachedStat.st_mtime >= sourceStat.st_mtime;
		if (!current)
			_unlink(cachedFile.c_str());
		return current;
	}
}

// Adds the four pixels of a 2x2 block for one channel.
static inline int box4(const unsigned char* a, const unsigned char* b, int ch)
{
	return a[0] + a[ch] + b[0] + b[ch];
}

// Builds the 408x408 atlas from a 585x559 clothing template; other sizes give a blank texture.
std::string migrateAtlas(std::string filename, const RBX::Name& mime, bool, float scale)
{
	GImage original;
	std::string cache = filename + "0xdecafbad";
	if (RBX::isCachedFileCurrent(cache, filename))
		return cache;
	GImage::Format format = GImage::UNKNOWN;
	if (mime.toString().compare("image/png") == 0)
		format = GImage::PNG;
	if (mime.toString().compare("image/jpeg") == 0)
		format = GImage::JPEG;
	if (mime.toString().compare("image/tga") == 0)
		format = GImage::TGA;
	if (mime.toString().compare("image/bmp") == 0)
		format = GImage::BMP;
	if (format == GImage::UNKNOWN)
		format = GImage::resolveFormat(filename);
	if (format != GImage::UNKNOWN)
		original = GImage(filename, format);
	if (format == GImage::UNKNOWN || original.width != 585 || original.height != 559)
	{
		original = GImage(8, 8, 4);
		Color4uint8 blank(0, 0, 0, 0);
		for (int x = 0; x < 8; ++x)
			for (int y = 0; y < 8; ++y)
				setPixel(original, x, y, blank);
		original.save(cache + "blank", GImage::PNG);
		return cache + "blank";
	}

	GImage atlas(408, 408, 4);
	original.convertToRGBA();
	GImage::pasteSubImage(atlas, original, 138, 4, 165, 74, 64, 128);
	rotateAndPasteSubImage(atlas, atlas, 0, 70, 138, 4, 64, 4, 90);
	rotateAndPasteSubImage(atlas, atlas, 0, 2, 138, 128, 64, 4, 90);
	GImage::pasteSubImage(atlas, atlas, 404, 4, 138, 4, 4, 128);
	GImage::pasteSubImage(atlas, atlas, 0, 140, 198, 4, 4, 128);
	GImage::pasteSubImage(atlas, original, 4, 140, 231, 74, 128, 128);
	GImage::pasteSubImage(atlas, atlas, 4, 134, 4, 142, 128, 2);
	GImage::pasteSubImage(atlas, atlas, 4, 0, 4, 266, 128, 2);
	GImage::pasteSubImage(atlas, atlas, 202, 4, 4, 140, 2, 128);
	GImage::pasteSubImage(atlas, atlas, 204, 4, 130, 140, 2, 128);
	GImage::pasteSubImage(atlas, original, 206, 4, 361, 74, 64, 128);
	rotateAndPasteSubImage(atlas, atlas, 132, 70, 206, 4, 64, 4, 90);
	rotateAndPasteSubImage(atlas, atlas, 132, 2, 206, 128, 64, 4, 90);
	GImage::pasteSubImage(atlas, atlas, 132, 140, 206, 4, 4, 128);
	GImage::pasteSubImage(atlas, atlas, 272, 4, 266, 4, 4, 128);
	GImage::pasteSubImage(atlas, original, 276, 4, 427, 74, 128, 128);
	GImage strip2(128, 2, 4);
	GImage::pasteSubImage(strip2, atlas, 0, 0, 276, 4, 128, 2);
	GImage::flipRGBAVertical(strip2.byte(), strip2.byte(), 128, 2);
	GImage::pasteSubImage(atlas, strip2, 4, 68, 0, 0, 128, 2);
	rotateAndPasteSubImage(atlas, atlas, 4, 66, 276, 130, 128, 2, 180);
	GImage::pasteSubImage(atlas, atlas, 270, 4, 276, 4, 2, 128);
	GImage::pasteSubImage(atlas, atlas, 136, 4, 402, 4, 2, 128);
	GImage::pasteSubImage(atlas, original, 4, 70, 231, 8, 128, 64);
	GImage strip4(128, 4, 4);
	GImage::pasteSubImage(strip4, atlas, 0, 0, 4, 70, 128, 4);
	GImage::flipRGBAVertical(strip4.byte(), strip4.byte(), 128, 4);
	GImage::pasteSubImage(atlas, strip4, 276, 0, 0, 0, 128, 4);
	GImage::pasteSubImage(atlas, atlas, 4, 136, 4, 128, 128, 4);
	rotateAndPasteSubImage(atlas, atlas, 138, 0, 4, 70, 4, 64, 90);
	rotateAndPasteSubImage(atlas, atlas, 206, 0, 128, 70, 4, 64, -90);
	GImage::pasteSubImage(atlas, original, 4, 2, 231, 204, 128, 64);
	GImage::pasteSubImage(atlas, atlas, 4, 268, 4, 2, 128, 4);
	rotateAndPasteSubImage(atlas, atlas, 276, 132, 4, 62, 128, 4, 180);
	rotateAndPasteSubImage(atlas, atlas, 138, 132, 4, 2, 4, 64, -90);
	rotateAndPasteSubImage(atlas, atlas, 206, 132, 128, 2, 4, 64, 90);
	GImage::pasteSubImage(atlas, original, 138, 140, 19, 355, 64, 128);
	rotateAndPasteSubImage(atlas, atlas, 66, 274, 138, 140, 64, 2, 90);
	rotateAndPasteSubImage(atlas, atlas, 66, 342, 138, 266, 64, 2, -90);
	GImage::pasteSubImage(atlas, atlas, 406, 140, 138, 140, 2, 128);
	GImage::pasteSubImage(atlas, atlas, 204, 140, 200, 140, 2, 128);
	GImage::pasteSubImage(atlas, original, 206, 140, 85, 355, 64, 128);
	rotateAndPasteSubImage(atlas, atlas, 2, 272, 206, 140, 64, 2, 180);
	rotateAndPasteSubImage(atlas, atlas, 2, 406, 206, 266, 64, 2, 180);
	GImage::pasteSubImage(atlas, atlas, 202, 140, 206, 140, 2, 128);
	GImage::pasteSubImage(atlas, atlas, 272, 140, 268, 140, 2, 128);
	GImage::pasteSubImage(atlas, original, 274, 140, 151, 355, 64, 128);
	rotateAndPasteSubImage(atlas, atlas, 0, 274, 274, 140, 64, 2, -90);
	rotateAndPasteSubImage(atlas, atlas, 0, 342, 274, 266, 64, 2, 90);
	GImage::pasteSubImage(atlas, atlas, 270, 140, 274, 140, 2, 128);
	GImage::pasteSubImage(atlas, atlas, 340, 140, 336, 140, 2, 128);
	GImage::pasteSubImage(atlas, original, 342, 140, 217, 355, 64, 128);
	GImage::pasteSubImage(atlas, atlas, 2, 338, 342, 140, 64, 2);
	GImage::pasteSubImage(atlas, atlas, 2, 340, 342, 266, 64, 2);
	GImage::pasteSubImage(atlas, atlas, 338, 140, 342, 140, 2, 128);
	GImage::pasteSubImage(atlas, atlas, 136, 140, 404, 140, 2, 128);
	GImage::pasteSubImage(atlas, original, 2, 274, 217, 289, 64, 64);
	rotateAndPasteSubImage(atlas, atlas, 206, 136, 2, 274, 64, 4, 180);
	GImage::pasteSubImage(atlas, atlas, 342, 136, 2, 334, 64, 4);
	rotateAndPasteSubImage(atlas, atlas, 274, 136, 2, 274, 4, 64, 90);
	rotateAndPasteSubImage(atlas, atlas, 138, 136, 62, 274, 4, 64, -90);
	GImage::pasteSubImage(atlas, original, 2, 342, 217, 485, 64, 64);
	GImage::pasteSubImage(atlas, atlas, 342, 268, 2, 342, 64, 4);
	rotateAndPasteSubImage(atlas, atlas, 206, 268, 2, 402, 64, 4, 180);
	rotateAndPasteSubImage(atlas, atlas, 274, 268, 2, 342, 4, 64, -90);
	rotateAndPasteSubImage(atlas, atlas, 138, 268, 62, 342, 4, 64, -90);
	GImage::pasteSubImage(atlas, original, 138, 276, 308, 355, 64, 128);
	GImage::pasteSubImage(atlas, atlas, 70, 338, 138, 276, 64, 2);
	GImage::pasteSubImage(atlas, atlas, 70, 340, 138, 402, 64, 2);
	GImage::pasteSubImage(atlas, atlas, 406, 276, 138, 276, 2, 128);
	GImage::pasteSubImage(atlas, atlas, 204, 276, 200, 276, 2, 128);
	GImage::pasteSubImage(atlas, original, 206, 276, 374, 355, 64, 128);
	rotateAndPasteSubImage(atlas, atlas, 134, 274, 206, 276, 64, 2, 90);
	rotateAndPasteSubImage(atlas, atlas, 134, 342, 206, 402, 64, 2, -90);
	GImage::pasteSubImage(atlas, atlas, 202, 276, 206, 276, 2, 128);
	GImage::pasteSubImage(atlas, atlas, 272, 276, 268, 276, 2, 128);
	GImage::pasteSubImage(atlas, original, 274, 276, 440, 355, 64, 128);
	rotateAndPasteSubImage(atlas, atlas, 70, 272, 274, 276, 64, 2, 180);
	rotateAndPasteSubImage(atlas, atlas, 70, 406, 274, 402, 64, 2, 180);
	GImage::pasteSubImage(atlas, atlas, 270, 276, 274, 276, 2, 128);
	GImage::pasteSubImage(atlas, atlas, 340, 276, 336, 276, 2, 128);
	GImage::pasteSubImage(atlas, original, 342, 276, 506, 355, 64, 128);
	rotateAndPasteSubImage(atlas, atlas, 68, 274, 342, 276, 64, 2, -90);
	rotateAndPasteSubImage(atlas, atlas, 68, 342, 342, 402, 64, 2, -90);
	GImage::pasteSubImage(atlas, atlas, 338, 276, 342, 276, 2, 128);
	GImage::pasteSubImage(atlas, atlas, 136, 276, 404, 276, 2, 128);
	GImage::pasteSubImage(atlas, original, 70, 274, 308, 289, 64, 64);
	rotateAndPasteSubImage(atlas, atlas, 274, 272, 70, 274, 64, 4, 180);
	GImage::pasteSubImage(atlas, atlas, 138, 272, 70, 334, 64, 4);
	rotateAndPasteSubImage(atlas, atlas, 342, 272, 70, 274, 4, 64, -90);
	rotateAndPasteSubImage(atlas, atlas, 206, 272, 130, 274, 4, 64, -90);
	GImage::pasteSubImage(atlas, original, 70, 342, 308, 485, 64, 64);
	GImage::pasteSubImage(atlas, atlas, 138, 404, 70, 342, 64, 4);
	rotateAndPasteSubImage(atlas, atlas, 274, 404, 70, 402, 64, 4, 180);
	rotateAndPasteSubImage(atlas, atlas, 342, 404, 70, 342, 4, 64, -90);
	rotateAndPasteSubImage(atlas, atlas, 206, 404, 130, 342, 4, 64, 90);
	smoothRegion(atlas, 201, 0, 3, 5, 0);
	smoothRegion(atlas, 136, 0, 3, 5, -90);
	smoothRegion(atlas, 136, 131, 3, 5, 180);
	smoothRegion(atlas, 201, 131, 3, 5, 90);
	smoothRegion(atlas, 131, 136, 5, 5, 0);
	smoothRegion(atlas, 0, 136, 5, 5, -90);
	smoothRegion(atlas, 0, 267, 5, 5, 180);
	smoothRegion(atlas, 131, 267, 5, 5, 90);
	smoothRegion(atlas, 269, 0, 3, 5, 0);
	smoothRegion(atlas, 204, 0, 3, 5, -90);
	smoothRegion(atlas, 204, 131, 3, 5, 180);
	smoothRegion(atlas, 269, 131, 3, 5, 90);
	smoothRegion(atlas, 403, 0, 5, 5, 0);
	smoothRegion(atlas, 272, 0, 5, 5, -90);
	smoothRegion(atlas, 272, 131, 5, 5, 180);
	smoothRegion(atlas, 403, 131, 5, 5, 90);
	smoothRegion(atlas, 131, 68, 5, 3, 0);
	smoothRegion(atlas, 0, 68, 5, 3, -90);
	smoothRegion(atlas, 0, 133, 5, 3, 180);
	smoothRegion(atlas, 131, 133, 5, 3, 90);
	smoothRegion(atlas, 131, 0, 5, 3, 0);
	smoothRegion(atlas, 0, 0, 5, 3, -90);
	smoothRegion(atlas, 0, 65, 5, 3, 180);
	smoothRegion(atlas, 131, 65, 5, 3, 90);
	smoothRegion(atlas, 201, 136, 3, 5, 0);
	smoothRegion(atlas, 136, 136, 3, 5, -90);
	smoothRegion(atlas, 136, 267, 3, 5, 180);
	smoothRegion(atlas, 201, 267, 3, 5, 90);
	smoothRegion(atlas, 269, 136, 3, 5, 0);
	smoothRegion(atlas, 204, 136, 3, 5, -90);
	smoothRegion(atlas, 204, 267, 3, 5, 180);
	smoothRegion(atlas, 269, 267, 3, 5, 90);
	smoothRegion(atlas, 337, 136, 3, 5, 0);
	smoothRegion(atlas, 272, 136, 3, 5, -90);
	smoothRegion(atlas, 272, 267, 3, 5, 180);
	smoothRegion(atlas, 337, 267, 3, 5, 90);
	smoothRegion(atlas, 405, 136, 3, 5, 0);
	smoothRegion(atlas, 340, 136, 3, 5, -90);
	smoothRegion(atlas, 340, 267, 3, 5, 180);
	smoothRegion(atlas, 405, 267, 3, 5, 90);
	smoothRegion(atlas, 65, 272, 3, 3, 0);
	smoothRegion(atlas, 0, 272, 3, 3, -90);
	smoothRegion(atlas, 0, 337, 3, 3, 180);
	smoothRegion(atlas, 65, 337, 3, 3, 90);
	smoothRegion(atlas, 65, 340, 3, 3, 0);
	smoothRegion(atlas, 0, 340, 3, 3, -90);
	smoothRegion(atlas, 0, 405, 3, 3, 180);
	smoothRegion(atlas, 65, 405, 3, 3, 90);
	smoothRegion(atlas, 201, 272, 3, 5, 0);
	smoothRegion(atlas, 136, 272, 3, 5, -90);
	smoothRegion(atlas, 136, 403, 3, 5, 180);
	smoothRegion(atlas, 201, 403, 3, 5, 90);
	smoothRegion(atlas, 269, 272, 3, 5, 0);
	smoothRegion(atlas, 204, 272, 3, 5, -90);
	smoothRegion(atlas, 204, 403, 3, 5, 180);
	smoothRegion(atlas, 269, 403, 3, 5, 90);
	smoothRegion(atlas, 337, 272, 3, 5, 0);
	smoothRegion(atlas, 272, 272, 3, 5, -90);
	smoothRegion(atlas, 272, 403, 3, 5, 180);
	smoothRegion(atlas, 337, 403, 3, 5, 90);
	smoothRegion(atlas, 405, 272, 3, 5, 0);
	smoothRegion(atlas, 340, 272, 3, 5, -90);
	smoothRegion(atlas, 340, 403, 3, 5, 180);
	smoothRegion(atlas, 405, 403, 3, 5, 90);
	smoothRegion(atlas, 133, 272, 3, 3, 0);
	smoothRegion(atlas, 68, 272, 3, 3, -90);
	smoothRegion(atlas, 68, 337, 3, 3, 180);
	smoothRegion(atlas, 133, 337, 3, 3, 90);
	smoothRegion(atlas, 133, 340, 3, 3, 0);
	smoothRegion(atlas, 68, 340, 3, 3, -90);
	smoothRegion(atlas, 68, 405, 3, 3, 180);
	smoothRegion(atlas, 133, 405, 3, 3, 90);
	if (scale != 1.0f)
	{
		GImage half(atlas.width / 2, atlas.height / 2, atlas.channels);
		int stride = atlas.width * atlas.channels;
		for (int y = 0; y < half.height; ++y)
			for (int x = 0; x < half.width; ++x)
				for (int c = 0; c < half.channels; ++c)
				{
					unsigned char* dest = half.byte() + (x + y * half.width) * half.channels + c;
					const unsigned char* src = atlas.byte() + (x + y * atlas.width) * 2 * atlas.channels + c;
					int sum;
					if (x * 2 + 1 >= atlas.width || y * 2 + 1 >= atlas.height)
						sum = src[0];
					else
						sum = box4(src, src + stride, atlas.channels);
					*dest = (sum + 2) >> 2;
				}
		half.save(cache, GImage::PNG);
	}
	else
		atlas.save(cache, GImage::PNG);
	return cache;
}


namespace RBX
{
	// Loads a surface from XML, accepting the legacy tag names for type, input and parameters.
	void Surface::readValue(const XmlElement* element, IReferenceBinder& binder)
	{
		static const Name& desc_LegacyType = Name::declare("Type", -1);
		static const Name& desc_LegacySurfaceInput = Name::declare("SurfaceInput", -1);
		static const Name& desc_LegacyParamA = Name::declare("ParamA", -1);
		static const Name& desc_LegacyParamB = Name::declare("ParamB", -1);
		static const Name& desc_LegacyConstraint = Name::declare("Constraint", -1);

		const XmlElement* child = element->firstChild();
		while (child)
		{
			const Name* name = NULL;
			if (!child->isXsiNil() && child->findAttributeValue(name_name, name))
			{
				if (name == &desc_LegacyType)
				{
					std::string sValue;
					if (child->getValue(sValue))
					{
						SurfaceType e;
						if (Reflection::EnumDesc<SurfaceType>::singleton().convertToValue(
						        Name::lookup(sValue.c_str()), e))
							setSurfaceType(e);
						else
							setSurfaceType(NO_SURFACE);
					}
				}
				else if (name == &desc_LegacySurfaceInput)
				{
					std::string sValue;
					if (child->getValue(sValue))
					{
						Controller::InputType e;
						if (Reflection::EnumDesc<Controller::InputType>::singleton().convertToValue(
						        Name::lookup(sValue.c_str()), e))
							setSurfaceInput(e);
					}
				}
				else if (name == &desc_LegacyParamA)
				{
					float value;
					if (child->getValue(value))
						setParamA(value);
				}
				else if (name == &desc_LegacyParamB)
				{
					float value;
					if (child->getValue(value))
						setParamB(value);
				}
				else if (name == &desc_LegacyConstraint)
				{
					std::string sValue;
					if (child->getValue(sValue))
					{
						SurfaceType e;
						if (Reflection::EnumDesc<SurfaceType>::singleton().convertToValue(sValue.c_str(), e) &&
						    e != NO_SURFACE)
							setSurfaceType(e);
					}
				}
			}
			child = child->nextSibling();
		}
	}

	Surface::Surface(PartInstance* partInstance, NormalId surfId) : partInstance(partInstance), surfId(surfId) {}

	// True if the surface input is player driven.
	bool Surface::isControllable() const
	{
		Controller::InputType inputType = getInput();
		return inputType != Controller::NO_INPUT && inputType != Controller::CONSTANT_INPUT &&
		       inputType != Controller::SIN_INPUT;
	}

	// Resets the face to no surface and default input settings.
	void Surface::flat()
	{
		if (partInstance->primitive.getSurfaceType(surfId) != NO_SURFACE)
		{
			partInstance->primitive.setSurfaceType(surfId, NO_SURFACE);
			partInstance->onSurfaceChanged(surfId);
			partInstance->raisePropertyChanged(partInstance->getSurfaces().getSurfaceType(surfId));
		}
		setSurfaceInput(SurfaceData::empty().inputType);
		setParamA(SurfaceData::empty().paramA);
		setParamB(SurfaceData::empty().paramB);
	}

	SurfaceType Surface::getSurfaceType() const
	{
		return partInstance->primitive.getSurfaceType(surfId);
	}

	// Changes the face's surface type and notifies the part.
	void Surface::setSurfaceType(SurfaceType type)
	{
		if (type != partInstance->primitive.getSurfaceType(surfId))
		{
			partInstance->primitive.setSurfaceType(surfId, type);
			partInstance->onSurfaceChanged(surfId);
			partInstance->raisePropertyChanged(partInstance->getSurfaces().getSurfaceType(surfId));
		}
	}

	// Changes the face's input type and notifies the part.
	void Surface::setSurfaceInput(Controller::InputType value)
	{
		SurfaceData data = partInstance->primitive.getSurfaceData(surfId);
		if (value != data.inputType)
		{
			data.inputType = value;
			partInstance->primitive.setSurfaceData(surfId, data);
			partInstance->onSurfaceChanged(surfId);
			partInstance->raisePropertyChanged(partInstance->getSurfaces().getSurfaceInput(surfId));
		}
	}

	// Changes surface parameter A and notifies the part.
	void Surface::setParamA(float value)
	{
		SurfaceData data = partInstance->primitive.getSurfaceData(surfId);
		if (data.paramA != value)
		{
			data.paramA = value;
			partInstance->primitive.setSurfaceData(surfId, data);
			partInstance->onSurfaceChanged(surfId);
			partInstance->raisePropertyChanged(partInstance->getSurfaces().getParamA(surfId));
		}
	}

	// Changes surface parameter B and notifies the part.
	void Surface::setParamB(float value)
	{
		SurfaceData data = partInstance->primitive.getSurfaceData(surfId);
		if (data.paramB != value)
		{
			data.paramB = value;
			partInstance->primitive.setSurfaceData(surfId, data);
			partInstance->onSurfaceChanged(surfId);
			partInstance->raisePropertyChanged(partInstance->getSurfaces().getParamB(surfId));
		}
	}

	// Returns the face's input type.
	Controller::InputType Surface::getInput() const
	{
		const Primitive& prim = partInstance->primitive;
		NormalId id = surfId;
		const SurfaceData& d = prim.getSurfaceData(id);
		return d.inputType;
	}

	// Returns the face's parameter A.
	float Surface::getParamA() const
	{
		const Primitive& prim = partInstance->primitive;
		NormalId id = surfId;
		const SurfaceData& d = prim.getSurfaceData(id);
		return d.paramA;
	}

	// Returns the face's parameter B.
	float Surface::getParamB() const
	{
		const Primitive& prim = partInstance->primitive;
		NormalId id = surfId;
		const SurfaceData& d = prim.getSurfaceData(id);
		return d.paramB;
	}

	template<NormalId face, typename Enum>
	class SurfaceEnumPropDescriptor : public Reflection::EnumPropertyDescriptor
	{
	private:
		std::auto_ptr<typename Reflection::TypedPropertyDescriptor<Enum>::GetSet> getset;

	public:
		template<typename GetFunction, typename SetFunction>
		SurfaceEnumPropDescriptor(char const* name, char const* category, GetFunction get, SetFunction set,
		    Reflection::PropertyDescriptor::Functionality flags)
		    : Reflection::EnumPropertyDescriptor(
		          PartInstance::classDescriptor(), Reflection::EnumDesc<Enum>::singleton(), name, category, flags),
		      getset(new GetSetImpl<GetFunction, SetFunction>(get, set))
		{
		}

		virtual bool isReadOnly() const { return getset->isReadOnly(); }

		virtual bool isWriteOnly() const { return getset->isWriteOnly(); }

		virtual void getVariant(const Reflection::DescribedBase* instance, Reflection::Value& value) const
		{
			value = getset->getValue(instance);
		}

		// Sets a surface enum property from its index, if the index is valid.
		virtual bool setIndexValue(Reflection::DescribedBase* instance, unsigned index) const
		{
			Enum val;
			if (Reflection::EnumDesc<Enum>::singleton().convertToValue(index, val))
			{
				getset->setValue(instance, val);
				return true;
			}
			return false;
		}
	};

	const char sFeature[] = "Feature"; // 00842998 (doDeclare<sFeature> 00609c60)
	const char sHole[] = "Hole"; // 008429a0 (doDeclare<sHole> 0057d6e0)
	const char sMotorFeature[] = "MotorFeature"; // 008429a8 (doDeclare<sMotorFeature> 0057d670)
	const char sVelocityMotor[] = "VelocityMotor"; // 008429b8 (doDeclare<sVelocityMotor> 0057d750)

	static Reflection::RefPropDescriptor<VelocityMotor, Hole> prop_Hole(
	    "Hole", "Data", &VelocityMotor::getHole, &VelocityMotor::setHole, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<VelocityMotor, float> prop_MaxVelocity("MaxVelocity", "Data",
	    &VelocityMotor::getMaxVelocity, &VelocityMotor::setMaxVelocity, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<VelocityMotor, float> prop_DesiredAngle("DesiredAngle", "Data",
	    &VelocityMotor::getDesiredAngle, &VelocityMotor::setDesiredAngle, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<VelocityMotor, float> prop_CurrentAngle("CurrentAngle", "Data",
	    &VelocityMotor::getCurrentAngle, &VelocityMotor::setCurrentAngle, Reflection::PropertyDescriptor::STANDARD);

	// Registers the TopBottom enum names.
	Reflection::EnumDesc<Feature::TopBottom>::EnumDesc() : EnumDescriptor("TopBottom", typeid(Feature::TopBottom))
	{
		addPair(Feature::TOP, "Top");
		addPair(Feature::CENTER_TB, "Center");
		addPair(Feature::BOTTOM, "Bottom");
	}

	// Registers the LeftRight enum names.
	Reflection::EnumDesc<Feature::LeftRight>::EnumDesc() : EnumDescriptor("LeftRight", typeid(Feature::LeftRight))
	{
		addPair(Feature::LEFT, "Left");
		addPair(Feature::CENTER_LR, "Center");
		addPair(Feature::RIGHT, "Right");
	}

	// Registers the InOut enum names.
	Reflection::EnumDesc<Feature::InOut>::EnumDesc() : EnumDescriptor("InOut", typeid(Feature::InOut))
	{
		addPair(Feature::EDGE, "Edge");
		addPair(Feature::INSET, "Inset");
		addPair(Feature::CENTER_IO, "Center");
	}

	static Reflection::EnumPropDescriptor<Feature, NormalId> prop_FaceId(
	    "FaceId", "Data", &Feature::getFaceId, &Feature::setFaceId, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<Feature, Feature::TopBottom> prop_TopBottom(
	    "TopBottom", "Data", &Feature::getTopBottom, &Feature::setTopBottom, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<Feature, Feature::LeftRight> prop_LeftRight(
	    "LeftRight", "Data", &Feature::getLeftRight, &Feature::setLeftRight, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<Feature, Feature::InOut> prop_InOut(
	    "InOut", "Data", &Feature::getInOut, &Feature::setInOut, Reflection::PropertyDescriptor::STANDARD);

	Feature::Feature() : faceId(NORM_X), topBottom(CENTER_TB), leftRight(CENTER_LR), inOut(CENTER_IO)
	{
		setName("Feature");
	}

	Feature::~Feature() {}

	// Draws a selection cylinder at the feature.
	void Feature::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		G3D::CoordinateFrame worldCoord;
		if (getRenderCoord(worldCoord))
			DrawAdorn::cylinder(adorn, worldCoord, 2, 0.3f, 0.6f, Draw::selectColor());
	}

	// Sets which face the feature sits on.
	void Feature::setFaceId(NormalId value)
	{
		if (faceId != value)
		{
			faceId = value;
			raisePropertyChanged(prop_FaceId);
		}
	}

	// Sets the vertical placement.
	void Feature::setTopBottom(TopBottom value)
	{
		if (topBottom != value)
		{
			topBottom = value;
			raisePropertyChanged(prop_TopBottom);
		}
	}

	// Sets the horizontal placement.
	void Feature::setLeftRight(LeftRight value)
	{
		if (leftRight != value)
		{
			leftRight = value;
			raisePropertyChanged(prop_LeftRight);
		}
	}

	// Sets the edge, inset or center placement.
	void Feature::setInOut(InOut value)
	{
		if (inOut != value)
		{
			inOut = value;
			raisePropertyChanged(prop_InOut);
		}
	}

	Hole::Hole()
	{
		setName("Hole");
	}

	// Draws the hole as a black cylinder.
	void Hole::render3dAdorn(Adorn* adorn)
	{
		G3D::CoordinateFrame worldCoord;
		if (getRenderCoord(worldCoord))
			DrawAdorn::cylinder(adorn, worldCoord, 2, 0.2f, 0.3f, G3D::Color3::black());
	}

	MotorFeature::MotorFeature()
	{
		setName("MotorFeature");
	}

	// Draws the motor feature as a yellow cylinder.
	void MotorFeature::render3dAdorn(Adorn* adorn)
	{
		G3D::CoordinateFrame worldCoord;
		if (getRenderCoord(worldCoord))
			DrawAdorn::cylinder(adorn, worldCoord, 2, 1.0f, 0.3f, G3D::Color3::yellow());
	}

	bool MotorFeature::canJoin(Instance* a, Instance* b)
	{
		return (dynamic_cast<Hole*>(a) && dynamic_cast<MotorFeature*>(b)) ||
		    (dynamic_cast<Hole*>(b) && dynamic_cast<MotorFeature*>(a));
	}

	// Joins a hole and a motor feature by creating a VelocityMotor.
	void MotorFeature::join(Instance* a, Instance* b)
	{
		if (canJoin(a, b))
		{
			Instance* hole = dynamic_cast<Hole*>(a) ? a : b;
			Instance* other = (hole == a) ? b : a;
			boost::shared_ptr<VelocityMotor> motor = Creatable<Instance>::create<VelocityMotor>();
			motor->setHole(static_cast<Hole*>(hole));
			motor->setParent(other);
		}
	}

	inline const MotorJoint* VelocityMotor::motorJoint() const
	{
		return static_cast<MotorJoint*>(joint);
	}

	inline MotorJoint* VelocityMotor::motorJoint()
	{
		return static_cast<MotorJoint*>(joint);
	}

	VelocityMotor::VelocityMotor() : DescribedCreatable(new MotorJoint())
	{
		setName("VelocityMotor");
	}

	VelocityMotor::~VelocityMotor() {}

	// Returns the physics primitive of the instance's parent part.
	static Primitive* getParentPrimitive(Instance* instance)
	{
		if (instance)
		{
			PartInstance* part = dynamic_cast<PartInstance*>(instance->getParent());
			if (part)
				return part->getPrimitive();
		}
		return NULL;
	}

	// Attaches one end of the motor joint to the feature's part at the feature's frame.
	void VelocityMotor::setPart(int i, Feature* feature)
	{
		Primitive* prim = getParentPrimitive(feature);

		G3D::CoordinateFrame c = feature ? feature->computeLocalCoordinateFrame() : G3D::CoordinateFrame();

		if (motorJoint()->getPrimitive(i) != prim)
		{
			motorJoint()->setPrimitive(i, prim);
			if (prim)
				motorJoint()->setJointCoord(i, c);
		}
	}

	// Reattaches the motor and moves its joint into or out of the world.
	void VelocityMotor::onAncestorChanged(const AncestorChanged& event)
	{
		JointInstance::onAncestorChanged(event);

		setPart(0, dynamic_cast<Feature*>(getParent()));

		World* oldWorld = motorJoint()->getWorld();
		World* wsWorld = Workspace::getWorldIfInWorkspace(this);

		if (oldWorld != wsWorld)
		{
			if (oldWorld)
			{
				oldWorld->removeJoint(motorJoint());
				setPart(0, NULL);
				setPart(1, NULL);
			}

			if (wsWorld)
				wsWorld->insertJoint(motorJoint());
		}
	}

	void VelocityMotor::onEvent_HoleAncestorChanged()
	{
		setPart(1, hole.get());
	}

	// Sets the connected hole and watches it for ancestry changes.
	void VelocityMotor::setHole(Hole* value)
	{
		if (value != getHole())
		{
			hole = shared_from(value);
			raisePropertyChanged(prop_Hole);

			setPart(1, getHole());

			if (getHole())
				holeAncestorChanged = event_ancestryChanged.connect(
				    hole.get(), boost::bind(&VelocityMotor::onEvent_HoleAncestorChanged, this), 10);
			else
				holeAncestorChanged.disconnect();
		}
	}

	float VelocityMotor::getMaxVelocity() const
	{
		return motorJoint()->maxVelocity;
	}

	// Sets the motor's maximum velocity.
	void VelocityMotor::setMaxVelocity(float value)
	{
		if (value != motorJoint()->maxVelocity)
		{
			motorJoint()->maxVelocity = value;
			raisePropertyChanged(prop_MaxVelocity);
		}
	}

	float VelocityMotor::getDesiredAngle() const
	{
		return motorJoint()->desiredAngle;
	}

	// Sets the motor's desired angle.
	void VelocityMotor::setDesiredAngle(float value)
	{
		if (value != motorJoint()->desiredAngle)
		{
			motorJoint()->desiredAngle = value;
			raisePropertyChanged(prop_DesiredAngle);
		}
	}

	float VelocityMotor::getCurrentAngle() const
	{
		return motorJoint()->getCurrentAngle();
	}

	// Sets the motor's current angle.
	void VelocityMotor::setCurrentAngle(float value)
	{
		if (value != motorJoint()->getCurrentAngle())
		{
			motorJoint()->setCurrentAngle(value);
			raisePropertyChanged(prop_CurrentAngle);
		}
	}
}

namespace
{
	inline float sign2016(float value)
	{
		return (value > 0.0f) ? 1.0f : (value < 0.0f ? -1.0f : 0.0f);
	}
}

namespace RBX
{
	// Computes the feature's frame on its part from face and placement settings.
	G3D::CoordinateFrame Feature::computeLocalCoordinateFrame() const
	{
		PartInstance* part = dynamic_cast<PartInstance*>(getParent());

		if (!part)
			return G3D::CoordinateFrame();

		Extents extents = part->getPrimitive()->getExtentsLocal();

		G3D::Vector3 corner = extents.max();
		G3D::Vector3 uv = Math::vector3Abs(objectToUvw(corner, faceId));

		uv.z = 0.0f;

		switch (leftRight)
		{
			case LEFT:
				uv.x = -uv.x;
				break;

			case CENTER_LR:
				uv.x = 0.0f;
				break;
		}

		switch (topBottom)
		{
			case CENTER_TB:
				uv.y = 0.0f;
				break;

			case BOTTOM:
				uv.y = -uv.y;
				break;
		}

		switch (inOut)
		{
			case INSET:
				for (int i = 0; i < 2; ++i)
				{
					uv[i] = sign2016(uv[i]) * std::max(0.0f, static_cast<float>(fabs(uv[i]) - 1.0f));
				}
				break;

			case CENTER_IO:
				uv.x = 0.0f;
				uv.y = 0.0f;
				break;
		}

		G3D::Vector3 uvInObject = uvwToObject(uv, faceId);
		G3D::Vector3 ptInObject = extents.faceCenter(faceId) + uvInObject;

		NormalId face =
		    getCoordOrientation() == Z_OUT ? faceId : intToNormalId((faceId + NORM_X_NEG) % NORM_UNDEFINED);

		return G3D::CoordinateFrame(normalIdToMatrix3(face), ptInObject);
	}

	namespace M = Reflection::Metadata;

	// Gets the feature's world frame if it is inside a part.
	bool Feature::getRenderCoord(G3D::CoordinateFrame& out) const
	{
		const PartInstance* part = dynamic_cast<const PartInstance*>(parent);
		if (part)
		{
			G3D::CoordinateFrame local = computeLocalCoordinateFrame();
			out = part->getCoordinateFrame() * local;
			return true;
		}
		return false;
	}
}
