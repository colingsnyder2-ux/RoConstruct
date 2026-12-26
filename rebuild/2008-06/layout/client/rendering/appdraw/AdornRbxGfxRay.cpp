// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast (bare cl, no forced includes)
#include "RbxGraphics/Adorn2008.h"
#include <OgreSceneManager.h>
#include <OgreManualObject.h>
#include <OgreStringConverter.h>
#include "OgreRbx/VRbxFont2008.h"
#include "OgreRbx/RbxEntity2008.h"

namespace Ogre
{
	class AdornQuadric
	{
	public:
		int normals;
		bool textureCoords;
		int orientation;
		int drawStyle;
		ColourValue colour;
		Vector3 offset;
		AdornQuadric();
		ManualObject* sphere(SceneManager*, const String&, ManualObject*, float, int, int);
		void setOffset(const Vector3&);
		ManualObject* cylinder(SceneManager*, const String&, ManualObject*, float, float, float, int, int);
		ManualObject* disk(SceneManager*, const String&, ManualObject*, float, float, int, int);
	};

	class VisualEngine;

	class RbxSceneNode : public SceneNode
	{
		typedef std::map<unsigned long, Matrix4*> TransformMap;
		mutable TransformMap transforms;

	public:
		RbxSceneNode(SceneManager*, const String&);
		virtual ~RbxSceneNode();
		virtual void setTransform(unsigned long, const Matrix4&);
		virtual const Matrix4& getTransform(unsigned long) const;
		virtual bool hasTransform(unsigned long) const;
		virtual void setSphere(unsigned long, const Sphere&);
		virtual const Sphere& getSphere(unsigned long) const;
	};
	class RbxEntityEntry;

	SharedPtr<RbxFont> loadRbxFont(const std::string&);
}

namespace RBX
{
	class AdornContextView
	{
	public:
		Ogre::SceneManager* sceneManager() { return *(Ogre::SceneManager**)((char*)this + 4); }

		Ogre::Camera* camera() { return *(Ogre::Camera**)((char*)this + 8); }

		void* renderContext() { return (char*)this + 0x18; }
	};

	extern Ogre::SharedPtr<Ogre::RbxFont> nativeAdornFont;
	extern int nativeAdornCount;
	std::string nativeResolveFile(const char*);

	class AdornRbxGfx : public Adorn
	{
	public:
		AdornContextView* engine;
		std::string label;
		Ogre::MaterialPtr textureMaterial;
		Ogre::SceneNode* root;
		Ogre::RbxSceneNode* renderNode;
		Ogre::MaterialPtr solidMaterial;
		int particleCount;
		std::vector<Ogre::RbxSubEntity*> freeSubEntities;
		std::vector<Ogre::RbxSubEntity*> activeSubEntities;
		typedef std::map<std::string, Ogre::MeshPtr> MeshCache;
		MeshCache meshes;
		Ogre::RbxEntity* entity;
		Ogre::SceneNode* explosionRoot;
		std::vector<Ogre::SceneNode*> explosionNodes;
		typedef std::map<std::string, Ogre::SceneNode*> NodeCache;
		NodeCache explosions;
		Ogre::SceneNode* sparkleRoot;
		std::vector<Ogre::SceneNode*> sparkleNodes;
		NodeCache sparkles;
		G3D::CoordinateFrame coordinateFrame;
		AdornRbxGfx(AdornContextView*);
		virtual ~AdornRbxGfx();
		virtual G3D::ReferenceCountedPointer<TextureProxyBase> createTextureProxy(const std::string& filename);
		virtual void prepareRenderPass();
		virtual void finishRenderPass();
		virtual G3D::Rect2D getViewport() const;
		virtual int getWidth() const;
		virtual int getHeight() const;
		virtual void setTexture(int id, G3D::ReferenceCountedPointer<TextureProxyBase> _texture);
		virtual G3D::Rect2D getTextureSize(G3D::ReferenceCountedPointer<TextureProxyBase> _texture) const;
		virtual void line2d(const G3D::Vector2& p0, const G3D::Vector2& p1, const G3D::Color4& color) const;
		virtual void outlineRect2d(const G3D::Rect2D& rect, float thick, const G3D::Color4& color) const;
		virtual void rect2d(const G3D::Rect2D& rect, const G3D::Color4& color) const;
		virtual G3D::Vector2 get2DStringBounds(const std::string& s, double size, Spacing spacing) const;
		virtual G3D::Vector2 drawFont2D(const std::string& s, const G3D::Vector2& pos2d, double size,
		    const G3D::Color4& color, const G3D::Color4& outline, XAlign xalign, YAlign yalign, Spacing spacing) const;
		virtual void setObjectToWorldMatrix(const G3D::CoordinateFrame& c);
		virtual void setColor(const G3D::Color4& color);
		virtual void box(const G3D::AABox& box, const G3D::Color4& solidColor, const G3D::Color4& wireColor);
		virtual void sphere(const G3D::Sphere& sphere, const G3D::Color4& solidColor, const G3D::Color4& wireColor);
		virtual void explosion(const G3D::Sphere& sph, const G3D::Color4& solidColor, const G3D::Color4& wireColor);
		virtual void sparkle();
		virtual void cylinderAlongX(
		    float radius, float length, const G3D::Color4& solidColor, const G3D::Color4& wireColor);
		virtual void ray(const G3D::Ray& ray, const G3D::Color4& color, float scale);
		virtual void lineSegment(const G3D::LineSegment& lineSegment, const G3D::Color4& color, float scale);
		virtual void axes(const G3D::Color4& xColor, const G3D::Color4& yColor, const G3D::Color4& zColor, float scale);
		virtual void quad(const G3D::Vector3& v0, const G3D::Vector3& v1, const G3D::Vector3& v2,
		    const G3D::Vector3& v3, const G3D::Color4& color);
		Ogre::MeshPtr findMesh(std::string);
		__declspec(noalias) void localMatrix(Ogre::Matrix4&, const Ogre::Vector3&, const Ogre::Vector3&, const Ogre::Quaternion&);
		std::string uniqueName();
		void updateColor(const G3D::Color4&, bool);
		__declspec(noinline) void updateColor(const G3D::Color4&, int);
		void worldMatrix(Ogre::Matrix4&);
		void drawMesh(const Ogre::MeshPtr&, const Ogre::Matrix4&, const Ogre::MaterialPtr&);

		Ogre::SceneManager* sceneManager() { return engine->sceneManager(); }
	};

	typedef char NativeAdornSize[sizeof(AdornRbxGfx) == 0x144 ? 1 : -1];
	typedef char NativeEntitySize[sizeof(Ogre::RbxEntity) == 0x2bc ? 1 : -1];
	typedef char NativeSceneNodeSize[sizeof(Ogre::RbxSceneNode) == 0x248 ? 1 : -1];

	void AdornRbxGfx::ray(const G3D::Ray& value, const G3D::Color4& color, float)
	{
		updateColor(color, false);
		Ogre::AdornQuadric unusedQuadric;
		std::string key("ray0001");
		Ogre::MeshPtr mesh = findMesh(key);
		if (mesh.isNull())
		{
			Ogre::AdornQuadric quadric;
			Ogre::ManualObject* object = quadric.cylinder(sceneManager(), uniqueName(), 0, 0.05f, 0.05f, 1, 12, 1);
			quadric.setOffset(Ogre::Vector3(0, 0, 1));
			quadric.cylinder(sceneManager(), uniqueName(), object, 0.15f, 0, 0.3f, 12, 1);
			quadric.orientation = 1;
			quadric.disk(sceneManager(), uniqueName(), object, 0, 0.15f, 12, 1);
			quadric.setOffset(Ogre::Vector3(0, 0, 0));
			quadric.disk(sceneManager(), uniqueName(), object, 0, 0.05f, 12, 1);
			for (int i = 0; i < 4; ++i)
				object->setMaterialName(i, textureMaterial->getName());
			mesh = object->convertToMesh(
			    sceneManager()->getName() + "amsh" + Ogre::StringConverter::toString(meshes.size()),
			    Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
			meshes[key] = mesh;
			Ogre::Mesh* rawMesh = mesh.getPointer();
			float radius = rawMesh->getBoundingSphereRadius();
			Ogre::Sphere parameter(rawMesh->getBounds().getCenter(), radius);
			for (int i = 0; i < mesh->getNumSubMeshes(); ++i)
			{
				renderNode->setSphere(reinterpret_cast<unsigned long>(mesh->getSubMesh((unsigned short)i)), parameter);
			}
		}
		float length = std::sqrt(value.direction.x * value.direction.x + value.direction.y * value.direction.y +
		                         value.direction.z * value.direction.z) *
		               0.7692307829856873f;
		Ogre::Quaternion rotation = Ogre::Vector3(0, 0, 1).getRotationTo(
		    Ogre::Vector3(value.direction.x, value.direction.y, value.direction.z), Ogre::Vector3::ZERO);
		Ogre::Matrix4 world;
		localMatrix(world, Ogre::Vector3(value.origin.x, value.origin.y, value.origin.z),
		    Ogre::Vector3(length * 0.5f, length * 0.5f, length), rotation);
		drawMesh(mesh, world, textureMaterial);
	}
}

// ---- merged from AdornRbxGfxSphere.cpp ----
namespace RBX {
class AdornMeshCache
	{
	public:
		Ogre::MeshPtr& operator[](const std::string&);
	};

	static inline Ogre::ManualObject* emitUnitSphere(
	    Ogre::SceneManager* scene, const std::string& name, Ogre::AdornQuadric& quadric)
	{
		return quadric.sphere(scene, name, 0, 1, 17, 17);
	}

	void AdornRbxGfx::sphere(const G3D::Sphere& value, const G3D::Color4& color, const G3D::Color4&)
	{
		Ogre::AdornQuadric quadric;
		int section = 0;
		updateColor(G3D::Color4(color.r * 0.8f, color.g * 0.8f, color.b * 0.8f, color.a * 0.8f), 0);
		std::string key("sph0001");
		Ogre::MeshPtr mesh = findMesh(key);
		if (mesh.isNull())
		{
			Ogre::ManualObject* object = emitUnitSphere(
			    (*(Ogre::SceneManager**)((char*)(*(void**)((char*)this + 4)) + 4)), "sph" + uniqueName(), quadric);
			for (; section < (int)object->getNumSections(); ++section)
				object->setMaterialName(section, (*(Ogre::MaterialPtr*)((char*)this + 0x24))->getName());
			const unsigned int meshCounter = *(unsigned int*)((char*)this + 0x94);
			mesh = object->convertToMesh((*(Ogre::SceneManager**)((char*)(*(void**)((char*)this + 4)) + 4))->getName() +
			                                 "smsh" + Ogre::StringConverter::toString(meshCounter),
			    Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
			(*(AdornMeshCache*)((char*)this + 0x78))[key] = mesh;
			Ogre::Mesh* sphereMesh = mesh.getPointer();
			float radius = sphereMesh->getBoundingSphereRadius();
			Ogre::Sphere parameter(sphereMesh->getBounds().getCenter(), radius);
			for (int i = 0; i < mesh->getNumSubMeshes(); ++i)
			{
				(*(Ogre::RbxSceneNode**)((char*)this + 0x34))
				    ->setSphere((unsigned long)mesh->getSubMesh((unsigned short)i), parameter);
			}
		}
		Ogre::Matrix4 world;
		localMatrix(world, Ogre::Vector3(value.center.x, value.center.y, value.center.z),
		    Ogre::Vector3(value.radius, value.radius, value.radius), Ogre::Quaternion(1, 0, 0, 0));
		drawMesh(mesh, world, *(Ogre::MaterialPtr*)((char*)this + 0x24));
	}
}

