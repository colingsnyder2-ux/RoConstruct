// Decal.cpp
// Decals, tools, hoppers, and HumanoidState base/state-machine transitions.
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

namespace RBX { namespace Reflection { template<> inline const Type& Type::singleton<TextureId>() { return Type::singleton<ContentId>(); } } // Type::singleton<TextureId> = singleton<ContentId>
 namespace Soundscape { class SoundId; } namespace Reflection { template<> inline const Type& Type::singleton<Soundscape::SoundId>() { return Type::singleton<ContentId>(); } }

	extern char sToolMouseCommand[]; // 2008 RTTI names mangle the template arg as 3PADA (char[], .data), see ??_R0 Described<...>

	class Tool;

	class ToolMouseCommand : public Named<ScriptMouseCommand, sToolMouseCommand>
	{
	private:
		boost::shared_ptr<Tool> tool;

		void updateTargetPoint(const UIEvent& uiEvent);
	public:
		ToolMouseCommand(Workspace* workspace, Tool* tool);
		virtual ~ToolMouseCommand();
		virtual MouseCommand* onMouseDown(const UIEvent& uiEvent);
		virtual void onMouseHover(const UIEvent& uiEvent);
		virtual void onMouseIdle(const UIEvent& uiEvent);
		virtual MouseCommand* onMouseUp(const UIEvent& uiEvent);
		// No getMouse override: the ToolMouseCommand vtable 0084183c has the same 16 slots as ScriptMouseCommand's
		// 0084a894, and Tool::getMouse 005ff680 calls the inherited non-virtual ScriptMouseCommand::getMouse 005cf8d0
		// directly (005ff6c7).
	};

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

	extern Reflection::PropDescriptor<Tool, G3D::CoordinateFrame> prop_Grip;
	extern Reflection::SignalDesc<Tool, void(boost::shared_ptr<Instance>)> event_Equipped;
	extern Reflection::SignalDesc<Tool, void(void)> event_Unequipped;
	extern Reflection::SignalDesc<Tool, void(void)> event_Activated;
	extern Reflection::SignalDesc<Tool, void(void)> event_Deactivated;

	Tool::ToolState Tool::computeDesiredState(Instance* testParent)
	{
		Humanoid* humanoid = Humanoid::modelIsCharacter(testParent);
		if (!humanoid)
			return IN_WORKSPACE;

		if (!humanoid->getTorso())
			return IN_CHARACTER;

		if (!humanoid->findRightArm() || !humanoid->findRightShoulder())
			return HAS_TORSO;

		return EQUIPPED;
	}

	// False if the character holds a tool that cannot currently be unequipped.
	bool Tool::characterCanUnequipTool(ModelInstance* character)
	{
		if (character && Humanoid::modelIsCharacter(character))
		{
			Tool* tool = character->findFirstChildOfType<Tool>();
			if (tool)
				return tool->canUnequip();
		}

		return true;
	}

	void Tool::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		for (size_t i = 0; i < numChildren(); i++)
		{
			if (IRenderable* renderable = dynamic_cast<IRenderable*>(getChild(i)))
				renderable->render3dSelect(adorn, selectState);
		}
	}

	void Tool::onLocalClicked()
	{
		Network::Player* localPlayer = Network::Players::findLocalPlayer(this);
		if (localPlayer && characterCanUnequipTool(localPlayer->getCharacter()))
		{
			if (getParent() == localPlayer->getPlayerBackpack())
			{
				moveAllToolsToBackpack(localPlayer);
				setParent(localPlayer->getCharacter());
			}
			else
			{
				setParent(localPlayer->getPlayerBackpack());
			}
		}
	}

	// Puts the tool back in the local player's backpack when another tool is clicked.
	void Tool::onLocalOtherClicked()
	{
		Network::Player* localPlayer = Network::Players::findLocalPlayer(this);
		if (localPlayer && characterCanUnequipTool(localPlayer->getCharacter()))
		{
			if (getParent() != localPlayer->getPlayerBackpack())
			{
				setParent(localPlayer->getPlayerBackpack());
			}
		}
	}

	void Tool::moveAllToolsToBackpack(Network::Player* player)
	{
		if (player && player->getCharacter())
		{
			ModelInstance* character = player->getCharacter();

			while (Tool* tool = character->findFirstChildOfType<Tool>())
			{
				tool->setParent(player->getPlayerBackpack());
			}
		}
	}

	// Gives a tool lying in the world to the player whose character touches its handle.
	void Tool::onEvent_HandleTouched(boost::shared_ptr<Instance> other)
	{
		if (backendToolState == IN_WORKSPACE)
		{
			Instance* character = other->getParent();

			if (computeDesiredState(character) == EQUIPPED &&
			    characterCanUnequipTool(dynamic_cast<ModelInstance*>(character)))
			{
				if (Network::Player* player = Network::Players::getPlayerFromCharacter(character))
				{
					if (canBePickedUpByPlayer(player))
					{
						moveAllToolsToBackpack(player);
						setParent(character);
					}
				}
			}
		}
	}

	// Welds the handle to the character's right arm when the tool is equipped.
	void Tool::upTo_Equipped()
	{
		handleTouched.disconnect();

		std::vector<boost::weak_ptr<PartInstance> > parts;
		PartInstance::findParts(this, parts);
		DragUtilities::unJoinFromOutsiders(parts);

		Humanoid* humanoid = Humanoid::modelIsCharacter(getParent());
		PartInstance* arm = humanoid->getRightArm();
		PartInstance* handle = const_cast<PartInstance*>(getHandleConst());
		if (handle)
			handle->setCanCollide(false);

		buildWeld(arm, handle, humanoid->getRightArmGrip(), grip, "RightGrip");
	}

	// Changes the local tool state, firing the equip and activation events for the transition.
	void Tool::setBackendToolStateNoReplicate(int value)
	{
		ToolState state = (ToolState)value;

		if (backendToolState < EQUIPPED && state >= EQUIPPED)
		{
			onEquipping();
			event_Equipped.fire(this, getMouse());
		}

		if (state == ACTIVATED)
			event_Activated.fire(this);

		if (backendToolState == ACTIVATED)
			event_Deactivated.fire(this);

		if (backendToolState >= EQUIPPED && state < EQUIPPED)
		{
			event_Unequipped.fire(this);

			if (toolMouseCommand)
			{
				toolMouseCommand = NULL;
				workspace->setDefaultMouseCommand();
				workspace = NULL;
			}
		}

		backendToolState = state;
	}

	// Updates the tool state when it moves between the workspace, backpacks and characters.
	// onAncestorChanged.
	void Tool::onAncestorChanged(const AncestorChanged& event)
	{
		ToolState oldState = backendToolState;

		const ServiceProvider* oldProvider = ServiceProvider::findServiceProvider(event.oldParent);
		const ServiceProvider* newProvider = ServiceProvider::findServiceProvider(event.newParent);

		if (oldProvider)
		{
			if (Network::Players::backendProcessing(oldProvider, true))
				setDesiredState(NOTHING, oldProvider);
			else
				setBackendToolStateNoReplicate(NOTHING);
		}

		Instance::onAncestorChanged(event);

		if (newProvider)
		{
			if (Network::Players::backendProcessing(newProvider, true))
			{
				rebuildBackendState();
			}
			else if (getParent() == Network::Players::findLocalCharacter(this))
			{
				if (oldState >= EQUIPPED)
					setBackendToolStateNoReplicate(HAS_TORSO);

				setBackendToolStateNoReplicate(EQUIPPED);
			}
		}
	}

	// Sets the grip offset and applies it to the existing weld.
	// setGrip.
	void Tool::setGrip(const G3D::CoordinateFrame& value)
	{
		if (value != grip)
		{
			grip = value;

			if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
				workspace->raiseDrawChanged();

			raisePropertyChanged(prop_Grip);

			if (weld)
				weld->setC1(grip);
		}
	}

	const char sTool[] = "Tool"; // 008416d0 (classDescriptor 005c3810, constructor setName)

	// INFERRED: prop_Grip and the event_* descriptors have external linkage.
	Reflection::PropDescriptor<Tool, G3D::CoordinateFrame> prop_Grip(
	    "Grip", "Appearance", &Tool::getGrip, &Tool::setGrip, Reflection::PropertyDescriptor::STREAMING);
	static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripPos(
	    "GripPos", "Appearance", &Tool::getGripPos, &Tool::setGripPos, Reflection::PropertyDescriptor::UI);
	static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripForward(
	    "GripForward", "Appearance", &Tool::getGripForward, &Tool::setGripForward, Reflection::PropertyDescriptor::UI);
	static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripUp(
	    "GripUp", "Appearance", &Tool::getGripUp, &Tool::setGripUp, Reflection::PropertyDescriptor::UI);
	static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripRight(
	    "GripRight", "Appearance", &Tool::getGripRight, &Tool::setGripRight, Reflection::PropertyDescriptor::UI);
	extern "C" Reflection::PropDescriptor<Tool, int> prop_BackendToolState("BackendToolState", "Appearance",
	    &Tool::getBackendToolState, &Tool::setBackendToolState, Reflection::PropertyDescriptor::STREAMING);
	Reflection::PropDescriptor<Tool, int> prop_FrontendActivationState("ActivationState", "Appearance",
	    &Tool::getFrontendActivationState, &Tool::setFrontendActivationState,
	    Reflection::PropertyDescriptor::STREAMING);
	Reflection::BoundProp<bool, 1> Tool::prop_Enabled(
	    "Enabled", "State", &Tool::enabled, Reflection::PropertyDescriptor::STANDARD);
	Reflection::SignalDesc<Tool, void(boost::shared_ptr<Instance>)> event_Equipped("Equipped", "mouse");
	Reflection::SignalDesc<Tool, void(void)> event_Unequipped("Unequipped");
	Reflection::SignalDesc<Tool, void(void)> event_Activated("Activated");
	Reflection::SignalDesc<Tool, void(void)> event_Deactivated("Deactivated");

	// Loads a property from XML but ignores the saved tool state properties.
	// readProperty.
	void Tool::readProperty(const XmlElement* propertyElement, IReferenceBinder& binder)
	{
		const Name* name = NULL;
		if (const XmlAttribute* attrib = propertyElement->findAttribute(name_name))
		{
			if (attrib->getValue(name))
			{
				if (name->name == "BackendToolState" || name->name == "ActivationState")
					return;
			}
		}

		Instance::readProperty(propertyElement, binder);
	}

	__declspec(noinline) void Tool::downFrom_InCharacter()
	{
		characterChildAdded.disconnect();
		characterChildRemoved.disconnect();
	}

	__declspec(noinline) void Tool::downFrom_HasTorso()
	{
		torsoChildAdded.disconnect();
		torsoChildRemoved.disconnect();
	}

	const G3D::Vector3 Tool::getGripPos() const
	{
		return grip.translation;
	}

	const G3D::Vector3 Tool::getGripForward() const
	{
		return grip.lookVector();
	}

	const G3D::Vector3 Tool::getGripUp() const
	{
		return grip.upVector();
	}

	const G3D::Vector3 Tool::getGripRight() const
	{
		return grip.rightVector();
	}

	const PartInstance* Tool::getHandleConst() const
	{
		return dynamic_cast<PartInstance*>(findFirstChildByName("Handle"));
	}

	PartInstance* Tool::getHandle()
	{
		return const_cast<PartInstance*>(getHandleConst());
	}

	const G3D::CoordinateFrame Tool::getLocation() const
	{
		const PartInstance* handle = getHandleConst();
		return handle ? handle->getCoordinateFrame() : G3D::CoordinateFrame();
	}

	Tool::~Tool() {}

	// Sets and replicates the tool's backend state.
	void Tool::setBackendToolState(int value)
	{
		if (value != backendToolState)
		{
			setBackendToolStateNoReplicate(value);
			raisePropertyChanged(prop_BackendToolState);
		}
	}

	// computeDesiredState() is inlined into rebuildBackendState.
	Tool::ToolState Tool::computeDesiredState()
	{
		if (!getHandleConst())
			return NOTHING;

		if (!Workspace::contextInWorkspace(this))
			return HAS_HANDLE;

		return computeDesiredState(getParent());
	}

	void Tool::rebuildBackendState()
	{
		ToolState desiredState = computeDesiredState();
		setDesiredState(desiredState, ServiceProvider::findServiceProvider(this));
	}

	void Tool::onEvent_RemovedBackend(boost::shared_ptr<Instance> child)
	{
		if (ServiceProvider::findServiceProvider(this) && child.get() != this)
		{
			if (child.get() == weld.get())
				setDesiredState(HAS_TORSO, ServiceProvider::findServiceProvider(this));

			rebuildBackendState();
		}
	}

	// Listens for touches on the handle, or disconnects if there is no handle.
	void Tool::connectTouchEvent()
	{
		if (const PartInstance* handle = getHandleConst())
		{
			handleTouched = PartInstance::event_Touched.connect(
			    const_cast<PartInstance*>(handle), boost::bind(&Tool::onEvent_HandleTouched, this, _1), 10);
		}
		else
		{
			handleTouched.disconnect();
		}
	}

	// Removes the grip weld on unequip and drops the handle in front of the character.
	void Tool::downFrom_Equipped()
	{
		ModelInstance* character = NULL;

		if (weld)
		{
			if (PartInstance* part0 = weld->getPart0())
				character = dynamic_cast<ModelInstance*>(part0->getParent());

			weld->setParent(NULL);
			weld.reset();
		}

		if (PartInstance* handle = getHandle())
		{
			handle->setCanCollide(true);

			if (Humanoid::modelIsCharacter(character))
			{
				G3D::CoordinateFrame cf = character->getLocation();
				G3D::Vector3 pos = cf.translation;
				pos.y += 4;
				pos += cf.lookVector() * 8;

				handle->moveToPoint(pos);
				handle->setRotationalVelocity(G3D::Vector3(1, 1, 1));
			}
		}

		connectTouchEvent();
	}

	// For the local character, installs the tool's mouse command on the workspace.
	void Tool::onEquipping()
	{
		if (getParent() && getParent() == Network::Players::findLocalCharacter(this))
		{
			workspace = ServiceProvider::find<Workspace>(this);
			toolMouseCommand = new ToolMouseCommand(workspace, this);
			workspace->setMouseCommand(toolMouseCommand);
		}
	}

	void Tool::setGripPos(const G3D::Vector3& v)
	{
		setGrip(G3D::CoordinateFrame(grip.rotation, v));
	}

	void Tool::setGripForward(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = grip;
		G3D::Vector3 oldX = c.rotation.getColumn(0);
		G3D::Vector3 oldY = c.rotation.getColumn(1);

		G3D::Vector3 z = -v.direction();
		G3D::Vector3 x = oldY.cross(z);
		x.unitize();

		G3D::Vector3 y = z.cross(x);
		y.unitize();

		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);

		setGrip(c);
	}

	Tool::Tool() : backendToolState(NOTHING), frontendActivationState(0), toolMouseCommand(NULL), enabled(true)
	{
		setName(sTool);
	}

	// drawSelected inlines as backendToolState >= EQUIPPED (+0x1c4 >= 5).
	void Tool::setFrontendActivationState(int value)
	{
		int prevState = frontendActivationState;

		if (value > frontendActivationState)
		{
			frontendActivationState = value;
			raisePropertyChanged(prop_FrontendActivationState);

			if (ServiceProvider::findServiceProvider(this) && Network::Players::backendProcessing(this, true) &&
			    Tool::drawSelected())
			{
				if (value - 1 > prevState)
					setBackendToolState((value - 1) % 2 == 0 ? EQUIPPED : ACTIVATED);

				setBackendToolState(value % 2 == 0 ? EQUIPPED : ACTIVATED);
			}
		}
	}

	boost::shared_ptr<Mouse> Tool::getMouse()
	{
		boost::shared_ptr<Mouse> mouse;

		if (toolMouseCommand)
			mouse = toolMouseCommand->getMouse();
		else
			mouse = Creatable<Instance>::create<Mouse>();

		return mouse;
	}

	__declspec(noinline) void Tool::activate()
	{
		setFrontendActivationState(frontendActivationState + (frontendActivationState % 2) + 1);
	}

	__declspec(noinline) void Tool::deactivate()
	{
		setFrontendActivationState(frontendActivationState + ((frontendActivationState + 1) % 2) + 1);
	}

	void Tool::onEvent_AddedBackend(boost::shared_ptr<Instance> instance)
	{
		if (instance.get() != this)
			rebuildBackendState();
	}

	// Watches the character's children for changes while the tool is in the character.
	void Tool::upTo_InCharacter()
	{
		characterChildAdded =
		    Instance::event_childAdded.connect(getParent(), boost::bind(&Tool::onEvent_AddedBackend, this, _1), 10);
		characterChildRemoved =
		    Instance::event_childRemoved.connect(getParent(), boost::bind(&Tool::onEvent_RemovedBackend, this, _1), 10);
	}

	// Watches the torso's children for changes once the character has a torso.
	void Tool::upTo_HasTorso()
	{
		Humanoid* humanoid = Humanoid::modelIsCharacter(getParent());
		PartInstance* torso = humanoid->getTorso();

		torsoChildAdded =
		    Instance::event_childAdded.connect(torso, boost::bind(&Tool::onEvent_AddedBackend, this, _1), 10);
		torsoChildRemoved =
		    Instance::event_childRemoved.connect(torso, boost::bind(&Tool::onEvent_RemovedBackend, this, _1), 10);
	}

	// Rebuilds the grip rotation from a new up vector.
	void Tool::setGripUp(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = grip;
		G3D::Vector3 col0 = c.rotation.getColumn(0);
		G3D::Vector3 oldZ = c.rotation.getColumn(2);

		G3D::Vector3 y = v.direction();
		G3D::Vector3 yc = y;
		G3D::Vector3 oldX = col0;

		G3D::Vector3 z = oldX.cross(yc);
		z.unitize();

		G3D::Vector3 yy = y;
		G3D::Vector3 zc = z;
		G3D::Vector3 x = yy.cross(zc);
		x.unitize();

		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);

		setGrip(c);
	}

	// Rebuilds the grip rotation from a new right vector.
	void Tool::setGripRight(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = grip;
		G3D::Vector3 col1 = c.rotation.getColumn(1);
		G3D::Vector3 oldZ = c.rotation.getColumn(2);

		G3D::Vector3 x = v.direction();
		G3D::Vector3 xc = x;
		G3D::Vector3 oldY = col1;

		G3D::Vector3 z = xc.cross(oldY);
		z.unitize();

		G3D::Vector3 xx = x;
		G3D::Vector3 zc = z;
		G3D::Vector3 y = zc.cross(xx);
		y.unitize();

		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);

		setGrip(c);
	}

	// Moves all of a character's tools back into the workspace.
	void Tool::dropAll(ModelInstance* character)
	{
		Workspace* workspace = Workspace::findWorkspace(character);
		if (workspace)
		{
			Tool* tool = character->findFirstChildOfType<Tool>();
			while (tool)
			{
				tool->setParent(workspace);
				tool = character->findFirstChildOfType<Tool>();
			}
		}
	}

	template <>
	struct NativeToolText<DecalTool>
	{
		static const char* get()
		{
			return sDecalTool;
		}
	};

	template <>
	const Name& Named<SurfaceTool, sDecalTool>::getName() const
	{
		return NativeToolName<DecalTool>::get();
	}

	// INFERRED: ToolMouseCommand's name is declared through Name::declare<sToolMouseCommand> (Thunk_005fd800
	// instantiates callDoDeclare for it)
	template <>
	const Name& Named<ScriptMouseCommand, sToolMouseCommand>::getName() const
	{
		return Name::declare<sToolMouseCommand>();
	}

	void LocalBackpack::cycleUp() {}

	void LocalBackpack::cycleDown() {}

	// inline empty stand-ins reproduce the inlined-to-nothing switch cases and the original 7/6-entry
	// jump tables without redefining Tool members from the separate Tool.cpp unit.
	namespace
	{
		inline void emptyUpToWorkspace() {}

		inline void emptyUpToActivated() {}

		inline void emptyDownFromWorkspace() {}
	}

	// walk backendToolState one step at a time toward the desired state.
	// switch-on-backendToolState with all 7 up / 6 down enum cases.
	void Tool::setDesiredState(ToolState desiredState, const ServiceProvider* serviceProvider)
	{
		do
		{
			int next;

			if ((int)desiredState > (int)backendToolState)
			{
				switch (backendToolState)
				{
					case HAS_TORSO:
						upTo_Equipped();
						break;
					case IN_CHARACTER:
						upTo_HasTorso();
						break;
					case IN_WORKSPACE:
						upTo_InCharacter();
						break;
					case HAS_HANDLE:
						emptyUpToWorkspace();
						break;
					case NOTHING:
						connectTouchEvent();
						break;
					case EQUIPPED:
						emptyUpToActivated();
						break;
					case ACTIVATED:
						emptyUpToActivated();
						break;
				}
				next = (int)backendToolState + 1;
			}
			else if ((int)desiredState < (int)backendToolState)
			{
				switch (backendToolState)
				{
					case EQUIPPED:
						downFrom_Equipped();
						break;
					case HAS_TORSO:
						downFrom_HasTorso();
						break;
					case IN_CHARACTER:
						downFrom_InCharacter();
						break;
					case IN_WORKSPACE:
						emptyDownFromWorkspace();
						break;
					case HAS_HANDLE:
						handleTouched.disconnect();
						break; // downFrom_HasHandle() inlined
					case NOTHING:
						emptyDownFromWorkspace();
						break;
				}
				next = (int)backendToolState - 1;
			}
			else
			{
				continue;
			}

			if (next != (int)backendToolState)
			{
				setBackendToolStateNoReplicate(next);
				raisePropertyChanged(prop_BackendToolState);
			}
		} while ((int)desiredState != (int)backendToolState);
	}

	char sToolMouseCommand[] = "ToolMouseCommand";

	ToolMouseCommand::ToolMouseCommand(Workspace* workspace, Tool* tool) : Base(workspace), tool(shared_from(tool)) {}

	ToolMouseCommand::~ToolMouseCommand() {}

	void ToolMouseCommand::onMouseHover(const UIEvent& uiEvent)
	{
		updateTargetPoint(uiEvent);
		ScriptMouseCommand::onMouseHover(uiEvent);
	}

	void ToolMouseCommand::onMouseIdle(const UIEvent& uiEvent)
	{
		updateTargetPoint(uiEvent);
		ScriptMouseCommand::onMouseIdle(uiEvent);
	}

	// Activates the tool toward the clicked point.
	MouseCommand* ToolMouseCommand::onMouseDown(const UIEvent& uiEvent)
	{
		updateTargetPoint(uiEvent);
		tool->activate();
		return ScriptMouseCommand::onMouseDown(uiEvent);
	}

	// Deactivates the tool on mouse release.
	MouseCommand* ToolMouseCommand::onMouseUp(const UIEvent& uiEvent)
	{
		updateTargetPoint(uiEvent);
		tool->deactivate();
		return ScriptMouseCommand::onMouseUp(uiEvent);
	}

	// Sets the humanoid's aim point from the mouse, or along the ray if nothing is hit.
	void ToolMouseCommand::updateTargetPoint(const UIEvent& uiEvent)
	{
		G3D::Vector3 hitWorld;

		Humanoid* humanoid = Humanoid::getLocalHumanoidFromContext(tool.get());
		if (!humanoid)
			return;

		if (!getPartByLocalCharacter(uiEvent, hitWorld))
		{
			G3D::Ray ray = getSearchRay(uiEvent);
			hitWorld = humanoid->getHead() ? humanoid->getHead()->getCoordinateFrame().translation : ray.origin;
			hitWorld += ray.direction;
		}

		humanoid->setTargetPoint(hitWorld);
	}

	const char sLegacyHopperService[] = "Hopper";

	const char sStarterPackService[] = "StarterPack";

	const char sHopperBin[] = "HopperBin";

	const char sBackpackItem[] = "BackpackItem";

	extern Reflection::SignalDesc<HopperBin, void(boost::shared_ptr<Instance>)> desc_Selected;
	extern Reflection::PropDescriptor<BackpackItem, TextureId> desc_TextureId;

	// Draws the starter pack items with a caption explaining them.
	void StarterPackService::render2d(Adorn* adorn)
	{
		TopMenuBar::render2d(adorn);

		if (findFirstChildOfType<BackpackItem>())
		{
			Adorn* a = adorn;
			G3D::Rect2D viewPort = a->getViewport();
			int fontSize = GuiRoot::normalizedFontSize(12);
			G3D::Vector2 pos2d = viewPort.x0y1() + G3D::Vector2(4.0f, -4.0f);

			a->drawFont2D("StarterPack - these items will be given to each new player", pos2d, fontSize,
			    G3D::Color3::white(), G3D::Color4::zero(), Adorn::XALIGN_LEFT, Adorn::YALIGN_BOTTOM,
			    Adorn::PROPORTIONAL_SPACING);
		}
	}

	// Sets the item's icon texture and requests a redraw.
	void BackpackItem::setTextureId(const TextureId& value)
	{
		if (value != textureId)
		{
			textureId = value;

			Workspace* workspace = ServiceProvider::find<Workspace>(this);
			if (workspace)
				workspace->raiseDrawChanged();

			raisePropertyChanged(desc_TextureId);
		}
	}

	// Installs a script mouse command and fires Selected with its mouse.
	void HopperBin::onSelectScript()
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (workspace)
		{
			ScriptMouseCommand* command = new ScriptMouseCommand(workspace);
			workspace->setMouseCommand(command);
			desc_Selected.fire(this, command->getMouse());
		}
	}

	// Runs the built-in tool verb that matches the bin type.
	void HopperBin::onSelectCommand()
	{
		DataModel* root = static_cast<DataModel*>(getRootAncestor());

		std::string command = Reflection::EnumDesc<BinType>::singleton().convertToString(binType) + "Tool";

		Verb* verb = root->getVerb(command);

		if (verb->isEnabled())
		{
			Workspace* workspace = ServiceProvider::find<Workspace>(this);
			if (workspace)
				verb->doIt(&workspace->getDataState());
		}
	}

	// Sets the texture from a legacy texture name under Textures.
	void HopperBin::setLegacyTextureName(const std::string& value)
	{
		// The TextureId is a named local so the temporaries die before the call.
		TextureId textureId = ContentId::fromAssets("Textures\\" + value + ".png");
		setTextureId(textureId);
	}

	// INFERRED: the text is turned into a string before the enum's Name lookup.
	template<class Enum>
	static inline bool convertEnumText(const Reflection::EnumDesc<Enum>& desc, const char* text, Enum& value)
	{
		return desc.convertToValue(Name::lookup(text), value);
	}

	// Sets the bin type from legacy command text, defaulting to Script.
	void HopperBin::setLegacyCommand(const std::string& text)
	{
		BinType newBinType;

		if (!convertEnumText(Reflection::EnumDesc<BinType>::singleton(), text.c_str(), newBinType))
		{
			newBinType = SCRIPT_BIN;
		}

		setBinType(newBinType);
	}

	Reflection::PropDescriptor<BackpackItem, TextureId> desc_TextureId("TextureId", "Data", &BackpackItem::getTextureId,
	    &BackpackItem::setTextureId, Reflection::PropertyDescriptor::STANDARD);
	Reflection::EnumPropDescriptor<HopperBin, HopperBin::BinType> desc_BinType(
	    "BinType", "Data", &HopperBin::getBinType, &HopperBin::setBinType, Reflection::PropertyDescriptor::STANDARD);
	Reflection::SignalDesc<HopperBin, void(boost::shared_ptr<Instance>)> desc_Selected("Selected", "mouse");
	static Reflection::SignalDesc<HopperBin, void(void)> desc_Deselected("Deselected");
	static Reflection::PropDescriptor<HopperBin, std::string> desc_legacyCommand(
	    "Command", "Data", NULL, &HopperBin::setLegacyCommand, Reflection::PropertyDescriptor::LEGACY);
	static Reflection::PropDescriptor<HopperBin, std::string> desc_legacyTextureName(
	    "TextureName", "Data", NULL, &HopperBin::setLegacyTextureName, Reflection::PropertyDescriptor::LEGACY);

	// Registers the HopperBin type names.
	Reflection::EnumDesc<HopperBin::BinType>::EnumDesc() : EnumDescriptor("BinType", typeid(HopperBin::BinType))
	{
		addPair(HopperBin::SCRIPT_BIN, "Script");
		addPair(HopperBin::GAME_TOOL, "GameTool");
		addPair(HopperBin::GRAB_TOOL, "Grab");
		addPair(HopperBin::CLONE_TOOL, "Clone");
		addPair(HopperBin::HAMMER_TOOL, "Hammer");
		addPair(HopperBin::SLINGSHOT_TOOL, "Slingshot");
		addPair(HopperBin::ROCKET_TOOL, "Rocket");
		addPair(HopperBin::LASER_TOOL, "Laser");
	}

	const TextureId BackpackItem::getTextureId() const
	{
		return textureId;
	}

	G3D::Vector2 BackpackItem::getSize() const
	{
		float width = GuiRoot::toPixelSize(G3D::Vector2(10.0f, 10.0f)).x;
		return G3D::Vector2(width, width);
	}

	bool Hopper::askAddChild(const Instance* instance) const
	{
		return dynamic_cast<const BackpackItem*>(instance) != NULL;
	}

	bool Hopper::askSetParent(const Instance* instance) const
	{
		return true;
	}

	// Draws the backpack slot with its number, icon and label.
	void BackpackItem::render2d(Adorn* adorn)
	{
		bool overlay = false;
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (workspace && workspace->imageServerViewHack)
			overlay = true;
		Rect rect = overlay ? Rect(GuiRoot::getCanvasSize()) : getMyRect();
		int fontSize = GuiRoot::normalizedFontSize(12);

		float side = rect.size().x * 0.2f;
		Rect numberRect =
		    Rect::fromLowSize(G3D::Vector2(rect.low.x + 2, rect.high.y - 2 - side), G3D::Vector2(side, side));
		if (!overlay)
			adorn->rect2d(rect.toRect2D(), translucentBackdrop());
		if (isEnabled())
		{
			adorn->rect2d(numberRect.toRect2D(), G3D::Color3::gray());
			{
				G3D::Color4 fontColor(G3D::Color3::white());
				int number = (getParent() ? getParent()->findChildIndex(this) : -1) + 1;
				adorn->drawFont2D(StringConverter<int>::convertToString(number), numberRect.center(), fontSize,
				    fontColor, G3D::Color4::zero(), Adorn::XALIGN_CENTER, Adorn::YALIGN_CENTER,
				    Adorn::PROPORTIONAL_SPACING);
			}
		}

		if (drawSelected())
			adorn->outlineRect2d(rect.toRect2D(), 3, G3D::Color3::green());
		if (guiImageDraw.setImage(adorn, textureId))
			guiImageDraw.render2d(adorn, isEnabled() || overlay, rect.inset(fontSize), widgetState);
		else
			Widget::render2d(adorn);
	}

	bool BackpackItem::askSetParent(const Instance* instance) const
	{
		return true;
	}

	bool BackpackItem::askAddChild(const Instance* instance) const
	{
		return true;
	}

	Hopper::Hopper()
	{
		yLocation = Rect::BOTTOM;
	}

	bool BackpackItem::isEnabled()
	{
		return getParent() && dynamic_cast<Backpack*>(getParent()) != NULL;
	}

	LegacyHopperService::~LegacyHopperService() {}

	// Moves legacy hopper contents into the starter pack, then removes itself.
	void LegacyHopperService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (newProvider)
		{
			StarterPackService* starterPack = ServiceProvider::find<StarterPackService>(newProvider);
			while (numChildren() > 0)
				getChild(0)->setParent(starterPack);
			setParent(NULL);
		}
	}

	StarterPackService::StarterPackService()
	{
		setName(sStarterPackService);
	}

	LegacyHopperService::LegacyHopperService()
	{
		setName(sLegacyHopperService);
	}

	// Selects the bin, running its script or tool; clicking again deselects.
	void HopperBin::onLocalClicked()
	{
		if (!active)
		{
			active = true;
			if (binType == SCRIPT_BIN)
				onSelectScript();
			else
				onSelectCommand();
		}
		else
		{
			onLocalOtherClicked();
		}
	}

	// Deselects the bin when another one is clicked.
	void HopperBin::onLocalOtherClicked()
	{
		if (active)
		{
			if (binType == SCRIPT_BIN)
				desc_Deselected.fire(this);
			active = false;
			if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
				workspace->setDefaultMouseCommand();
		}
	}

	HopperBin::HopperBin() : binType(SCRIPT_BIN), active(false)
	{
		setName("HopperBin");
	}
}

// ___RTDynamicCast

struct Container;

struct Proxy
{
	Container* container;
};

struct Container
{
	Proxy* proxy;
	unsigned char padding[8];
	unsigned char* first;
	unsigned char* last;
};

// INFERRED: class type unknown; target is a destructor-like body that resets vtables then tail-jumps to a shared
// cleanup.

namespace RBX
{
	const char sBackpack[] = "Backpack";

	// Changes the tool type and, for built-in tools, sets the matching icon texture name.
	void HopperBin::setBinType(const BinType value)
	{
		if (value != binType)
		{
			binType = value;
			raisePropertyChanged(desc_BinType);
			if (binType != SCRIPT_BIN)
			{
				std::string name = Reflection::EnumDesc<BinType>::singleton().convertToString(binType);
				setLegacyTextureName(name);
			}
		}
	}

	Backpack::Backpack()
	{
		setName("Backpack");
	}

	// Decides if this backpack should run a script, based on script type and local or server side.
	IScriptOwner* Backpack::scriptShouldRun(Script* script)
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (workspace)
		{
			bool isLocalBackpack = getParent() == Network::Players::findLocalPlayer(this);
			bool backend = Network::Players::backendProcessing(this, true);
			bool isLocalScript = dynamic_cast<LocalScript*>(script) != NULL;
			bool inHopperBin = dynamic_cast<HopperBin*>(script->getParent()) != NULL;

			if (!isLocalScript)
			{
				if (!(inHopperBin && isLocalBackpack) && !backend)
					return NULL;
			}
			else if (!isLocalBackpack)
				return NULL;
			return workspace;
		}
		return NULL;
	}

	// Throws if called on a client that is not also the server.
	static void checkRunPermissions(Instance* instance)
	{
		if (Network::Players::clientIsPresent(instance, true) && !Network::Players::serverIsPresent(instance, true))
		{
			std::string message("Insufficinet permissions");
			throw std::runtime_error(message);
		}
	}

	LocalBackpack::LocalBackpack() : lastRemovedIndex(-1)
	{
		yLocation = Rect::BOTTOM;
	}

	const char sLocalBackpackItem[] = "LocalBackpackItem";
	const char sLocalBackpack[] = "LocalBackpack";

	LocalBackpackItem::LocalBackpackItem() {}

	G3D::Vector2 LocalBackpackItem::getSize() const
	{
		float width = GuiRoot::toPixelSize(G3D::Vector2(10.0f, 10.0f)).x;
		return G3D::Vector2(width, width);
	}

	// Draws a local backpack slot with its number and tool image.
	void LocalBackpackItem::render2d(Adorn* adorn)
	{
		int fontSize = GuiRoot::normalizedFontSize(12);
		Rect rect = getMyRect();
		float side = rect.size().x * 0.2f;
		Rect numberRect =
		    Rect::fromLowSize(G3D::Vector2(rect.low.x + 2.0f, rect.high.y - 2.0f - side), G3D::Vector2(side, side));
		adorn->rect2d(rect.toRect2D(), translucentBackdrop());
		adorn->rect2d(numberRect.toRect2D(), G3D::Color3::gray());
		{
			G3D::Color4 fontColor(G3D::Color3::white());
			int number = getParent()->findChildIndex(this) + 1;
			adorn->drawFont2D(StringConverter<int>::convertToString(number), numberRect.center(), fontSize, fontColor,
			    G3D::Color4::clear(), Adorn::XALIGN_CENTER, Adorn::YALIGN_CENTER, Adorn::PROPORTIONAL_SPACING);
		}
		if (myItem.get())
		{
			if (myItem->drawSelected())
				adorn->outlineRect2d(rect.toRect2D(), 3.0f, G3D::Color3::green());
			if (guiImageDraw.setImage(adorn, myItem->getTextureId()))
			{
				Rect imageRect(rect);
				imageRect.low.x = rect.low.x + fontSize;
				imageRect.low.y = rect.low.y + fontSize;
				imageRect.high.x = rect.high.x - fontSize;
				imageRect.high.y = rect.high.y - fontSize;
				guiImageDraw.render2d(adorn, myItem->drawEnabled(), imageRect, widgetState);
			}
			else
			{
				setName(myItem->getName());
				Widget::render2d(adorn);
			}
		}
		else
		{
			Widget::render2d(adorn);
		}
	}

	void LocalBackpackItem::onClick(const GuiEvent& event)
	{
		static_cast<LocalBackpack*>(getParent())->onClick(this);
	}

	void LocalBackpackItem::setItem(BackpackItem* item)
	{
		myItem = shared_from(item);
	}

	LocalBackpack::~LocalBackpack()
	{
		clearAll();
	}

	void LocalBackpack::onClick(LocalBackpackItem* clickedItem)
	{
		pendingClick = shared_from(clickedItem->getItem());
	}

	// Clicks the backpack item for a number key.
	bool LocalBackpack::onKey(int key)
	{
		if (key <= numChildren())
		{
			onClick(static_cast<LocalBackpackItem*>(getChild(key - 1)));
			return true;
		}
		return false;
	}

	// Processes a pending click by updating the matching backpack items.
	void LocalBackpack::onHeartbeat()
	{
		if (pendingClick.get())
		{
			boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = children.read();
			if (c)
			{
				for (std::vector<boost::shared_ptr<Instance> >::const_iterator iter = c->begin(); iter != c->end();
				    ++iter)
				{
					LocalBackpackItem* item = static_cast<LocalBackpackItem*>(iter->get());
					if (item->getItem() != pendingClick.get())
						item->getItem()->onLocalOtherClicked();
				}
			}
			pendingClick->onLocalClicked();
			pendingClick.reset();
		}
	}

	// Stops watching the local character.
	void LocalBackpack::clearLocalCharacter()
	{
		if (localCharacter)
		{
			Notifier<Instance, DescendantAdded>::disconnect(localCharacter, this);
			Notifier<Instance, DescendantRemoving>::disconnect(localCharacter, this);
			localCharacter.reset();
		}
	}

	// Clears the slots and stops watching the local player.
	void LocalBackpack::clearLocalPlayer()
	{
		removeAllChildren();
		if (localPlayer)
		{
			Notifier<Instance, ChildAdded>::disconnect(localPlayer, this);
			Notifier<Instance, ChildRemoved>::disconnect(localPlayer, this);
			Notifier<Network::Player, Network::CharacterAdded>::disconnect(localPlayer, this);
			Notifier<Network::Player, Network::CharacterRemoving>::disconnect(localPlayer, this);
			localPlayer.reset();
		}
	}

	// Clears the slots and stops watching the backpack.
	void LocalBackpack::clearLocalBackpack()
	{
		removeAllChildren();
		if (localBackpack)
		{
			Notifier<Instance, ChildAdded>::disconnect(localBackpack, this);
			Notifier<Instance, ChildRemoved>::disconnect(localBackpack, this);
			localBackpack.reset();
		}
		lastRemovedIndex = -1;
	}

	// Drops every listener on character, player, backpack and player list.
	void LocalBackpack::clearAll()
	{
		clearLocalCharacter();
		clearLocalPlayer();
		clearLocalBackpack();
		if (players)
		{
			players->Notifier<Instance, ChildAdded>::removeListener(this);
			Notifier<Instance, ChildRemoved>::disconnect(players, this);
			players.reset();
		}
	}

	// Watches the new character for tools added or removed.
	void LocalBackpack::onLocalCharacterAdded(Instance* added)
	{
		localCharacter = shared_from(added);
		Notifier<Instance, DescendantAdded>::connect(localCharacter, this);
		Notifier<Instance, DescendantRemoving>::connect(localCharacter, this);
	}

	// Watches the local player for children and character changes.
	void LocalBackpack::onLocalPlayerAdded(Network::Player* added)
	{
		localPlayer = shared_from(added);
		Notifier<Instance, ChildAdded>::connect(localPlayer, this);
		Notifier<Instance, ChildRemoved>::connect(localPlayer, this);
		Notifier<Network::Player, Network::CharacterAdded>::connect(localPlayer, this);
		Notifier<Network::Player, Network::CharacterRemoving>::connect(localPlayer, this);
	}

	// Watches the backpack for items.
	void LocalBackpack::onLocalBackpackAdded(Backpack* added)
	{
		localBackpack = shared_from(added);
		Notifier<Instance, ChildAdded>::connect(localBackpack, this);
		Notifier<Instance, ChildRemoved>::connect(localBackpack, this);
	}

	// Rebuilds listeners when the object moves between service providers.
	void LocalBackpack::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider)
			clearAll();
		if (newProvider)
		{
			players = shared_from(ServiceProvider::create<Network::Players>(this));
			Notifier<Instance, ChildAdded>::connect(players, this);
			Notifier<Instance, ChildRemoved>::connect(players, this);
		}
	}

	// Removes the slot that shows an item and forgets a pending click on it.
	void LocalBackpack::removeBackpackItem(BackpackItem* item)
	{
		for (size_t i = 0; i < numChildren(); ++i)
			{
				LocalBackpackItem* localItem = static_cast<LocalBackpackItem*>(getChild(i));
				if (localItem->getItem() == item)
				{
					lastRemovedIndex = i;
					localItem->setParent(NULL);
					if (item == pendingClick.get())
						pendingClick.reset();
					return;
				}
			}
		RBXASSERT(false); // every item has a slot
	}

	// Adds a slot for an item, reusing the position of the last removed one.
	void LocalBackpack::insertBackpackItem(BackpackItem* item)
	{
		boost::shared_ptr<LocalBackpackItem> localItem = Creatable<Instance>::create<LocalBackpackItem>();
		localItem->setParent(this);
		int last = (int)numChildren() - 1;
		int insertAt = lastRemovedIndex >= 0 ? std::min(lastRemovedIndex, last) : last;
		for (int i = last; i > insertAt; --i)
		{
			LocalBackpackItem* previous = static_cast<LocalBackpackItem*>(getChild(i - 1));
			LocalBackpackItem* current = static_cast<LocalBackpackItem*>(getChild(i));
			current->setItem(previous->getItem());
		}
		static_cast<LocalBackpackItem*>(getChild(insertAt))->setItem(item);
		lastRemovedIndex = -1;
	}

	// Hooks up the local player, backpack or item when a child is added.
	void LocalBackpack::onEvent(const Instance* source, ChildAdded event)
	{
		if (Network::Player* player = dynamic_cast<Network::Player*>(event.child.get()))
		{
			if (player == Network::Players::findLocalPlayer(this))
				onLocalPlayerAdded(player);
		}
		else if (Backpack* backpack = dynamic_cast<Backpack*>(event.child.get()))
		{
			onLocalBackpackAdded(backpack);
		}
		else if (BackpackItem* item = dynamic_cast<BackpackItem*>(event.child.get()))
		{
			insertBackpackItem(item);
		}
	}

	// Unhooks the player or backpack, or removes the item's slot.
	void LocalBackpack::onEvent(const Instance* source, ChildRemoved event)
	{
		if (Network::Player* player = dynamic_cast<Network::Player*>(event.child.get()))
		{
			if (player == localPlayer.get())
				clearLocalPlayer();
		}
		else if (dynamic_cast<Backpack*>(event.child.get()))
		{
			clearLocalBackpack();
		}
		else if (BackpackItem* item = dynamic_cast<BackpackItem*>(event.child.get()))
		{
			removeBackpackItem(item);
		}
	}

	void LocalBackpack::onEvent(const Instance* source, DescendantAdded event)
	{
		if (BackpackItem* item = dynamic_cast<BackpackItem*>(event.instance.get()))
			insertBackpackItem(item);
	}

	void LocalBackpack::onEvent(const Instance* source, DescendantRemoving event)
	{
		if (BackpackItem* item = dynamic_cast<BackpackItem*>(event.instance.get()))
			removeBackpackItem(item);
	}

	void LocalBackpack::onEvent(const Network::Player* source, Network::CharacterAdded event)
	{
		onLocalCharacterAdded(event.character.get());
	}

	void LocalBackpack::onEvent(const Network::Player* source, Network::CharacterRemoving event)
	{
		if (localCharacter)
			clearLocalCharacter();
	}
}

#include "v8datamodel/PartInstance.h"
#include "v8datamodel/GeometryService.h"
#include "humanoid/HumanoidStates.h"
#include "v8world/ContactManager.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/BodyMovers.h"
#include "Network/Replicator.h"
#include "v8tree/InstanceAncestry.h"
// The state factories construct every leaf state (constructors are out of line in their own units).

namespace RBX
{
	namespace HUMAN
	{
		HumanoidState::HumanoidState(Humanoid* humanoid)
		    : humanoid(humanoid), value0c(0.0f), flag10(false), flag11(false), speed38(0.0f), speed3c(0.0f)
		{
			humanoid->setJump(false);
			humanoid->setStrafe(false);
			setLimbFlag(false);
		}

		HumanoidState::~HumanoidState()
		{
			setLimbFlag(false);
		}

		Humanoid* HumanoidState::getHumanoid() const
		{
			return humanoid;
		}

		Primitive* HumanoidState::getFloorPrimitive() const
		{
			PartInstance* part = floorPart.get();
			return part ? part->getPrimitive() : NULL;
		}

		bool HumanoidState::speedSettled() const
		{
			return (speed38 < speed3c * 0.5f) || (speed38 > speed3c * 2.0f);
		}

		// Returns the walk velocity from the humanoid's walk direction, remembering the previous speed.
		G3D::Vector3 HumanoidState::computeWalkVelocity()
		{
			G3D::Vector3 velocity = humanoid->updateWalkDirection() * 16.0f;
			speed3c = speed38;
			speed38 = velocity.length();
			return velocity;
		}

		// Primitive::setCanSleep stores the inverted flag.
		void HumanoidState::setLegsFlag(bool value)
		{
			if (humanoid->getLeftLegPrimitive())
			{
				Humanoid* owner = humanoid;
				bool disabled = !value;
				owner->getLeftLegPrimitive()->setCanSleep(disabled);
			}
			if (humanoid->getRightLegPrimitive())
			{
				Humanoid* owner = humanoid;
				bool disabled = !value;
				owner->getRightLegPrimitive()->setCanSleep(disabled);
			}
		}

		// Primitive::setCanSleep stores the inverted flag.
		void HumanoidState::setArmsFlag(bool value)
		{
			if (humanoid->getLeftArmPrimitive())
			{
				Humanoid* owner = humanoid;
				bool disabled = !value;
				owner->getLeftArmPrimitive()->setCanSleep(disabled);
			}
			if (humanoid->getRightArmPrimitive())
			{
				Humanoid* owner = humanoid;
				bool disabled = !value;
				owner->getRightArmPrimitive()->setCanSleep(disabled);
			}
		}

		// Primitive::setCanSleep stores the inverted flag.
		void HumanoidState::setTorsoHeadFlag(bool value)
		{
			if (humanoid->getTorsoPrimitive())
			{
				Humanoid* owner = humanoid;
				bool disabled = !value;
				owner->getTorsoPrimitive()->setCanSleep(disabled);
			}
			if (humanoid->getHeadPrimitive())
			{
				Humanoid* owner = humanoid;
				bool disabled = !value;
				owner->getHeadPrimitive()->setCanSleep(disabled);
			}
		}

		// Casts a ray into the world and returns the part it hits, if any.
		boost::shared_ptr<PartInstance> HumanoidState::floorPartFromRay(const G3D::Ray& ray, float maxDistance)
		{
			float distance;
			Primitive* hit = humanoid->getWorld()->getContactManager().getHitLegacy(
			    ray, NULL, this, floorTouchInWorld, distance, maxDistance);
			boost::shared_ptr<PartInstance> result;
			if (hit)
				result = shared_from(PartInstance::fromPrimitive(hit));
			return result;
		}

		// Returns true if the torso or head is intersecting anything outside the character.
		bool HumanoidState::onFloorStep()
		{
			if (World* world = humanoid->getWorld())
			{
				std::vector<Primitive*> primitives;
				humanoid->getPrimitives(primitives);
				std::set<Primitive*> ignore(primitives.begin(), primitives.end());
				if (humanoid->getTorsoPrimitive() &&
				    world->getContactManager().intersectingOthers(humanoid->getTorsoPrimitive(), ignore, 0.0f))
					return true;
				if (humanoid->getHeadPrimitive() &&
				    world->getContactManager().intersectingOthers(humanoid->getHeadPrimitive(), ignore, 0.0f))
					return true;
			}
			return false;
		}

		// Updates limb flags, finds the floor and its motion, and checks for climbables before a step.
		void HumanoidState::preStep(float dt)
		{
			PartInstance* oldFloor = floorPart.get();
			floorFound = false;
			floorPart.reset();
			floorTouchInWorld = G3D::Vector3::inf();
			value0c -= dt;

			setArmsFlag(query3());
			setLegsFlag(query4());
			setTorsoHeadFlag(query5());

			if (transitionTable[getStateType()][10] != 13 || transitionTable[getStateType()][11] != 13)
			{
				findFloor();
				if (floorPart)
				{
					Primitive* floor = getFloorPrimitive();
					humanoid->getWorld()->ticklePrimitive(floor, 0);
					if (oldFloor == floorPart.get())
					{
						previous = current;
						current = getFloorPrimitive()->getCoordinateFrame();
					}
					else
					{
						previous = getFloorPrimitive()->getCoordinateFrame();
						current = getFloorPrimitive()->getCoordinateFrame();
					}
				}
			}

			if (transitionTable[getStateType()][8] != 13 || transitionTable[getStateType()][9] != 13)
				floorFound = findClimbable(NULL);
		}

		// Creates the humanoid state object that matches the given state type.
		HumanoidState* HumanoidState::create(int stateType, Humanoid* humanoid)
		{
			switch (stateType)
			{
				case 0:
					return new FallingDown(humanoid);
				case 1:
					return new GettingUp(humanoid);
				case 2:
					return new Jumping(humanoid);
				case 3:
					return new Freefall(humanoid);
				case 4:
					return new Flying(humanoid);
				case 5:
					return new Landed(humanoid);
				case 6:
					return new Running(humanoid);
				case 7:
					return new RunningNoPhysics(humanoid);
				case 8:
					return new StrafingNoPhysics(humanoid);
				case 9:
					return new Climbing(humanoid);
				case 10:
					return new Seated(humanoid);
				case 11:
					return new Dead(humanoid);
				default:
					return new Running(humanoid);
			}
		}

		HumanoidState* HumanoidState::createDefault(Humanoid* humanoid)
		{
			return new Running(humanoid);
		}

		// True when the torso has tilted far from upright.
		bool HumanoidState::tipped() const
		{
			if (getRatio() < 0.85f)
				return true;
			return false;
		}

		// True when the torso is close to upright.
		bool HumanoidState::upright() const
		{
			if (getRatio() > 0.9f)
				return true;
			return false;
		}
	}
}

bool RBX::HUMAN::HumanoidState::hasCharacterPart() const
{
	return RBX::Humanoid::getCharacterFromHumanoid(humanoid)->findFirstDescendantOfType<RBX::BodyMover>() != NULL;
}

namespace RBX
{
	namespace HUMAN
	{
		// Walks the transition table, switching to each new state whose event condition holds.
		void HumanoidState::transition(std::auto_ptr<HumanoidState>& state, float dt)
		{
			int current = state->getStateType();
			for (int i = 0; i < 17; ++i)
			{
				int next;
				if (GameSettings::singleton().funnyPhysics)
					next = 7;
				else
				{
					next = transitionTable[current][i];
					if (next == 13)
						continue;
				}
				if (next != current && state->canTransition(i))
				{
					Humanoid* owner = state->humanoid;
					state.reset();
					HumanoidState* created = create(next, owner);
					state.reset(created);
					created->preStep(dt);
					return;
				}
			}
		}

		// Runs one tick: pre-step, state transitions, then the current state's step.
		void HumanoidState::stepState(std::auto_ptr<HumanoidState>& state, float dt, Controller* controller)
		{
			state->preStep(dt);
			transition(state, dt);
			state->onStep(dt, controller);
		}

		// Returns the floor part's velocity at the contact point, scaled by world throttle.
		Velocity HumanoidState::getFloorVelocity(float dt)
		{
			PartInstance* part = floorPart.get();
			Primitive* prim = part ? part->getPrimitive() : NULL;
			if (prim)
			{
				World* world = humanoid->getWorld();
				Velocity v = prim->getBody()->getPV().velocityAtPoint(floorTouchInWorld);
				float t = world->getThrottlePercentage();
				v.linear *= t;
				v.rotational *= t;
				return v;
			}
			return Velocity::zero();
		}

		// Sets the throttle flag on the bodies of the head, torso and limbs.
		void HumanoidState::setLimbFlag(bool value)
		{
			if (!humanoid)
				return;
			if (humanoid->getHead())
				humanoid->getHead()->getPrimitive()->getBody()->setCanThrottle(value);
			if (humanoid->getTorso())
				humanoid->getTorso()->getPrimitive()->getBody()->setCanThrottle(value);
			if (humanoid->getRightArm())
				humanoid->getRightArm()->getPrimitive()->getBody()->setCanThrottle(value);
			if (humanoid->getLeftArm())
				humanoid->getLeftArm()->getPrimitive()->getBody()->setCanThrottle(value);
			if (humanoid->getRightLeg())
				humanoid->getRightLeg()->getPrimitive()->getBody()->setCanThrottle(value);
			if (humanoid->getLeftLeg())
				humanoid->getLeftLeg()->getPrimitive()->getBody()->setCanThrottle(value);
		}

		// Up component of the torso's vertical axis: 1 when standing straight.
		float HumanoidState::getRatio() const
		{
			if (Body* torso = humanoid->getTorsoBody())
				return torso->getCoordinateFrame().vectorToObjectSpace(G3D::Vector3::unitY()).y;
			return 1.0f;
		}

		// Ray-test filter that skips dragged, sleep-capable and own-assembly primitives.
		HitTestFilter::Result HumanoidState::filterResult(const Primitive* testMe) const
		{
			const Primitive* torso = humanoid->getTorsoPrimitive();
			HitTestFilter::Result result = HitTestFilter::INCLUDE_PRIM;
			if (testMe->getDragging() || testMe->getCanSleep() ||
			    (torso && torso->getAssembly() == testMe->getAssembly()))
				result = HitTestFilter::IGNORE_PRIM;
			return result;
		}

		// Returns the height the torso should sit at above the floor, given torso and leg sizes.
		float HumanoidState::getDesiredAltitude()
		{
			float altitude = floorTouchInWorld.y;
			if (humanoid->getTorsoPrimitive())
				altitude += humanoid->getTorsoPrimitive()->getGeometry()->getGridSize().y * 0.5f;
			if (humanoid->getLeftLegPrimitive())
				return humanoid->getLeftLegPrimitive()->getGridSize().y + altitude;
			if (humanoid->getRightLegPrimitive())
				return humanoid->getRightLegPrimitive()->getGridSize().y + altitude;
			return altitude;
		}

		// Checks for touching parts in a box just in front of the torso that could be climbed.
		bool HumanoidState::climbableInFront(Adorn* adorn)
		{
			const G3D::CoordinateFrame& torso = humanoid->getTorsoBody()->getCoordinateFrame();
			GeometryService* geometryService = ServiceProvider::create<GeometryService>(humanoid);
			G3D::Vector3 center = torso.translation + torso.lookVector() * 2.0f * 0.5f;
			Extents extents(center - G3D::Vector3(1.0f, 2.7f, 1.0f), center + G3D::Vector3(1.0f, 0.0f, 1.0f));
			array14.fastClear();
			geometryService->getPartsTouchingExtents(extents, NULL, array14);

			Instance* character = humanoid->getParent();
			int count = array14.size();
			for (int i = 0; i < count; ++i)
			{
				PartInstance* part = array14[i];
				if (!part->isDescendentOf(character))
				{
					if (adorn)
						Draw::selectionBox(part->getPart(), adorn, G3D::Color4(G3D::Color3::red()));
					return true;
				}
			}
			if (adorn)
			{
				adorn->setObjectToWorldMatrix(G3D::CoordinateFrame());
				adorn->box(
				    G3D::AABox(extents.min(), extents.max()), G3D::Color4(1.0f, 0.2f, 0.2f, 0.5f), G3D::Color4::zero());
			}
			return false;
		}

		// Casts rays below the torso to find the floor part and contact point.
		void HumanoidState::findFloor()
		{
			if (!humanoid->getTorsoBody())
				return;
			const G3D::CoordinateFrame& torsoFrame = humanoid->getTorsoPrimitive()->getCoordinateFrame();
			G3D::Vector3 halfSize = humanoid->getTorsoPrimitive()->getGridSize() * 0.5f;
			float maxDistance = 1.0f;
			float legFactor = floorPart ? 1.5f : 1.1f;
			if (humanoid->getLeftLegPrimitive())
				maxDistance = humanoid->getLeftLegPrimitive()->getGridSize().y * legFactor + 1.0f;
			else if (humanoid->getRightLegPrimitive())
				maxDistance = humanoid->getRightLegPrimitive()->getGridSize().y * legFactor + 1.0f;

			G3D::Vector3 bottom = torsoFrame.pointToWorldSpace(G3D::Vector3(0.0f, -halfSize.y, 0.0f));
			G3D::Ray ray = G3D::Ray::fromOriginAndDirection(bottom, -G3D::Vector3::unitY());
			if (floorPart = floorPartFromRay(ray, maxDistance))
				return;

			for (int x = -1; x <= 1; x += 2)
			{
				for (int z = -1; z <= 1; z += 2)
				{
					bottom = torsoFrame.pointToWorldSpace(G3D::Vector3(x * halfSize.x, -halfSize.y, z * halfSize.z));
					ray = G3D::Ray::fromOriginAndDirection(bottom, -G3D::Vector3::unitY());
					if (floorPart = floorPartFromRay(ray, maxDistance))
						return;
				}
			}
		}

		// Casts rays up the front of the torso to decide whether there is a ladder-like surface.
		bool HumanoidState::findClimbable(Adorn* adorn)
		{
			Body* torsoBody = humanoid->getTorsoBody();
			if (!torsoBody || !climbableInFront(adorn))
				return false;

			const G3D::CoordinateFrame& torsoFrame = torsoBody->getCoordinateFrame();
			G3D::Vector3 look = torsoFrame.lookVector();
			GeometryService* geometryService = ServiceProvider::create<GeometryService>(humanoid);
			float bottom = 0.0f;
			float span = 0.0f;
			bool first = true;
			bool inSpan = false;
			G3D::Color3 color = G3D::Color3::orange();
			G3D::Vector3 direction = look * 2.0f;
			for (int i = 1; i < 18; ++i)
			{
				float height = i / 7.0f;
				G3D::Vector3 offset(0.0f, height - 2.7f, 0.0f);
				G3D::Ray ray;
				G3D::Vector3 origin = torsoFrame.translation + offset;
				ray.origin = origin;
				ray.direction = direction;
				G3D::Vector3 hit = geometryService->getHitLocationFilterStairs(humanoid->getParent(), ray);
				if ((hit - origin).length() < 0.7f)
				{
					if (first)
					{
						first = false;
						bottom = height;
						inSpan = true;
						color = G3D::Color3::green();
					}
				}
				else if (inSpan)
				{
					inSpan = false;
					span = height - bottom;
					color = G3D::Color3::red();
				}
				if (adorn)
				{
					G3D::CoordinateFrame frame(G3D::Matrix3::identity(), torsoFrame.translation);
					adorn->setObjectToWorldMatrix(frame);
					G3D::Ray drawRay = G3D::Ray::fromOriginAndDirection(origin - torsoFrame.translation, hit - origin);
					adorn->ray(drawRay, G3D::Color4(color, 1.0f), 1.0f);
				}
			}

			if (bottom < 2.45f && span > 0.0f && span < 2.45f)
			{
				if (adorn)
					DrawAdorn::cylinder(adorn,
					    G3D::CoordinateFrame(torsoFrame.translation + G3D::Vector3(0.0f, 5.0f, 0.0f)), 1, 0.2f, 1.0f,
					    G3D::Color3::purple());
				return true;
			}
			return false;
		}

		// Debug drawing of the floor part, contact point and climb tests.
		void HumanoidState::render3dAdorn(Adorn* adorn)
		{
			if (flag10 && Network::Players::backendProcessing(humanoid, true))
			{
				findClimbable(adorn);
				if (floorPart)
				{
					Draw::selectionBox(floorPart->getPart(), adorn, G3D::Color4(G3D::Color3::white(), 1.0f));
					DrawAdorn::cylinder(
					    adorn, G3D::CoordinateFrame(floorTouchInWorld), 1, 0.2f, 1.0f, G3D::Color3::white());
				}

				if (humanoid->getHead())
				{
					adorn->drawFont2D(getName().toString(), G3D::Vector2(100.0f, 100.0f), 48.0f,
					    G3D::Color4(G3D::Color3::white(), 1.0f), G3D::Color4(G3D::Color3::black(), 1.0f),
					    Adorn::XALIGN_LEFT, Adorn::YALIGN_BOTTOM, Adorn::PROPORTIONAL_SPACING);
				}
			}
		}

		// Evaluates whether the condition for a given transition event is currently true.
		bool HumanoidState::canTransition(int event)
		{
			switch (event)
			{
				case 0:
					return humanoid->imDead;
				case 1:
					return humanoid->getJump();
				case 4:
					return humanoid->getSit();
				case 5:
					return !humanoid->getSit();
				case 6:
					return tipped();
				case 7:
					return upright();
				case 8:
					return floorFound;
				case 9:
					return !floorFound;
				case 2:
					return humanoid->getStrafe();
				case 3:
					return !humanoid->getStrafe();
				case 11:
					return floorPart.get() != NULL;
				case 10:
					return floorPart.get() == NULL;
				case 12:
					return onFloorStep();
				case 13:
					return !onFloorStep();
				case 15:
					return value0c <= 0.0f;
				case 14:
					return flag11;
				case 16:
					return hasCharacterPart();
				default:
					return false;
			}
		}
	}
}
