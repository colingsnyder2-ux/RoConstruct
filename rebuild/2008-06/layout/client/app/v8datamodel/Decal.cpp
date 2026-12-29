// Decal.cpp
// Decal and Texture instances and the renderer chunk that draws them on a part face.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/ContentProvider.h"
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

#include "G3D/GImage.h"
#include "G3D/Color4uint8.h"
#include "util/Name.h"
#include <string>
#include <io.h>
#include <sys/stat.h>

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

#include "v8datamodel/Lighting.h"
#include "v8datamodel/Sky.h"
#include "util/RunStateOwner.h"

namespace RBX
{
	char sLighting[] = "Lighting";

	Reflection::SignalDesc<Lighting, void(bool)> Lighting::event_LightingChanged("LightingChanged", "skyboxChanged");

	Reflection::PropDescriptor<Lighting, std::string> prop_Time(
	    "TimeOfDay", "Data", &Lighting::getTimeStr, &Lighting::setTimeStr, Reflection::PropertyDescriptor::STANDARD);

	// Reflected functions.
	static Reflection::BoundFuncDesc<Lighting, float(), 0> func_GetMoonPhase(
	    &Lighting::getMoonPhase, "GetMoonPhase", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<Lighting, G3D::Vector3(), 0> func_GetMoonDirection(
	    &Lighting::getMoonPosition, "GetMoonDirection", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<Lighting, G3D::Vector3(), 0> func_GetSunDirection(
	    &Lighting::getSunPosition, "GetSunDirection", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<Lighting, double(), 0> func_GetMinutesAfterMidnight(
	    &Lighting::getMinutesAfterMidnight, "GetMinutesAfterMidnight",
	    Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<Lighting, void(double), 1> func_SetMinutesAfterMidnight(
	    &Lighting::setMinutesAfterMidnight, "SetMinutesAfterMidnight", "minutes",
	    Reflection::FunctionDescriptor::NeedTrustedCaller);

	float Lighting::getMoonPhase()
	{
		return skyParameters.moonPhase;
	}

	double Lighting::getMinutesAfterMidnight()
	{
		return timeOfDay.total_milliseconds() / 60000.0;
	}

	Reflection::PropDescriptor<Lighting, G3D::Color3> desc_ShadowColor("ShadowColor", "Appearance",
	    &Lighting::getShadowColor3, &Lighting::setClearColor3, Reflection::PropertyDescriptor::STANDARD);

	// Sets default lighting colours and sky parameters.
	Lighting::Lighting()
	    : ambientTop(209 / 255.0f, 208 / 255.0f, 217 / 255.0f),
	      ambientBottom(122 / 255.0f, 134 / 255.0f, 120 / 255.0f),
	      hasSky(true),
	      clearColor(G3D::Color3::white()),
	      shadowColor(0.7f, 0.7f, 0.72f, 1.0f),
	      timeOfDay(boost::posix_time::duration_from_string("14:00:00")),
	      colorShiftTop(0.0f, 0.0f, 0.0f),
	      colorShiftBottom(0.0f, 0.0f, 0.0f),
	      brightness(1.0f),
	      ambient(0.5f, 0.5f, 0.5f),
	      mainDiffuse(1.0f, 1.0f, 1.0f),
	      mainSpecular(1.0f, 1.0f, 1.0f),
	      fillDiffuse(1.0f, 1.0f, 1.0f),
	      fillSpecular(0.0f, 0.0f, 0.0f),
	      fillScale(1.0f, 1.0f, 1.0f)
	{
		skyParameters.lightColor = G3D::Color3(152 / 255.0f, 137 / 255.0f, 102 / 255.0f);
		skyParameters.setTime(timeOfDay.total_seconds());
		setName("Lighting");
	}

	bool Lighting::askAddChild(const Instance* instance) const
	{
		return dynamic_cast<const Sky*>(instance) != 0;
	}

	G3D::Vector3 Lighting::getMoonPosition()
	{
		return (skyParameters.physicallyCorrect) ? skyParameters.trueMoonPosition : skyParameters.moonPosition;
	}

	G3D::Vector3 Lighting::getSunPosition()
	{
		return (skyParameters.physicallyCorrect) ? skyParameters.trueSunPosition : skyParameters.sunPosition;
	}

	// Sets the shadow colour, then notifies listeners and redraws the views.
	void Lighting::setShadowColor(G3D::Color4 value)
	{
		if (value != shadowColor)
		{
			shadowColor = value;

			raisePropertyChanged(desc_ShadowColor);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	Reflection::PropDescriptor<Lighting, float> desc_Brightness("Brightness", "Appearance", &Lighting::getBrightness,
	    &Lighting::setBrightness, Reflection::PropertyDescriptor::STANDARD);

	// Sets the brightness, then notifies listeners and redraws the views.
	void Lighting::setBrightness(float value)
	{
		if (value != brightness)
		{
			brightness = value;

			raisePropertyChanged(desc_Brightness);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	void Lighting::setTime(const boost::posix_time::time_duration& value)
	{
		int totalSeconds = value.total_seconds();
		totalSeconds -= (totalSeconds / 86400) * 86400;

		if (timeOfDay.total_seconds() != totalSeconds)
		{
			timeOfDay = boost::posix_time::seconds(totalSeconds);
			skyParameters.setTime(timeOfDay.total_seconds());

			raisePropertyChanged(prop_Time);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	void Lighting::setTimeStr(const std::string& value)
	{
		setTime(boost::posix_time::duration_from_string(value));
	}

	void Lighting::setClearColor3(G3D::Color3 value)
	{
		setShadowColor(G3D::Color4(value, 1.0f));
	}

	void Lighting::setMinutesAfterMidnight(double value)
	{
		setTime(boost::posix_time::seconds(value * 60.0));
	}

	Reflection::PropDescriptor<Lighting, float> prop_GeographicLatitude("GeographicLatitude", "Data",
	    &Lighting::getGeographicLatitude, &Lighting::setGeographicLatitude, Reflection::PropertyDescriptor::STANDARD);

	// skyParameters.geoLatitude (+0x130 + 0xf4).
	float Lighting::getGeographicLatitude() const
	{
		return skyParameters.geoLatitude;
	}

	void Lighting::setGeographicLatitude(float value)
	{
		if (value != skyParameters.geoLatitude)
		{
			skyParameters.geoLatitude = value;

			raisePropertyChanged(prop_GeographicLatitude);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	// Removes existing Sky children and adds the new one.
	void Lighting::replaceSky(Sky* newSky)
	{
		while (Sky* currentSky = findFirstChildOfType<Sky>())
		{
			currentSky->setParent(NULL);
		}

		newSky->setParent(this);
	}

	// Adopts an added Sky and refreshes the views.
	void Lighting::onChildAdded(Instance* child)
	{
		Sky* newSky = dynamic_cast<Sky*>(child);

		if (newSky)
		{
			sky = shared_from(newSky);

			fireLightingChanged(true);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	// Forgets a removed Sky and refreshes the views.
	void Lighting::onChildRemoving(Instance* child)
	{
		if (sky.get() == child)
		{
			sky.reset();

			fireLightingChanged(true);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	// Refreshes lighting when the current Sky changes.
	void Lighting::onChildChanged(Instance* instance, const PropertyChanged& event)
	{
		Instance::onChildChanged(instance, event);
		if (sky.get() == instance)
		{
			fireLightingChanged(true);

			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	G3D::Color3 Lighting::getAmbient() const
	{
		return ambient;
	}

	// initializer strings for ColorShift_Top / ColorShift_Bottom are not recorded in the evidence yet.
	Reflection::PropDescriptor<Lighting, G3D::Color3> desc_ColorShiftTop("ColorShift_Top", "Appearance",
	    &Lighting::getColorShiftTop, &Lighting::setColorShiftTop, Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<Lighting, G3D::Color3> desc_ColorShiftBottom("ColorShift_Bottom", "Appearance",
	    &Lighting::getColorShiftBottom, &Lighting::setColorShiftBottom, Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<Lighting, G3D::Color3> desc_Ambient("Ambient", "Appearance", &Lighting::getAmbient,
	    &Lighting::setAmbient, Reflection::PropertyDescriptor::STANDARD);

	// Sets the top colour shift, then notifies listeners and redraws the views.
	void Lighting::setColorShiftTop(G3D::Color3 value)
	{
		if (value != colorShiftTop)
		{
			colorShiftTop = value;

			raisePropertyChanged(desc_ColorShiftTop);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	void Lighting::setColorShiftBottom(G3D::Color3 value)
	{
		if (value != colorShiftBottom)
		{
			colorShiftBottom = value;

			raisePropertyChanged(desc_ColorShiftBottom);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	// Sets the ambient colour, then notifies listeners and redraws the views.
	void Lighting::setAmbient(G3D::Color3 value)
	{
		if (value != ambient)
		{
			ambient = value;

			raisePropertyChanged(desc_Ambient);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	std::string Lighting::getTimeStr() const
	{
		return boost::posix_time::to_simple_string(timeOfDay);
	}
}

#include <GLG3D/Sky.h>

namespace RBX
{
	namespace LDraw2Lua
	{
		std::string originalAssetFolder(); // 0055c4c0
	}
	// INFERRED: testImage body from the three size-compare throws in 005eaef0 (width, height, channels vs the
	// first image).

	// Loads an image and checks it matches the first face's size and channels.
	static std::string testImage(const std::string& fileName, const G3D::GImage& first)
	{
		G3D::GImage image;
		image.load(fileName);
		if (image.width != first.width)
			throw std::runtime_error("skybox images have different widths");
		if (image.height != first.height)
			throw std::runtime_error("skybox images have different heights");
		if (image.channels != first.channels)
			throw std::runtime_error("skybox images have different numbers of channels");
		return fileName;
	}

	// Builds the G3D sky from the six face images, or a default if that fails.
	G3D::ReferenceCountedPointer<G3D::Sky> Sky::getG3DSky(Sky* sky)
	{
		if (sky)
		{
			try
			{
				std::vector<std::string> storage(6);
				std::string* filenames = &storage[0];
				{
					filenames[0] = ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyFt);
					G3D::GImage image;
					image.load(filenames[0]);
					filenames[1] = testImage(ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyBk), image);
					filenames[2] = testImage(ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyUp), image);
					filenames[3] = testImage(ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyDn), image);
					filenames[4] = testImage(ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyRt), image);
					filenames[5] = testImage(ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyLf), image);
				}
				std::string directory = LDraw2Lua::originalAssetFolder() + "Sky\\";
				G3D::ReferenceCountedPointer<G3D::Sky> g3d =
				    G3D::Sky::fromFile(NULL, directory, filenames, sky->drawCelestialBodies, 1.0, 1);
				if (g3d.notNull())
					g3d->setNumStars(sky->numStars);
				return g3d;
			}
			catch (const G3D::GImage::Error& e)
			{
				StandardOut::singleton()->print(MESSAGE_WARNING, e.reason.c_str());
			}
			catch (std::exception& e)
			{
				StandardOut::singleton()->print(MESSAGE_WARNING, e);
			}
		}
		return G3D::Sky::fromFile(
		    NULL, LDraw2Lua::originalAssetFolder() + "Sky\\", "null_plainsky512_*.jpg", true, 1.0, 1);
	}

	char sSky[] = "Sky";

	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyUp(
	    "SkyboxUp", "Appearance", &Sky::skyUp, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyLf(
	    "SkyboxLf", "Appearance", &Sky::skyLf, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt(
	    "SkyboxRt", "Appearance", &Sky::skyRt, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyBk(
	    "SkyboxBk", "Appearance", &Sky::skyBk, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyFt(
	    "SkyboxFt", "Appearance", &Sky::skyFt, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyDn(
	    "SkyboxDn", "Appearance", &Sky::skyDn, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<int, 1> Sky::prop_StarCount(
	    "StarCount", "Appearance", &Sky::numStars, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<bool, 1> Sky::prop_CelestialBodiesShown(
	    "CelestialBodiesShown", "Appearance", &Sky::drawCelestialBodies, Reflection::PropertyDescriptor::STANDARD);

	// Sets default skybox textures, stars and celestial bodies.
	Sky::Sky() : drawCelestialBodies(true), numStars(3000)
	{
		setName("Sky");

		skyUp = ContentId::fromAssets("Sky\\null_plainsky512_up.jpg");
		skyLf = ContentId::fromAssets("Sky\\null_plainsky512_lf.jpg");
		skyRt = ContentId::fromAssets("Sky\\null_plainsky512_rt.jpg");
		skyBk = ContentId::fromAssets("Sky\\null_plainsky512_bk.jpg");
		skyFt = ContentId::fromAssets("Sky\\null_plainsky512_ft.jpg");
		skyDn = ContentId::fromAssets("Sky\\null_plainsky512_dn.jpg");
	}
}

#include "v8datamodel/Sparkles.h"

namespace RBX
{
	char sSparkles[] = "Sparkles";

	Reflection::BoundProp<bool, 1> Sparkles::prop_Enabled(
	    "Enabled", "Data", &Sparkles::enabled, Reflection::PropertyDescriptor::STANDARD);

	Sparkles::Sparkles() : enabled(true)
	{
		setName("Sparkles");
	}

	Sparkles::~Sparkles() {}

	bool Sparkles::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const PartInstance*>(instance) != 0;
	}

	// Draws sparkles at the parent part's position when enabled.
	void Sparkles::render3dAdorn(Adorn* adorn)
	{
		PartInstance* part = dynamic_cast<PartInstance*>(getParent());
		if (part && enabled)
		{
			adorn->setObjectToWorldMatrix(G3D::CoordinateFrame(part->getCoordinateFrame().translation));
			adorn->sparkle();
		}
	}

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
}

#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/DebrisService.h"
#include "humanoid/Humanoid.h"
#include "Network/Players.h"
#include "v8world/Joint.h"

namespace RBX
{
	// Picks an empty stand of the flag's team colour to return the flag to.
	FlagStand* FlagStandService::FindClosestEmptyStandForFlag(Flag* f)
	{
		if (flagStands.empty())
			return NULL;

		std::vector<FlagStand*> possibleLocations;

		for (std::list<FlagStand*>::const_iterator iter = flagStands.begin(); iter != flagStands.end(); ++iter)
		{
			BrickColor standColor = (*iter)->teamColor;
			if (standColor == f->getTeamColor() && !(*iter)->GetFlag())
				possibleLocations.push_back(*iter);
		}

		if (possibleLocations.size() == 0)
			return NULL;

		int index = rand() % possibleLocations.size();

		return possibleLocations[index];
	}

	FlagStandService::~FlagStandService() {}

	FlagStand* FlagStandService::FindStandWithFlag(Flag* f)
	{
		if (flagStands.empty())
			return NULL;
		for (std::list<FlagStand*>::const_iterator iter = flagStands.begin(); iter != flagStands.end(); iter++)
			if ((*iter)->GetFlag() == f)
				return *iter;
		return NULL;
	}

	const char sFlagStandService[] = "FlagStandService";

	FlagStandService::FlagStandService()
	{
		setName(sFlagStandService);
		propArchivable.setValue(this, false);
	}

	char sFlagStand[] = "FlagStand";

	static Reflection::PropDescriptor<FlagStand, BrickColor> prop_Color("TeamColor", "Data", &FlagStand::getTeamColor,
	    &FlagStand::setTeamColor, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::SignalDesc<FlagStand, void(boost::shared_ptr<Instance>)> event_FlagCaptured(
	    "FlagCaptured", "Player");

	BrickColor FlagStand::getTeamColor() const
	{
		return teamColor;
	}

	FlagStand::FlagStand()
	{
		setName(sFlagStand);
	}

	// Returns the flag rigidly joined to the stand, or null.
	Flag* FlagStand::GetFlag()
	{
		Primitive* primitive = getPrimitive();

		for (RigidJoint* current = primitive->getFirstRigid(); current != NULL;
		    current = primitive->getNextRigid(current))
		{
			for (int i = 0; i < 2; i++)
			{
				Flag* flag = dynamic_cast<Flag*>(PartInstance::fromPrimitive(current->getPrimitive(i))->getParent());
				if (flag)
					return flag;
			}
		}

		return NULL;
	}

	// Places a flag upright on top of the stand if the stand is empty.
	void FlagStand::AffixFlag(Flag* flag)
	{
		if (GetFlag())
			return;

		flag->setParent(getParent());
		PartInstance* handle = flag->getHandle();
		if (!handle)
			return;

		handle->setCoordinateFrame(G3D::CoordinateFrame());

		G3D::Vector3 position = getLocation().translation;
		position.y += 0.5f;
		handle->moveToPoint(position);
		handle->join();
	}

	void FlagStand::setTeamColor(BrickColor color)
	{
		teamColor = color;
		raisePropertyChanged(PartInstance::prop_Color);
	}

	// INFERRED: FlagStand.h defines RegisterFlagStand / UnregisterFlagStand inline in the class
	inline void FlagStandService::RegisterFlagStand(FlagStand* flagStand)
	{
		flagStands.push_back(flagStand);
	}

	inline void FlagStandService::UnregisterFlagStand(FlagStand* flagStand)
	{
		flagStands.remove(flagStand);
	}

	// Handles a character touching the stand while carrying a flag and reports the capture.
	void FlagStand::onEvent_standTouched(boost::shared_ptr<Instance> other)
	{
		Instance* character = other->getParent();
		if (!Humanoid::modelIsCharacter(character))
			return;

		Flag* flag = character->findFirstChildOfType<Flag>();
		if (!flag)
			return;

		Network::Player* player = Network::Players::getPlayerFromCharacter(character);
		if (!player)
			return;
		if (player->getNeutral())
			return;

		if (player->getTeamColor() == getTeamColor() && flag->getTeamColor() != getTeamColor())
		{
			event_FlagCaptured.fire(this, shared_from(player));

			FlagStandService* flagStandService = ServiceProvider::create<FlagStandService>(this);
			FlagStand* stand = flagStandService->FindClosestEmptyStandForFlag(flag);
			if (stand)
				stand->AffixFlag(flag);
		}
	}

	// Registers with the flag stand service and connects or disconnects the touch handler.
	void FlagStand::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider == NULL)
		{
			FlagStandService* flagStandService = newProvider ? newProvider->create<FlagStandService>() : NULL;
			flagStandService->RegisterFlagStand(this);

			standTouched =
			    PartInstance::event_Touched.connect(this, boost::bind(&FlagStand::onEvent_standTouched, this, _1), 10);
		}

		if (newProvider == NULL)
		{
			FlagStandService* flagStandService = oldProvider ? oldProvider->create<FlagStandService>() : NULL;
			flagStandService->UnregisterFlagStand(this);

			standTouched.disconnect();
		}
	}
}

#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ForceField.h"

namespace RBX
{
	char sSpawnLocation[] = "SpawnLocation";
	const char sSpawnerService[] = "SpawnerService";

	Reflection::BoundProp<int, 1> SpawnLocation::prop_Duration("Duration", "Forcefield", &SpawnLocation::duration,
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<bool, 1> SpawnLocation::prop_Neutral("Neutral", "Teams", &SpawnLocation::neutral,
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<bool, 1> SpawnLocation::prop_AllowTeamChangeOnTouch("AllowTeamChangeOnTouch", "Teams",
	    &SpawnLocation::allowTeamChangeOnTouch,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<SpawnLocation, BrickColor>
		prop_TeamColor("TeamColor", "Teams", &SpawnLocation::getTeamColor, &SpawnLocation::setTeamColor,
	    Reflection::PropertyDescriptor::STANDARD);

	BrickColor SpawnLocation::getTeamColor() const
	{
		return teamColor;
	}

	SpawnerService::~SpawnerService()
	{
	}

	// Places a player's model at a random spawn open to their team, adding a temporary force field.
	void SpawnerService::SpawnPlayer(boost::shared_ptr<ModelInstance> model, Network::Player* p)
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (!workspace)
			throw std::runtime_error("SpawnPlayer couldn't get the workspace");

		if (spawners.size() == 0)
		{
			workspace->moveToPoint(model.get(), G3D::Vector3(0.0f, 100.0f, 0.0f));
			return;
		}

		std::vector<SpawnLocation*> possibleLocations;

		std::list<SpawnLocation*>::iterator it;
		for (it = spawners.begin(); it != spawners.end(); ++it)
		{
			if ((*it)->neutral)
				possibleLocations.push_back(*it);
			else if (!p->getNeutral() && p->getTeamColor() == (*it)->getTeamColor())
				possibleLocations.push_back(*it);
		}

		if (possibleLocations.size() == 0)
		{
			workspace->moveToPoint(model.get(), G3D::Vector3(0.0f, 100.0f, 0.0f));
			return;
		}

		SpawnLocation* location = possibleLocations[rand() % possibleLocations.size()];

		G3D::Vector3 dropPoint = location->getCoordinateFrame().translation;
		dropPoint.y += 7.0f;

		int duration = location->duration;
		if (duration > 0)
		{
			boost::shared_ptr<ForceField> f = Creatable<Instance>::create<ForceField>();
			f->setParent(model.get());
			DebrisService* debris = ServiceProvider::create<DebrisService>(this);
			debris->addItem(f, location->duration);
		}

		workspace->moveToPoint(model.get(), dropPoint);
	}

	SpawnerService::SpawnerService()
	{
		setName("SpawnerService");
		Instance::propArchivable.setValue(this, false);
	}

	void SpawnerService::ClearSpawners()
	{
		spawners.clear();
	}

	SpawnLocation::SpawnLocation()
		: neutral(true),
		  allowTeamChangeOnTouch(false),
		  duration(10)
	{
		setName(sSpawnLocation);
	}

	void SpawnLocation::setTeamColor(BrickColor color)
	{
		teamColor = color;
		raisePropertyChanged(prop_TeamColor);
	}

	// Moves a player to this pad's team when they touch it, if that is allowed.
	// INFERRED: getTeamColor inlined.
	void SpawnLocation::onEvent_spawnerTouched(boost::shared_ptr<Instance> other)
	{
		if (!allowTeamChangeOnTouch)
			return;

		Instance* character = other->getParent();
		if (character && Humanoid::modelIsCharacter(character))
		{
			Network::Player* player = Network::Players::getPlayerFromCharacter(character);
			if (player)
			{
				player->setTeamColor(getTeamColor());
				player->setNeutral(neutral);
			}
		}
	}

	// Registers the pad with the spawner service and touch events, undoing both on removal.
	void SpawnLocation::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider == NULL)
		{
			spawnerTouched = PartInstance::event_Touched.connect(
				this, boost::bind(&SpawnLocation::onEvent_spawnerTouched, this, _1), 10);

			SpawnerService* spawnerService = newProvider ? newProvider->create<SpawnerService>() : NULL;
			spawnerService->RegisterSpawner(this);
		}

		if (newProvider == NULL)
		{
			spawnerTouched.disconnect();

			SpawnerService* spawnerService = oldProvider ? oldProvider->find<SpawnerService>() : NULL;
			spawnerService->UnregisterSpawner(this);
		}
	}
}

#include "v8datamodel/Seat.h"
#include "v8datamodel/JointInstance.h"
#include "v8world/AssemblyLayout.h"

namespace RBX
{
	char sSeat[] = "Seat";

	// Connects or disconnects the seat's touch handler as it joins or leaves the game.
	void Seat::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider)
			seatTouched.disconnect();

		if (newProvider)
			seatTouched =
				PartInstance::event_Touched.connect(this, boost::bind(&Seat::onEvent_seatTouched, this, _1), 10);
	}

	Seat::Seat()
		: sleepTime(0.0)
	{
		setName(sSeat);
	}

	// Removes the seat weld when the humanoid stands up and starts the re-seat cooldown.
	void Seat::onEvent_humanoidSeated(bool active)
	{
		if (!active)
		{
			humanoidSeated.disconnect();
			sleepTime = G3D::System::getLocalTime();
			if (weld)
			{
				weld->setParent(NULL);
				weld->setPart0(NULL);
				weld->setPart1(NULL);
				weld.reset();
			}
		}
	}

	// Positions the torso on the seat and welds it there.
	void Seat::seatCharacter(Humanoid* humanoid)
	{
		G3D::CoordinateFrame seatCoord = getCoordinateFrame(); // INFERRED: never read

		G3D::CoordinateFrame C0;
		C0.lookAt(G3D::Vector3(0.0f, -1.0f, 0.0f), G3D::Vector3(0.0f, 0.0f, -1.0f));
		C0.translation = G3D::Vector3(0.0f, 3.0f, 0.0f);

		G3D::CoordinateFrame C1;
		C1.lookAt(G3D::Vector3(0.0f, -1.0f, 0.0f), G3D::Vector3(0.0f, 0.0f, -1.0f));
		C1.translation = G3D::Vector3(0.0f, 0.6f, 0.0f);

		G3D::CoordinateFrame seatWeld = getCoordinateFrame() * C0;
		G3D::CoordinateFrame torsoCoord = seatWeld * C1.inverse();

		Primitive* torsoPrim = humanoid->getTorsoPrimitive();
		// getRootClump()->getRootPrimitive()
		Primitive* root = AssemblyLayout::getRootPrimitive(torsoPrim->getAssembly());
		if (root == torsoPrim)
		{
			torsoPrim->setCoordinateFrame(torsoCoord);
			torsoPrim->setVelocity(Velocity::zero());
		}
		else
		{
			G3D::CoordinateFrame rootOffset = torsoPrim->getCoordinateFrame().toObjectSpace(root->getCoordinateFrame());
			G3D::CoordinateFrame rootCoord = torsoCoord * rootOffset;
			root->setCoordinateFrame(rootCoord);
			root->setVelocity(Velocity::zero());
		}

		// INFERRED: both products are discarded (a compiled-out consistency check).
		G3D::CoordinateFrame seatWeldCoord = getCoordinateFrame() * C0;
		G3D::CoordinateFrame torsoWeldCoord = torsoPrim->getCoordinateFrame() * C1;

		weld = Creatable<Instance>::create<Weld>();
		weld->setName("SeatWeld");
		weld->setPart0(this);
		weld->setPart1(humanoid->getTorso());
		weld->setC0(C0);
		weld->setC1(C1);
		weld->setParent(this);
	}

	// Seats a living, standing humanoid that touches the seat after the cooldown.
	void Seat::onEvent_seatTouched(boost::shared_ptr<Instance> other)
	{
		if (G3D::System::getLocalTime() - sleepTime > 3.0 && !weld)
		{
			if (Instance* parent = other->getParent())
			{
				Humanoid* humanoid = Humanoid::modelIsCharacter(parent);
				if (humanoid && humanoid->getTorso() && !humanoid->getDead() && !humanoid->getSit()
					&& Workspace::contextInWorkspace(humanoid->getTorso()) && Workspace::contextInWorkspace(this))
				{
					humanoidSeated.disconnect();
					seatCharacter(humanoid);
					humanoid->setSit(true);
					humanoidSeated = Humanoid::event_Seated.connect(
						humanoid, boost::bind(&Seat::onEvent_humanoidSeated, this, _1), 10);
				}
			}
		}
	}
}

#include "v8datamodel/Teams.h"

#include "v8datamodel/ModelInstance.h"

namespace RBX
{
	const char sTeams[] = "Teams";

	static Reflection::BoundFuncDesc<Teams, void(void), 0> teams_rebalanceTeamsFunction(&Teams::rebalanceTeams,
	    "RebalanceTeams", Reflection::FunctionDescriptor::NeedTrustedCaller); // 2008 pushes security 0
	static Reflection::BoundFuncDesc<Teams, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(void),
	    0>
	    func_teams(
	        &Teams::getTeams, "GetTeams", Reflection::FunctionDescriptor::NeedTrustedCaller); // 2008 pushes security 0

	Teams::Teams() : teams(std::vector<boost::shared_ptr<Instance> >())
	{
		setName(sTeams);
	}

	Teams::~Teams() {}

	bool Teams::askAddChild(const Instance* instance) const
	{
		return dynamic_cast<const Team*>(instance) != 0;
	}

	bool Teams::teamExists(BrickColor brickColor)
	{
		return getTeamFromTeamColor(brickColor) != NULL;
	}

	// Finds the team with a given color.
	Team* Teams::getTeamFromTeamColor(BrickColor brickColor)
	{
		for (size_t i = 0; i < numChildren(); i++)
		{
			Team* team = dynamic_cast<Team*>(getChild(i));
			if (team && team->getTeamColor() == brickColor)
				return team;
		}

		return NULL;
	}

	// Adds a new team child to the team list.
	void Teams::onChildAdded(Instance* child)
	{
		if (dynamic_cast<Team*>(child))
		{
			boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > >& myTeams = teams.write();
			myTeams->push_back(shared_from(child));
		}
	}

	// Removes a departing team child from the team list.
	void Teams::onChildRemoving(Instance* child)
	{
		if (dynamic_cast<Team*>(child))
		{
			boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > >& myTeams = teams.write();
			myTeams->erase(std::find(myTeams->begin(), myTeams->end(), shared_from(child)));
		}
	}

	void Teams::rebalanceTeams()
	{
		return;
	}

	// Counts non-neutral players of a team color.
	int Teams::getNumPlayersInTeam(BrickColor brickColor)
	{
		int numOfPlayers = 0;

		Network::Players* players = ServiceProvider::find<Network::Players>(this);

		for (size_t i = 0; i < players->numChildren(); i++)
		{
			Network::Player* player = dynamic_cast<Network::Player*>(players->getChild(i));
			if (player)
			{
				if (!player->getNeutral() && player->getTeamColor() == brickColor)
					numOfPlayers++;
			}
		}

		return numOfPlayers;
	}

	// True if any player is on a team.
	bool Teams::isTeamGame()
	{
		Network::Players* players = ServiceProvider::find<Network::Players>(this);

		for (size_t i = 0; i < players->numChildren(); i++)
		{
			Network::Player* player = dynamic_cast<Network::Player*>(players->getChild(i));
			if (player && !player->getNeutral())
				return true;
		}

		return false;
	}

	// Returns the player's team, or null if neutral.
	Team* Teams::getTeamFromPlayer(Network::Player* player)
	{
		if (player->getNeutral())
			return NULL;

		return getTeamFromTeamColor(player->getTeamColor());
	}

	// Returns the team colour of the player who owns the humanoid, or white if none.
	G3D::Color3 Teams::getTeamColorForHumanoid(Humanoid* humanoid)
	{
		Network::Players* players = ServiceProvider::find<Network::Players>(this);

		for (size_t i = 0; i < players->numChildren(); i++)
		{
			Network::Player* player = dynamic_cast<Network::Player*>(players->getChild(i));
			if (player)
			{
				if (!player->getNeutral() && player->getCharacter())
				{
					ModelInstance* character = player->getCharacter();
					if (character->findFirstChildOfType<Humanoid>() == humanoid)
					{
						return player->getTeamColor().color3();
					}
				}
			}
		}

		return G3D::Color3::white();
	}

	// Puts a new player on the auto-assignable team with the fewest players.
	void Teams::assignNewPlayerToTeam(Network::Player* player)
	{
		BrickColor best = BrickColor::lego_28;
		int best_count = 10000;
		bool found = false;

		for (size_t i = 0; i < numChildren(); i++)
		{
			Team* team = dynamic_cast<Team*>(getChild(i));
			if (team && team->getAutoAssignable() == true)
			{
				int count = getNumPlayersInTeam(team->getTeamColor());

				if (count < best_count)
				{
					best = team->getTeamColor();
					best_count = count;
					found = true;
				}
			}
		}

		if (found)
		{
			player->setTeamColor(best);
			player->setNeutral(false);
		}
	}
}

#include "v8datamodel/Feature.h"

#include "AppDraw/Draw.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/GameSettings.h"
#include "reflection/Metadata.h"

namespace RBX
{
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

typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, RBX::VelocityMotor>,
    boost::_bi::list1<boost::_bi::value<RBX::VelocityMotor*> > >
    VelocityMotorHoleBinder;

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
