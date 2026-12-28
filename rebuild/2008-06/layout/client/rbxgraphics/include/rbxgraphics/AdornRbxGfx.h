// AdornRbxGfx.h
// Declares AdornRbxGfx.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <string>
#include <vector>
#include <map>
#include "RbxGraphics/Adorn.h"
#include <OgreMaterial.h>
#include <OgreMesh.h>

struct NativeAdornRbxGfxLayout;

namespace Ogre
{
	class SceneNode;
	class VisualEngine;     // exe-local (RTTI .?AVVisualEngine@Ogre@@, size 0x808); not declared natively yet
	class RbxSceneNode;     // exe-local SceneNode subclass (0x248)
	class RbxEntity;        // exe-local Entity subclass (0x2bc)
	class RbxSubEntity;     // exe-local SubEntity subclass (0x15c)
}

namespace RBX
{
	class AdornRbxGfx : public Adorn
	{
		friend struct ::NativeAdornRbxGfxLayout;

	private:
		Ogre::VisualEngine* visualEngine;                                   // +0x04
		std::string texture2d;                                              // +0x08
		Ogre::MaterialPtr textureMaterial;                                  // +0x24
		Ogre::SceneNode* rootNode;                                          // +0x30
		Ogre::RbxSceneNode* renderNode;                                     // +0x34
		Ogre::MaterialPtr solidMaterial;                                    // +0x38
		int particleCount;                                                  // +0x44
		std::vector<Ogre::RbxSubEntity*> freeSubEntities;                   // +0x48
		std::vector<Ogre::RbxSubEntity*> usedSubEntities;                   // +0x60
		std::map<std::string, Ogre::MeshPtr> meshes;                        // +0x78
		Ogre::RbxEntity* entity;                                            // +0x98
		Ogre::SceneNode* explosionRoot;                                     // +0x9c
		std::vector<Ogre::SceneNode*> explosionNodes;                       // +0xa0
		std::map<std::string, Ogre::SceneNode*> explosions;                 // +0xb8
		Ogre::SceneNode* sparkleRoot;                                       // +0xd8
		std::vector<Ogre::SceneNode*> sparkleNodes;                         // +0xdc
		std::map<std::string, Ogre::SceneNode*> sparkles;                   // +0xf4
		G3D::CoordinateFrame objectToWorld;                                 // +0x114 (size 0x144)

		void getObjectToWorld(Ogre::Matrix4& transform, const Ogre::Vector3& offset, const Ogre::Vector3& scale,
		                      const Ogre::Quaternion& rotation);                                  // 0066faf0
		void getObjectToWorld(Ogre::Matrix4& transform);                                          // 0066fba0
		std::string uniqueName();                                                                 // 0066fc00
		// INFERRED: name and the int's meaning (registry placeholder func_00670400). thiscall, ret 8; callers
		// cylinderAlongX 006726a0, sphere 00672ba0, quad 00672f50, ray 006735a0: material "adrnClr%.3f..%d" into +0x24.
		void setColorMaterial(const G3D::Color4& color, int variant);                             // 00670400
		// INFERRED: 00671b60 registers a cached mesh in meshes (+0x78) and per-submesh bounds on renderNode. Name is a naming choice.
		void registerMesh(const std::string& name, const Ogre::MeshPtr& mesh);
		// 00671d60: pops +0x48 (back / pop_back) or news a RbxSubEntity(entity +0x98), pushes it on +0x60, returns it.
		Ogre::RbxSubEntity* allocateSubEntity();                                                  // 00671d60
		// 00671f00 (ret 0xc, called by the 3D primitives): one sub-entity per Mesh::getSubMesh, transform copied to
		// the sub-entity's Matrix4 +0xf0, RbxSubEntity::setMaterial 006850a0, RbxEntity 0067da50.
		void addMesh(const Ogre::MeshPtr& mesh, const Ogre::Matrix4& transform,
		             const Ogre::MaterialPtr& material);                                          // 00671f00
		void releaseSubEntities();                                                                // 00671e20
		// 006712e0 (thiscall, ret 0x20 = hidden MeshPtr result + std::string by value; callers box 00671fd0, sphere
		// 00672ba0, ray 006735a0): meshes (+0x78) lookup by name, a MeshPtr copy of the hit or a null MeshPtr.
		// INFERRED: the name (registry placeholder func_006712e0). Body: native-classes/AdornRbxGfxMeshLookup.cpp.
		Ogre::MeshPtr getMesh(std::string name);                                                  // 006712e0

	public:
		int getParticleCount() const { return particleCount; } // INFERRED name: read by CRobloxWnd::getMetric (0045df10)
		AdornRbxGfx(Ogre::VisualEngine* visualEngine);                      // 00674210
		virtual ~AdornRbxGfx();                                             // slot 0  00673a90 / ??_G 006741f0

		virtual TextureProxyBaseRef createTextureProxy(const std::string& filename);          // slot 1  00670380
		virtual void prepareRenderPass();                                                     // slot 2  00670d50
		virtual void finishRenderPass();                                                      // slot 3  00671f90
		virtual G3D::Rect2D getViewport() const;                                              // slot 4  00670020
		virtual int getWidth() const;                                                         // slot 5  0066f900
		virtual int getHeight() const;                                                        // slot 6  0066f910
		virtual void setTexture(int id, TextureProxyBaseRef _texture);                        // slot 7  006700e0
		virtual G3D::Rect2D getTextureSize(TextureProxyBaseRef _texture) const;               // slot 8  00670210
		virtual void line2d(const G3D::Vector2& p0, const G3D::Vector2& p1, const G3D::Color4& color) const;   // 9
		virtual void outlineRect2d(const G3D::Rect2D& rect, float thick, const G3D::Color4& color) const;      // 10
		virtual void rect2d(const G3D::Rect2D& rect, const G3D::Color4& color) const;                          // 11
		virtual G3D::Vector2 get2DStringBounds(const std::string& s, double size, Spacing spacing) const;      // 12
		virtual G3D::Vector2 drawFont2D(const std::string& s, const G3D::Vector2& pos2d, double size,
		                                const G3D::Color4& color, const G3D::Color4& outline, XAlign xalign,
		                                YAlign yalign, Spacing spacing) const;                                 // 13
		virtual void setObjectToWorldMatrix(const G3D::CoordinateFrame& c);                   // slot 14 0066fac0
		virtual void setColor(const G3D::Color4& color);                                      // slot 15 (empty)
		virtual void box(const G3D::AABox& box, const G3D::Color4& solidColor, const G3D::Color4& wireColor);  // 16
		virtual void sphere(const G3D::Sphere& sphere, const G3D::Color4& solidColor,
		                    const G3D::Color4& wireColor);                                    // slot 17 00672ba0
		virtual void explosion(const G3D::Sphere& sph, const G3D::Color4& solidColor,
		                       const G3D::Color4& wireColor);                                 // slot 18 00675360
		virtual void sparkle();                                                               // slot 19 00674790
		virtual void cylinderAlongX(float radius, float length, const G3D::Color4& solidColor,
		                            const G3D::Color4& wireColor);                            // slot 20 006726a0
		virtual void ray(const G3D::Ray& ray, const G3D::Color4& color, float scale);         // slot 21 006735a0
		virtual void lineSegment(const G3D::LineSegment& lineSegment, const G3D::Color4& color,
		                         float scale);                                                // slot 22 (empty)
		virtual void axes(const G3D::Color4& xColor, const G3D::Color4& yColor, const G3D::Color4& zColor,
		                  float scale);                                                       // slot 23 (empty)
		virtual void quad(const G3D::Vector3& v0, const G3D::Vector3& v1, const G3D::Vector3& v2,
		                  const G3D::Vector3& v3, const G3D::Color4& color);                  // slot 24 00672f50
	};
}
