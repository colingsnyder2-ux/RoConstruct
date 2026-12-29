// RbxSky.cpp
// Ogre sky: stars, sun, moon and background colour driven by time-of-day lighting.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "OgreRbx/RbxSky.h"
#include "OgreRbx/VisualEngine.h"
#include <OgreSceneManager.h>
#include <OgreBillboardSet.h>
#include <OgreBillboard.h>
#include <OgreManualObject.h>
#include <OgreMaterialManager.h>
#include <OgreTextureManager.h>
#include <OgreMeshManager.h>
#include <OgreSubMesh.h>
#include <OgreStringConverter.h>
#include <OgreViewport.h>
#include <G3D/BinaryInput.h>
#include <G3D/fileutils.h>
#include <GLG3D/LightingParameters.h>

namespace Ogre
{
	// Loads the sky textures and creates the sun, moon and star materials and geometry.
	RbxSky::RbxSky(SceneManager* sceneManager, const String& path, bool enabled)
	    : mSunRaysVisible(false),
	      mEnabled(enabled)
	{
		if (mEnabled)
		{
			mMoonTexture = TextureManager::getSingleton().load(path + "moon.jpg", "General");
			mSunTexture = TextureManager::getSingleton().load(path + "sun.jpg", "General");
			mSunRaysTexture = TextureManager::getSingleton().load(path + "sun-rays.jpg", "General");
			const String& prefix = sceneManager->getName();

			mSunMaterial = MaterialManager::getSingleton().create(prefix + "sunMatl", "General");
			mSunMaterial->setSceneBlending(SBF_ONE, SBF_ONE);
			TextureUnitState* texture = mSunMaterial->getTechnique(0)->getPass(0)->createTextureUnitState();
			texture->setColourOperationEx(LBX_MODULATE, LBS_TEXTURE, LBS_CURRENT);
			texture->setAlphaOperation(LBX_MODULATE, LBS_TEXTURE, LBS_CURRENT);
			texture->setTextureName(mSunTexture->getName());
			mSunMaterial->setDepthWriteEnabled(false);
			mSunMaterial->setLightingEnabled(false);
			mSunRaysMaterial = mSunMaterial->clone(prefix + "sunRaysMatl");
			mSunRaysMaterial->getTechnique(0)->getPass(0)->getTextureUnitState(0)->setTextureName(
			    mSunRaysTexture->getName());

			mMoonMaterial = MaterialManager::getSingleton().create(prefix + "moonMatl", "General");
			mMoonMaterial->setSceneBlending(SBF_SOURCE_ALPHA, SBF_ONE);
			texture = mMoonMaterial->getTechnique(0)->getPass(0)->createTextureUnitState();
			texture->setColourOperationEx(LBX_MODULATE, LBS_TEXTURE, LBS_CURRENT);
			texture->setAlphaOperation(LBX_MODULATE, LBS_TEXTURE, LBS_CURRENT);
			texture->setTextureName(mMoonTexture->getName());
			texture->setTextureName(mMoonTexture->getName());
			mMoonMaterial->setDepthWriteEnabled(false);
			mMoonMaterial->setLightingEnabled(false);

			mSun = sceneManager->createBillboardSet(prefix + "sun", 1);
			mSun->setDefaultDimensions(1000.0f, 1000.0f);
			mSun->createBillboard(Vector3::ZERO);
			mSun->createBillboard(Vector3::ZERO);
			mSun->createBillboard(Vector3::ZERO);
			mSun->setMaterialName(prefix + "sunMatl");
			mSunRays = sceneManager->createBillboardSet(prefix + "sunRays", 1);
			mSunRays->setDefaultDimensions(1000.0f, 1000.0f);
			mSunRays->createBillboard(Vector3::ZERO);
			mSunRays->setMaterialName(prefix + "sunRaysMatl");
			mMoon = sceneManager->createBillboardSet(prefix + "moon", 1);
			mMoon->setDefaultDimensions(500.0f, 500.0f);
			mMoon->createBillboard(Vector3::ZERO);
			mMoon->setMaterialName(prefix + "moonMatl");
			mSkyNode = sceneManager->createSceneNode(prefix + "skyNode");
			mSunNode = mSkyNode->createChildSceneNode(prefix + "sunNode");
			mMoonNode = mSkyNode->createChildSceneNode(prefix + "moonNode");
			mSunNode->attachObject(mSun);
			mSunNode->attachObject(mSunRays);
			mMoonNode->attachObject(mMoon);
			mSun->setCastShadows(false);
			mSunRays->setCastShadows(false);
			mMoon->setCastShadows(false);

			int i;
			if (G3D::fileExists(path + "real.str"))
			{
				G3D::BinaryInput input(path + "real.str", G3D::G3D_LITTLE_ENDIAN, true);
				String header = input.readString(5);
				int count = input.readInt16();
				mStarPositions.resize(count);
				mStarIntensities.resize(count);
				for (i = 0; i < count; ++i)
				{
					float x = (2.0f * input.readInt16() + 1.0f) / 65535.0f;
					float y = (2.0f * input.readInt16() + 1.0f) / 65535.0f;
					float z = (2.0f * input.readInt16() + 1.0f) / 65535.0f;
					mStarPositions[i] = Vector3(x, y, z) * 1000.0f;
					double intensity = (2.0f * input.readInt16() + 1.0f) / 65535.0f;
					mStarIntensities[i] = intensity * intensity + 0.3f;
				}
			}
			else
			{
				mStarPositions.resize(3000);
				mStarIntensities.resize(mStarPositions.size());
				for (i = mStarPositions.size() - 1; i >= 0; --i)
				{
					G3D::Vector3 point = G3D::Vector3::random();
					mStarPositions[i] = Vector3(point.x * 1000.0f, point.y * 1000.0f, point.z * 1000.0f);
					double intensity = std::rand() / static_cast<float>(RAND_MAX);
					mStarIntensities[i] = intensity * intensity + 0.3f;
				}
			}
			mStarsNode = sceneManager->createSceneNode(prefix + "starsNode");
			for (int size = 1; size <= 3; ++size)
			{
				mStarsMaterial = MaterialManager::getSingleton().create(
				    prefix + "starsMatl" + StringConverter::toString(size), "General");
				mStarsMaterial->setDepthWriteEnabled(false);
				mStarsMaterial->setLightingEnabled(false);
				mStarsMaterial->setPointSize(size + 0.2f);
				String objectName = prefix + "st" + StringConverter::toString(size);
				ManualObject* stars = new ManualObject(objectName);
				stars->begin(mStarsMaterial->getName(), RenderOperation::OT_POINT_LIST);
				for (int i = 0; i < static_cast<int>(mStarPositions.size()); ++i)
				{
					if (mStarIntensities[i] * 3.0f > size - 1 && mStarIntensities[i] * 3.0f <= size)
						stars->position(mStarPositions[i][0], mStarPositions[i][1], mStarPositions[i][2]);
				}
				stars->end();
				stars->setMaterialName(0, mStarsMaterial->getName());
				mStarsNode->attachObject(stars);
				stars->setCastShadows(false);
			}
		}
	}

	RbxSky::~RbxSky() {}

	// Keeps the sky centred on the camera and queues it behind the scene.
	void RbxSky::update(Camera* camera, RenderQueue* queue, RenderQueueGroupID)
	{
		Vector3 position = camera->getDerivedPosition();
		mMoonNode->setPosition(mMoonPosition + position);
		mSunNode->setPosition(mSunPosition + position);
		mStarsNode->setPosition(position);
		queue->getQueueGroup(RENDER_QUEUE_1)->setShadowsEnabled(false);
		queue->getQueueGroup(RENDER_QUEUE_2)->setShadowsEnabled(false);
		mMoon->setRenderQueueGroup(RENDER_QUEUE_1);
		mMoon->_notifyCurrentCamera(camera);
		mMoon->_updateRenderQueue(queue);
		mSun->setRenderQueueGroup(RENDER_QUEUE_2);
		mSun->_notifyCurrentCamera(camera);
		mSun->_updateRenderQueue(queue);
		if (mSunRaysVisible)
		{
			mSunRays->setRenderQueueGroup(RENDER_QUEUE_2);
			mSunRays->_notifyCurrentCamera(camera);
			mSunRays->_updateRenderQueue(queue);
		}
		if (mStarsVisible)
		{
			SceneNode::ObjectIterator i = mStarsNode->getAttachedObjectIterator();
			while (i.hasMoreElements())
			{
				ManualObject* stars = dynamic_cast<ManualObject*>(i.getNext());
				stars->setRenderQueueGroup(RENDER_QUEUE_1);
				stars->_notifyCurrentCamera(camera);
				stars->_updateRenderQueue(queue);
			}
		}
	}

	// Sets the background colour and updates the sun, moon and stars.
	void RbxSky::setLighting(VisualEngine* engine, const G3D::LightingParameters& lighting)
	{
		engine->viewport->setBackgroundColour(
		    ColourValue(lighting.skyAmbient.r, lighting.skyAmbient.g, lighting.skyAmbient.b, 1.0f));
		if (mEnabled)
		{
			updateMoonAndStars(engine, lighting);
			updateSun(engine, lighting);
		}
	}

	// Shows and fades the stars and places the moon based on the lighting.
	void RbxSky::updateMoonAndStars(VisualEngine*, const G3D::LightingParameters& lighting)
	{
		if (lighting.moonPosition.y > -.3f)
		{
			mStarsVisible = true;
			MeshPtr mesh(MeshManager::getSingleton().getByName("starsMesh"));
			if (!mesh.isNull())
			{
				if (0.3f < lighting.skyAmbient.r && lighting.skyAmbient.r < .7f)
				{
					for (int i = 0; i < 3; ++i)
					{
						MaterialManager& manager = MaterialManager::getSingleton();
						MaterialPtr material(manager.getByName(mesh->getSubMesh(static_cast<unsigned short>(i))->getMaterialName()));
						material->setSceneBlending(SBF_ONE_MINUS_DEST_COLOUR, SBF_ZERO);
					}
				}
				else
				{
					for (int i = 0; i < 3; ++i)
					{
						MaterialManager& manager = MaterialManager::getSingleton();
						MaterialPtr material(manager.getByName(mesh->getSubMesh(static_cast<unsigned short>(i))->getMaterialName()));
						material->setSceneBlending(SBT_REPLACE);
					}
				}
			}
		}
		else
			mStarsVisible = false;
		G3D::Vector3 moon = lighting.physicallyCorrect ? lighting.trueMoonPosition : lighting.moonPosition;
		float alpha = std::min(1.f - lighting.skyAmbient.g + .1f, 1.f);
		G3D::Vector3 world = moon * 2700.f;
		mMoonNode->setPosition(world.x, world.y, world.z);
		mMoon->getBillboard(0)->setColour(ColourValue(alpha, alpha, alpha, 1.f));
		mMoonPosition = Vector3(world.x, world.y, world.z);
	}

	// Positions and tints the sun, fading it near the horizon.
	void RbxSky::updateSun(VisualEngine*, const G3D::LightingParameters& lighting)
	{
		G3D::Vector3 sun = lighting.physicallyCorrect ? lighting.trueSunPosition : lighting.sunPosition;
		G3D::Color3 color = lighting.emissiveScale * 0.8f;
		if (sun.y < 0)
		{
			float factor = G3D::max(0.0f, (sun.y + 0.1f) * 10.0f);
			color *= factor;
		}
		sun *= 2700.0f;
		mSunNode->setPosition(sun.x, sun.y, sun.z);
		mSun->getBillboard(0)->setColour(ColourValue(color.r, color.g, color.b));
		mSun->getBillboard(1)->setColour(ColourValue(color.r, color.g, color.b));
		mSun->getBillboard(2)->setColour(ColourValue(color.r, color.g, color.b));
		mSunPosition = Vector3(sun.x, sun.y, sun.z);
		if (0 < sun.x && sun.y >= -0.1)
		{
			float brightness =
			    static_cast<float>(0.25599999237060506 *
			                       G3D::max(0.0f, G3D::min(1.0f, 1.0f - sun.y / static_cast<float>(sqrt(2.0)) * 2.0f)));
			G3D::Color4 rays = G3D::Color4(1, 1, 1, 1) * brightness;
			mSunRays->getBillboard(0)->setColour(ColourValue(rays.r, rays.g, rays.b, rays.a));
			mSunRaysVisible = true;
		}
		else
			mSunRaysVisible = false;
	}
}

#include "OgreRbx/RbxSceneNode.h"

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
