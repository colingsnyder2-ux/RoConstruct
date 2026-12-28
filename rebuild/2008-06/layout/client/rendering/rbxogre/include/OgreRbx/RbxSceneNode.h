// RbxSceneNode.h
// Declares RbxSceneNode.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <map>
#include <OgreSceneNode.h>
#include <OgreMatrix4.h>
#include <OgreSphere.h>
#include <OgreSubMesh.h>

struct NativeOgreRbxNodeLayout;

namespace Ogre
{
	class RbxSceneNode : public SceneNode
	{
		friend struct ::NativeOgreRbxNodeLayout;
		friend bool eraseSphere(const void* key); // INFERRED: original 00682150 accesses spheres.
		friend class VisualEngine;   // its destructor 0067a130 reads the node's spheres

	public:
		typedef std::map<unsigned long, Matrix4*> TransformMap;
		typedef std::map<const void*, Sphere> SphereMap;

	protected:
		TransformMap transforms;                                            // +0x228 (size 0x248)

		static SphereMap* spheres;                                          // 0097dbc4
		static void initializeSpheres();                                    // 006822e0

	public:
		RbxSceneNode(SceneManager* creator, const String& name)
			: SceneNode(creator, name)
		{
		}                                                                   // 00674160
		virtual ~RbxSceneNode();                                            // slot 0  006821c0 / ??_G 006741d0

		virtual void _update(bool updateChildren, bool parentHasChanged);  // slot 64 00681190
		virtual void _updateBounds(void);                                   // slot 86 006817e0
		virtual void _findVisibleObjects(Camera* cam, RenderQueue* queue, VisibleObjectsBoundsInfo* visibleBounds,
		                                 bool includeChildren = true, bool displayNodes = false,
		                                 bool onlyShadowCasters = false);  // slot 87 00681560

		virtual void setTransform(unsigned int key, const Matrix4& transform);    // slot 110 00681f90
		virtual const Matrix4& getTransform(unsigned long key) const;             // slot 111 006818e0
		virtual bool hasTransform(unsigned long key) const;                       // slot 112 00681a00
		virtual void setSphere(SubMesh* key, const Sphere& sphere);               // slot 113 00682350
		virtual const Sphere& getSphere(const void* key) const;                   // slot 114 00682040
		virtual bool hasSphere(const void* key) const;                            // slot 115 00682100
	};
}
