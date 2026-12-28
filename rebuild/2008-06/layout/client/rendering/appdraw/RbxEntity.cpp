// RbxEntity.cpp
// Ogre entity subclass: sub-entities, shadow casting and level of detail.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NOMINMAX // VisualEngine2008.h pulls <windows.h>; std::max below
#include "OgreRbx/RbxEntity2008.h"
#include "AppUnit67C_2008/RbxSubEntity2008.h"
#include "OgreRbx/RbxSubMesh2008.h"
#include "OgreRbxNode/RbxSceneNode2008.h"
#include "OgreRbx/VisualEngine2008.h"
#include <OgreCamera.h>
#include <OgreTechnique.h>

namespace Ogre
{
	// INFERRED spelling and derived argument from original caller 00671f69.
	void RbxEntity::addSubEntity(RbxSubEntity* subEntity)
	{
		mSubEntityList.push_back(subEntity);
	}
}

// INFERRED names. Shadow settings; nothing here writes them.
bool nativeShadowThrottle = true;
int nativeShadowMode = 2;
float nativeLodLowMs = 50.0f;
float nativeLodHighMs = 100.0f;

namespace Ogre
{
	// INFERRED name: 0067c510 writes the non-owning FrameHistory pointer at +0x274.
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

	// 0067e2f0; RankedShadow name INFERRED.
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

	// Culls parts against the camera and limits shadow work when frame time changes.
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
				mVisibility[i] = 2;
			else
			{
				mVisibility[i] = 1;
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
						int minimum = static_cast<int>(mLodBudget * 0.01f);
						float low = nativeLodLowMs;
						float high = nativeLodHighMs;
						if (median > nativeLodHighMs)
							selected = static_cast<int>(minimum * last.values[1]);
						else
						{
							float factor = 1.0f -
							    Math::Sin((median - low) * Math::HALF_PI / (high - low), false) * (1.0f - minimum);
							selected = static_cast<int>(factor * last.values[1]);
						}
						if (selected < static_cast<float>(mSubEntityList.size()) * minimum)
							selected = static_cast<int>(static_cast<float>(mSubEntityList.size()) * minimum);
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
					mVisibility[order[i].index] = 3;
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
		// a sphere outside the camera leaves both untouched.
		bool lightVisible;
		const PlaneBoundedVolumeList* volumes;
		if (light->getType() == Light::LT_DIRECTIONAL)
		{
			AxisAlignedBox aabb;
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
				if (mVisibility[i] == 3)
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
			const FrameHistory::Frame& record = *mHistory->get(0);
			float previous4 = record.values[0];
			float previous8 = record.values[1];
			float ratio = previous8 / previous4;
			int desired = static_cast<int>(output.size() * ratio);
			if ((ratio < 1.0f || desired > 2 * previous8) && output.size() + previous8 > 1000.0f)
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
				desired = std::min(desired, 2 * static_cast<int>(previous8));
				if (desired + previous8 < 1000.0f)
					desired = static_cast<int>(1000.0f - previous8);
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

	// INFERRED: member name from original assignment at 0067c520 and callers.
	void RbxEntity::setMesh(MeshPtr mesh)
	{
		mMesh = mesh;
	}

	// INFERRED name: original 0067d3d0 clears Entity::mSubEntityList.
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
