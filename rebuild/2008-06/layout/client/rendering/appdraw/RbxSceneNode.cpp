// RbxSceneNode.cpp
// Ogre scene node that holds many transforms and bounding spheres for batched objects.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "OgreRbxNode/RbxSceneNode2008.h"
#include <OgreSceneManager.h>

namespace Ogre
{
	RbxSceneNode::SphereMap* RbxSceneNode::spheres;

	// Copies the local transform as the derived one and uses a huge bounding box.
	void RbxSceneNode::_update(bool updateChildren, bool parentHasChanged)
	{
		mDerivedOrientation = mOrientation;
		mDerivedPosition = mPosition;
		mDerivedScale = mScale;
		mWorldAABB.setExtents(-10000, -10000, -10000, 10000, 10000, 10000);
	}

	// Merges the bounds of attached objects and child nodes.
	void RbxSceneNode::_updateBounds(void)
	{
		mWorldAABB.setNull();
		ObjectMap::iterator i;
		for (i = mObjectsByName.begin(); i != mObjectsByName.end(); ++i)
			mWorldAABB.merge(i->second->getWorldBoundingBox(true));
		ChildNodeMap::iterator child;
		for (child = mChildren.begin(); child != mChildren.end(); ++child)
			mWorldAABB.merge(static_cast<SceneNode*>(child->second)->_getWorldAABB());
	}

	// Queues visible objects for rendering and visits child nodes.
	void RbxSceneNode::_findVisibleObjects(Camera* cam, RenderQueue* queue, VisibleObjectsBoundsInfo* visibleBounds,
	    bool includeChildren, bool displayNodes, bool onlyShadowCasters)
	{
		ObjectMap::iterator iobj;
		ObjectMap::iterator iobjend = mObjectsByName.end();
		for (iobj = mObjectsByName.begin(); iobj != iobjend; ++iobj)
		{
			iobj->second->_notifyCurrentCamera(cam);
			if (iobj->second->isVisible() && (!onlyShadowCasters || iobj->second->getCastShadows()))
			{
				iobj->second->_updateRenderQueue(queue);
				if (visibleBounds)
				{
					visibleBounds->merge(
					    iobj->second->getWorldBoundingBox(true), iobj->second->getWorldBoundingSphere(true), cam);
				}
			}
		}

		if (includeChildren)
		{
			ChildNodeMap::iterator child, childend;
			childend = mChildren.end();
			for (child = mChildren.begin(); child != childend; ++child)
			{
				SceneNode* sceneChild = static_cast<SceneNode*>(child->second);
				sceneChild->_findVisibleObjects(
				    cam, queue, visibleBounds, includeChildren, displayNodes, onlyShadowCasters);
			}
		}

		if (displayNodes)
			queue->addRenderable(this);

		if (mShowBoundingBox || (mCreator && mCreator->getShowBoundingBoxes()))
			_addBoundingBoxToQueue(queue);
	}

	// Stores the transform for a key.
	void RbxSceneNode::setTransform(unsigned int key, const Matrix4& transform)
	{
		TransformMap::iterator i = transforms.find(key);
		if (i == transforms.end())
		{
			std::pair<TransformMap::iterator, bool> result;
			result = transforms.insert(std::make_pair(key, new Matrix4));
			i = result.first;
		}
		*i->second = transform;
	}

	// Returns a keyed transform, or the node's own cached one.
	const Matrix4& RbxSceneNode::getTransform(unsigned long key) const
	{
		if (key)
		{
			TransformMap::const_iterator i = transforms.find(key);
			if (i == transforms.end())
				throw std::runtime_error("Transform map error");
			return *i->second;
		}
		if (mCachedTransformOutOfDate)
		{
			mCachedTransform.makeTransform(_getDerivedPosition(), _getDerivedScale(), _getDerivedOrientation());
			mCachedTransformOutOfDate = false;
		}
		return mCachedTransform;
	}

	bool RbxSceneNode::hasTransform(unsigned long key) const
	{
		TransformMap::const_iterator i = transforms.find(key);
		return i != transforms.end();
	}

	void RbxSceneNode::initializeSpheres()
	{
		if (!spheres)
			spheres = new SphereMap;
	}

	// Stores the bounding sphere for a submesh.
	void RbxSceneNode::setSphere(SubMesh* key, const Sphere& sphere)
	{
		initializeSpheres();
		SphereMap::iterator i = spheres->find(key);
		if (i == spheres->end())
		{
			std::pair<SphereMap::iterator, bool> result;
			result = spheres->insert(std::make_pair(key, Sphere()));
			i = result.first;
		}
		i->second = sphere;
	}

	// Returns the stored sphere for a key or throws.
	const Sphere& RbxSceneNode::getSphere(const void* key) const
	{
		SphereMap::const_iterator i = spheres->find(key);
		if (i == spheres->end())
			throw std::runtime_error("bsphere map error");
		return i->second;
	}

	bool RbxSceneNode::hasSphere(const void* key) const
	{
		SphereMap::const_iterator i = spheres->find(key);
		return i != spheres->end();
	}

	// Frees the stored transforms.
	RbxSceneNode::~RbxSceneNode()
	{
		for (TransformMap::iterator i = transforms.begin(); i != transforms.end(); ++i)
			delete i->second;
		transforms.clear();
	}

	// Removes the sphere stored under the key, returning whether one existed.
	// INFERRED: name and pointer type; original 00682150 erases from the sphere map.
	bool eraseSphere(const void* key)
	{
		if (!RbxSceneNode::spheres)
			return false;
		RbxSceneNode::SphereMap::iterator i = RbxSceneNode::spheres->find(key);
		if (i != RbxSceneNode::spheres->end())
		{
			RbxSceneNode::spheres->erase(i);
			return true;
		}
		return false;
	}
}
