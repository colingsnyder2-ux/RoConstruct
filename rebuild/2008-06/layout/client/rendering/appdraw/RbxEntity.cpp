// RbxEntity.cpp
// Ogre entity subclass: sub-entities, shadow casting and level of detail.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NOMINMAX // VisualEngine2008.h pulls <windows.h>; std::max below
#include "OgreRbx/RbxEntity.h"
#include "OgreRbx/RbxSubEntity.h"
#include "OgreRbx/RbxSubMesh.h"
#include "OgreRbx/RbxSceneNode.h"
#include "OgreRbx/VisualEngine.h"
#include <OgreCamera.h>
#include <OgreTechnique.h>

namespace Ogre
{
	// INFERRED spelling and derived argument.
	void RbxEntity::addSubEntity(RbxSubEntity* subEntity)
	{
		mSubEntityList.push_back(subEntity);
	}
}

// INFERRED names. Shadow settings; written by CRobloxWnd, only read here.
bool nativeShadowThrottle = true;
int nativeShadowMode = 2;
float nativeLodLowMs = 50.0f;
float nativeLodHighMs = 100.0f;

namespace Ogre
{
	// INFERRED name: writes the non-owning FrameHistory pointer.
	void RbxEntity::setFrameHistory(FrameHistory* history)
	{
		mHistory = history;
	}

	// Sets default level-of-detail and culling values.
	RbxEntity::RbxEntity()
	{
		mLodBudget = 20.0f;
		mInitialised = true;
		mHistory = 0;
		mVisibilityCulling = true;
		mRecordHistory = true;
		mMinimumLod = 888;
	}

	// Deletes its sub-entities.
	RbxEntity::~RbxEntity()
	{
		for (int i = 0; i < static_cast<int>(getNumSubEntities()); ++i)
		{
			RbxSubEntity* subEntity = dynamic_cast<RbxSubEntity*>(mSubEntityList[i]);
			if (subEntity)
				delete subEntity;
		}
		mSubEntityList.clear();
	}

	void RbxEntity::setSubEntitiesVisible(bool visible)
	{
		for (int i = 0; i < static_cast<int>(mSubEntityList.size()); ++i)
			mSubEntityList[i]->setVisible(visible);
	}

	// Creates a sub-entity for a submesh and copies its material.
	SubEntity* RbxEntity::createSubEntity(SubMesh* subMesh, unsigned int lod)
	{
		RbxSubEntity* subEntity = new RbxSubEntity(this, subMesh, lod);
		if (subMesh->isMatInitialised())
			subEntity->setMaterialName(subMesh->getMaterialName());
		mSubEntityList.push_back(subEntity);
		return subEntity;
	}

	// INFERRED: RankedShadow name.
	struct RankedShadow
	{
		RbxSubEntity* sub;
		float priority;

		bool operator<(const RankedShadow& rhs) const { return priority < rhs.priority; }
	};

	struct RankedSubIndex
	{
		unsigned index;
		float priority;

		bool operator<(const RankedSubIndex& rhs) const
		{
			return priority < rhs.priority;
		}
	};

	// Values of mVisibility.
	enum
	{
		VisibleSubEntity = 1,
		CulledByCamera = 2,
		DroppedForFrameTime = 3
	};

	// Culls parts against the camera and drops the farthest ones when frame time rises.
	void RbxEntity::updateForCamera(Camera* camera)
	{
		RbxSceneNode* node = dynamic_cast<RbxSceneNode*>(getParentNode());
		std::vector<RankedSubIndex> order;
		bool adaptive = nativeShadowThrottle && mHistory;
		if (adaptive)
		{
			order.resize(mSubEntityList.size());
			order.erase(order.begin(), order.end());
		}
		if (mSubEntityList.size())
		{
			mVisibility.resize(mSubEntityList.size(), 0);
			memset(&mVisibility[0], 0, mVisibility.size());
		}
		for (int i = 0; i < static_cast<int>(mSubEntityList.size()); ++i)
		{
			RbxSubEntity* sub = dynamic_cast<RbxSubEntity*>(mSubEntityList[i]);
			Vector3 translation = sub->mTransform.getTrans();
			bool visible = true;
			SubMesh* mesh = sub->SubEntity::getSubMesh();
			if (!mesh)
				mesh = sub->getSubMesh(1);
			Sphere bounds = node->getSphere(mesh);
			bounds.setCenter(bounds.getCenter() + translation);
			if (mVisibilityCulling)
				visible = camera->isVisible(bounds);
			sub->setVisible(visible);
			if (!visible)
				mVisibility[i] = CulledByCamera;
			else
			{
				mVisibility[i] = VisibleSubEntity;
				if (adaptive)
				{
					RankedSubIndex item;
					item.index = i;
					float depth = Math::Sqrt(sub->getSquaredViewDepth(camera));
					item.priority =
					    static_cast<float>(depth - bounds.getRadius() - (sub->getCustomValue() == 1.0f) * 1000000.0);
					order.push_back(item);
				}
			}
		}
		if (adaptive)
		{
			int selected = order.size();
			if (mHistory->getCount() > 30)
			{
				const FrameHistory::Frame& last = *mHistory->get(0);
				float median = mHistory->median(20);
				float inverse = 1.0f / median;
				float change = Math::Abs((median - last.time) * inverse);
				if (!(change <= 0.2f))
				{
					if (last.values[1] < last.values[0])
					{
						selected = order.size();
						selected = (int)(last.values[1] < static_cast<float>(selected) ? last.values[1]
						                                                               : static_cast<float>(selected));
					}
					else
						selected = order.size();
				}
				else
				{
					if (median > nativeLodLowMs)
					{
						// Native truncates this fraction before applying its budget math.
						int minimumFraction = static_cast<int>(mLodBudget * 0.01f);
						float low = nativeLodLowMs;
						float high = nativeLodHighMs;
						if (median > nativeLodHighMs)
							selected = static_cast<int>(minimumFraction * last.values[1]);
						else
						{
							float factor = 1.0f -
							    Math::Sin((median - low) * Math::HALF_PI / (high - low), false) * (1.0f - minimumFraction);
							selected = static_cast<int>(factor * last.values[1]);
						}
						if (selected < static_cast<float>(mSubEntityList.size()) * minimumFraction)
							selected = static_cast<int>(static_cast<float>(mSubEntityList.size()) * minimumFraction);
						if (Math::Abs(last.values[1] - selected) < 40.0f)
							selected = static_cast<int>(last.values[1]);
						if (selected < mMinimumLod)
							selected = mMinimumLod;
						if (selected > static_cast<int>(order.size()))
							selected = order.size();
					}
					else
					{
						if (last.values[1] < last.values[0])
						{
							selected = static_cast<int>(last.values[1]);
							float growth = (nativeLodLowMs - median) * inverse;
							int grown = static_cast<int>((growth > 1.2f ? 1.2f : growth) * selected);
							if (grown >= selected + 40)
								selected = grown;
							if (selected > static_cast<int>(order.size()))
								selected = order.size();
						}
						else
							selected = order.size();
					}
				}
			}
			if (selected < static_cast<int>(order.size()))
			{
				std::sort(order.begin(), order.end());
				for (int i = selected; i < static_cast<int>(order.size()); ++i)
				{
					RbxSubEntity* sub = dynamic_cast<RbxSubEntity*>(mSubEntityList[order[i].index]);
					sub->setVisible(false);
					mVisibility[order[i].index] = DroppedForFrameTime;
				}
			}
			if (mRecordHistory)
			{
				FrameHistory::Frame sample;
				mHistory->push(sample);
				FrameHistory::Frame& last = *mHistory->get(0);
				last.values[0] = order.size();
				last.values[1] = selected;
			}
		}
	}

	// Collects the shadow casters this entity contributes for a camera and light.
	void RbxEntity::collect(Camera* camera, Light* light, std::vector<ShadowCaster*>& output)
	{
		output.erase(output.begin(), output.end());
		bool updated = mCameraNotified;
		if (!updated)
		{
			updateForCamera(camera);
			mCameraNotified = true;
		}
		const Vector3& minimum = mBounds.getMinimum();
		// Leftover: none of these distances is used.
		const Vector3* corners = mBounds.getAllCorners();
		for (int i = 0; i < 8; ++i)
			if (camera->isVisible(corners[i]))
				corners[i].distance(camera->getDerivedPosition());
		float farDistance, distance;
		{
			std::vector<Plane> planes;
			planes.push_back(Plane(Vector3(1, 0, 0), Vector3(mBounds.getMaximum().x, 0, 0)));
			planes.push_back(Plane(Vector3(-1, 0, 0), Vector3(minimum.x, 0, 0)));
			planes.push_back(Plane(Vector3(0, 1, 0), Vector3(0, mBounds.getMaximum().y, 0)));
			planes.push_back(Plane(Vector3(0, -1, 0), Vector3(0, minimum.y, 0)));
			planes.push_back(Plane(Vector3(0, 0, 1), Vector3(0, 0, mBounds.getMaximum().z)));
			planes.push_back(Plane(Vector3(0, 0, -1), Vector3(0, 0, minimum.z)));
			const Vector3* frustum = camera->getWorldSpaceCorners();
			Ray rays[4];
			for (int i = 0; i < 4; ++i)
			{
				rays[i].setOrigin(frustum[i]);
				Vector3 direction = frustum[i + 4] - frustum[i];
				direction.normalise();
				rays[i].setDirection(direction);
			}
			distance = -1.0f;
			for (int i = 0; i < 4; ++i)
			{
				const Ray& ray = rays[i];
				float nearest = 1000000000.0f;
				for (int j = 0; j < 6; ++j)
				{
					if (planes[j].getSide(ray.getOrigin()) == Plane::NEGATIVE_SIDE)
					{
						std::pair<bool, Real> hit = ray.intersects(planes[j]);

						if (hit.first)
							nearest = std::min(nearest, hit.second);
					}
				}
				if (nearest != 1000000000.0 && nearest < 10000.0f)
					distance = std::max(nearest, distance);
			}
			farDistance = camera->getNearClipDistance() + distance;
		}
		float oldFar;
		if (farDistance > 0)
		{
			oldFar = camera->getFarClipDistance();
			camera->setFarClipDistance(farDistance);
		}
		// Point light volumes are only needed when the light is off screen; a light whose range is off screen
		// leaves lightVisible and volumes unset.
		bool lightVisible;
		const PlaneBoundedVolumeList* volumes;
		if (light->getType() == Light::LT_DIRECTIONAL)
		{
			AxisAlignedBox aabb; // computed but never read
			const Vector3* corners = camera->getWorldSpaceCorners();
			Vector3 min, max;

			const Vector3& dir = light->getDerivedDirection();

			Vector3 extrude = dir * -10000.0f;
			const Vector3& e = extrude;
			const Vector3& c0 = corners[0];
			min = max = c0;
			min.makeFloor(c0 + extrude);
			max.makeCeil(c0 + extrude);
			const Vector3& e2 = extrude;
			for (size_t c = 1; c < 8; ++c)
			{
				min.makeFloor(corners[c]);
				max.makeCeil(corners[c]);
				min.makeFloor(corners[c] + e);
				max.makeCeil(corners[c] + e2);
			}
			aabb.setExtents(min, max);
			lightVisible = false;
			volumes = &light->_getFrustumClipVolumes(camera);
		}
		else
		{
			Sphere sphere(light->getDerivedPosition(), light->getAttenuationRange());
			if (camera->isVisible(sphere))
			{
				lightVisible = camera->isVisible(light->getDerivedPosition());
				if (!lightVisible)
					volumes = &light->_getFrustumClipVolumes(camera);
				else
					volumes = 0;
			}
		}
		for (int i = 0; i < static_cast<int>(getNumSubEntities()); ++i)
		{
			RbxSubEntity* sub = dynamic_cast<RbxSubEntity*>(mSubEntityList[i]);
			if (!sub->getCastShadows())
				continue;
			if (sub->getMaterial()->getTechnique(0)->getPass(0)->isTransparent())
				continue;
			// Mode 0 casts only custom value 1 and up, mode 1 from 0.5, mode 2 everything.
			switch (nativeShadowMode)
			{
			case 0:
				if (sub->getCustomValue() < 1.0f)
					continue;
				break;
			case 1:
				if (sub->getCustomValue() < 0.5f)
					continue;
				break;
			}
			if (sub->isVisible())
				output.push_back(sub);
			else
			{
				if (mVisibility[i] == DroppedForFrameTime)
					continue;
				if (lightVisible && light->getType() != Light::LT_DIRECTIONAL)
					continue;
				PlaneBoundedVolumeList::const_iterator it, iend;
				iend = volumes->end();
				for (it = volumes->begin(); it != iend; ++it)
				{
					if (it->intersects(sub->getWorldBoundingBox()))
					{
						output.push_back(sub);
						break;
					}
				}
			}
		}
		if (farDistance > 0)
			camera->setFarClipDistance(oldFar);
		if (nativeShadowThrottle && mHistory && nativeShadowMode >= 1)
		{
			// values[0] / [1]: parts that passed culling / parts kept visible (see updateForCamera).
			const FrameHistory::Frame& lastFrame = *mHistory->get(0);
			float lastCandidates = lastFrame.values[0];
			float lastSelected = lastFrame.values[1];
			float ratio = lastSelected / lastCandidates;
			int desired = static_cast<int>(output.size() * ratio);
			if ((ratio < 1.0f || desired > 2 * lastSelected) && output.size() + lastSelected > 1000.0f)
			{
				std::vector<RankedShadow> order;
				for (int i = 0; i < static_cast<int>(output.size()); ++i)
				{
					RbxSubEntity* sub = static_cast<RbxSubEntity*>(output[i]);
					SubMesh* mesh = sub->getCoarsestSubMesh();
					RankedShadow item;
					item.sub = sub;
					float depth = Math::Sqrt(sub->getSquaredViewDepth(camera));
					item.priority = static_cast<float>(depth - static_cast<RbxSubMesh*>(mesh)->radius -
					                                   (sub->getCustomValue() == 1.0f) * 1000000.0 -
					                                   (sub->getCustomValue() == 0.5f) * 100);
					order.push_back(item);
				}
				std::sort(order.begin(), order.end());
				int guaranteed = 0;
				for (int i = 0; i < static_cast<int>(order.size()); ++i)
				{
					if (!(order[i].priority >= 1.0f))
						break;
					++guaranteed;
				}
				desired = std::max(desired, guaranteed);
				desired = std::min(desired, 2 * static_cast<int>(lastSelected));
				if (desired + lastSelected < 1000.0f)
					desired = static_cast<int>(1000.0f - lastSelected);
				int keep = desired;
				output.resize(keep, 0);
				for (int i = 0; i < keep; ++i)
					output[i] = order[i].sub;
			}
		}
	}

	// Entity::_updateRenderQueue without the skeleton / vertex-animation parts (Roblox's fork has none):
	// a manual LOD hands over to its LOD entity, otherwise every visible sub-entity goes to the queue.
	void RbxEntity::_updateRenderQueue(RenderQueue* queue)
	{
		if (!mInitialised)
			return;
		if (mMeshLodIndex > 0 && mMesh->isLodManual())
		{
			mLodEntityList[mMeshLodIndex - 1]->_updateRenderQueue(queue);
			return;
		}
		SubEntityList::iterator i, iend = mSubEntityList.end();
		for (i = mSubEntityList.begin(); i != iend; ++i)
		{
			if ((*i)->isVisible())
			{
				if (mRenderQueueIDSet)
					queue->addRenderable(*i, mRenderQueueID);
				else
					queue->addRenderable(*i);
			}
		}
	}

	// The per-frame camera notification runs the camera work once until something clears the flag.
	void RbxEntity::_notifyCurrentCamera(Camera* camera)
	{
		if (!mCameraNotified)
		{
			updateForCamera(camera);
			mCameraNotified = true;
		}
	}

	// INFERRED: member name.
	void RbxEntity::setMesh(MeshPtr mesh)
	{
		mMesh = mesh;
	}

	// INFERRED name: clears Entity::mSubEntityList.
	void RbxEntity::clearSubEntities()
	{
		mSubEntityList.clear();
	}

	// Removes and deletes one sub-entity.
	void RbxEntity::removeSubEntity(RbxSubEntity* subEntity)
	{
		for (SubEntityList::iterator it = mSubEntityList.begin(); it != mSubEntityList.end(); ++it)
		{
			if (*it == subEntity)
			{
				mSubEntityList.erase(it);
				break;
			}
		}
		delete subEntity;
	}
}

void Ogre::RbxEntity::mergeBounds(Ogre::AxisAlignedBox box)
{
	mBounds = box;
}

#include "OgreRbx/RbxSky.h"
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
