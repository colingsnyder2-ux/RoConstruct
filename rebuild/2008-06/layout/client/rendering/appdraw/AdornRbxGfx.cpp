// AdornRbxGfx.cpp
// Ogre drawing of adornments: text, boxes, cylinders, spheres, rays and explosions.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RbxGraphics/AdornRbxGfx.h"
#include "OgreRbx/VisualEngine.h"
#include "OgreRbx/VRbxFont.h"
#include <OgreViewport.h>
#include "OgreRbx/RbxSceneNode.h"
#include "OgreRbx/RbxEntity.h"
#include "OgreRbx/RbxSubEntity.h"
#include <OgreSceneManager.h>
#include <OgreParticleEmitter.h>
#include <OgreTextureManager.h>
#include <OgreMaterialManager.h>
#include <OgreManualObject.h>
#include <OgreMeshManager.h>
#include <OgreStringConverter.h>
#include "OgreRbx/RbxAdornState.h"
#include "CRobloxView.h"
#include "OgreRbx/TwoDManager.h"
#include <OgreParticleSystemManager.h>
#include <OgreLogManager.h>
#include "util/IndexBox.h"
#include "RenderLib/TextureProxy.h"

namespace RBX
{
	namespace LDraw2Lua
	{
		std::string resolveMapPath(const char* name); // ContentProvider.cpp
	}

	// INFERRED: the global is defined here (dynamic init constructs the empty SharedPtr: vptr + null pRep, the state the
	Ogre::SharedPtr<Ogre::RbxFont> font2d;

	int AdornRbxGfx::getWidth() const
	{
		return visualEngine->viewport->getActualWidth();
	}

	int AdornRbxGfx::getHeight() const
	{
		return visualEngine->viewport->getActualHeight();
	}

	// Draws 2D text with a bitmap font and returns its size.
	G3D::Vector2 AdornRbxGfx::drawFont2D(const std::string& s, const G3D::Vector2& pos2d, double size,
	    const G3D::Color4& color, const G3D::Color4& outline, XAlign xalign, YAlign yalign, Spacing spacing) const
	{
		G3D::Vector2 pos(pos2d.x, (getHeight() - 1) - pos2d.y);
		G3D::Vector2 bounds = font2d->draw2D(visualEngine, s, pos, size, color, outline, (Ogre::RbxFont::XAlign)xalign,
		    (Ogre::RbxFont::YAlign)yalign, (Ogre::RbxFont::Spacing)spacing);
		return G3D::Vector2(bounds.x, bounds.y);
	}

	// Destroys scene nodes, meshes and pooled sub-entities.
	AdornRbxGfx::~AdornRbxGfx()
	{
		meshes.clear();
		visualEngine->getSceneManager()->getRootSceneNode()->removeAndDestroyChild(rootNode->getName());
		visualEngine->getSceneManager()->getRootSceneNode()->removeChild(renderNode);
		delete renderNode;
		delete entity;
		for (int i = 0; i < static_cast<int>(freeSubEntities.size()); ++i)
			delete freeSubEntities[i];
		for (int i = 0; i < static_cast<int>(usedSubEntities.size()); ++i)
			delete usedSubEntities[i];
		for (int i = 0; i < static_cast<int>(explosionNodes.size()); ++i)
		{
			Ogre::ParticleSystem* effect = static_cast<Ogre::ParticleSystem*>(explosionNodes[i]->getAttachedObject(0));
			visualEngine->getSceneManager()->destroyParticleSystem(effect->getName());
			visualEngine->getSceneManager()->destroySceneNode(explosionNodes[i]->getName());
		}
		if (explosionRoot)
		{
			visualEngine->getSceneManager()->destroySceneNode(explosionRoot->getName());
		}
		for (int i = 0; i < static_cast<int>(sparkleNodes.size()); ++i)
		{
			Ogre::ParticleSystem* effect = static_cast<Ogre::ParticleSystem*>(sparkleNodes[i]->getAttachedObject(0));
			visualEngine->getSceneManager()->destroyParticleSystem(effect->getName());
			visualEngine->getSceneManager()->destroySceneNode(sparkleNodes[i]->getName());
		}
		if (sparkleRoot)
		{
			visualEngine->getSceneManager()->destroySceneNode(sparkleRoot->getName());
		}
		explosionNodes.clear();
		explosions.clear();
		sparkleNodes.clear();
		sparkles.clear();
	}

	// Returns a texture's pixel size.
	G3D::Rect2D AdornRbxGfx::getTextureSize(TextureProxyBaseRef _texture) const
	{
		_texture->resolve(reinterpret_cast<G3D::RenderDevice*>(visualEngine));
		Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().getByName(_texture->filename);
		size_t width = texture->getWidth();
		size_t height = texture->getHeight();
		return G3D::Rect2D(G3D::Vector2(width, height));
	}

	// Resets per-frame state, sets the particle budget from video memory and ages explosions.
	void AdornRbxGfx::prepareRenderPass()
	{
		unsigned int videoMemory = Ogre::getVideoMemory();
		int maxParticles = 10000;
		if (videoMemory < 60000000)
			maxParticles = 5000;
		else if (videoMemory > 300000000)
			maxParticles = 12000;

		particleCount = 0;
		std::map<std::string, Ogre::SceneNode*>::iterator it;
		for (it = explosions.begin(); it != explosions.end(); ++it)
		{
			Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0));
			particleCount += system->getParticleQuota();
		}
		for (it = sparkles.begin(); it != sparkles.end(); ++it)
		{
			Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0));
			particleCount += system->getParticleQuota();
		}

		int count = particleCount;
		if (count > maxParticles)
		{
			float scale = static_cast<float>(maxParticles) / count;
			for (it = explosions.begin(); it != explosions.end(); ++it)
			{
				Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0));
				Ogre::ParticleEmitter* emitter = system->getEmitter(0);
				int quota = system->getParticleQuota();
				float minVelocity = emitter->getMinParticleVelocity();
				float maxVelocity = emitter->getMaxParticleVelocity();
				float duration = emitter->getDuration();
				system->setParticleQuota(static_cast<unsigned int>(quota * scale));
				float velocityScale = pow(scale, 1.0f / 3.0f);
				emitter->setMinParticleVelocity(velocityScale * minVelocity);
				emitter->setMaxParticleVelocity(velocityScale * maxVelocity);
				float newDuration = duration + (scale - 1.0f) * 0.4f;
				emitter->setMinDuration(newDuration);
				emitter->setMaxDuration(newDuration);
			}
			for (it = sparkles.begin(); it != sparkles.end(); ++it)
			{
				Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0));
				system->getEmitter(0);
				system->setParticleQuota(1);
			}
			particleCount = maxParticles;
		}
	}

	// Queues each submesh with a transform and material.
	void AdornRbxGfx::addMesh(
	    const Ogre::MeshPtr& mesh, const Ogre::Matrix4& transform, const Ogre::MaterialPtr& material)
	{
		for (int i = 0; i < mesh->getNumSubMeshes(); ++i)
		{
			Ogre::RbxSubEntity* subEntity = allocateSubEntity();
			subEntity->setSubMesh(mesh->getSubMesh(i));
			subEntity->mTransform = transform;
			subEntity->setMaterial(material);
			entity->addSubEntity(subEntity);
		}
	}

	// Selects the texture for later 2D drawing.
	void AdornRbxGfx::setTexture(int id, TextureProxyBaseRef _texture)
	{
		if (_texture.isNull())
		{
			texture2d = "";
			return;
		}
		texture2d = _texture->filename;
		_texture->resolve(reinterpret_cast<G3D::RenderDevice*>(visualEngine));
	}

	// Selects a cached solid-colour material, creating it if it does not exist.
	// INFERRED: name and the int parameter's meaning (
	void AdornRbxGfx::setColorMaterial(const G3D::Color4& color, int variant)
	{
		char name[64];
		_snprintf(name, sizeof(name), "adrnClr%.3f%.3f%.3f%.3f%d", color.r, color.g, color.b, color.a, variant);
		textureMaterial = Ogre::MaterialManager::getSingleton().getByName(name);
		if (textureMaterial.isNull())
		{
			textureMaterial = Ogre::MaterialManager::getSingleton().create(name, "General");
			Ogre::Pass* pass = textureMaterial->getTechnique(0)->getPass(0);
			pass->setAmbient(color.r, color.g, color.b);
			pass->setDiffuse(color.r, color.g, color.b, color.a);
			pass->setSpecular(color.r, color.g, color.b, color.a);
			pass->setShininess(10.0f);
			textureMaterial->setLightingEnabled(true);
		}
	}

	extern int nameCounter;

	void AdornRbxGfx::rect2d(const G3D::Rect2D& rect, const G3D::Color4& color) const
	{
		visualEngine->twoD->addQuad(texture2d, color, rect.x0(), (getHeight() - 1) - rect.y0(), rect.x1(),
		    (getHeight() - 1) - rect.y1(), 0, 0, 1, 1);
	}

	static inline void outlineRectangle2d(const AdornRbxGfx* adorn, Ogre::TwoDManager* twoD, float x0, float y0,
	    float x1, float y1, const G3D::Color4& color)
	{
		twoD->primitive(Ogre::RenderOperation::OT_LINE_LIST, x0, (adorn->getHeight() - 1) - y0, x1,
		    (adorn->getHeight() - 1) - y1, color);
	}

	void AdornRbxGfx::outlineRect2d(const G3D::Rect2D& rect, float thick, const G3D::Color4& color) const
	{
		outlineRectangle2d(this, visualEngine->twoD, rect.x0(), rect.y0(), rect.x1(), rect.y1(), color);
	}

	void AdornRbxGfx::line2d(const G3D::Vector2& p0, const G3D::Vector2& p1, const G3D::Color4& color) const
	{
		Ogre::TwoDManager* twoD = visualEngine->twoD;
		twoD->outlineRectangle(p0.x, (getHeight() - 1) - p0.y, p1.x, (getHeight() - 1) - p1.y, color);
	}

	// Returns the viewport rectangle.
	G3D::Rect2D AdornRbxGfx::getViewport() const
	{
		Ogre::Viewport* viewport = visualEngine->viewport;
		return G3D::Rect2D::xywh(viewport->getActualLeft(), viewport->getActualTop(), viewport->getActualWidth(),
		    viewport->getActualHeight());
	}

	// Clears this frame's temporary objects.
	void AdornRbxGfx::finishRenderPass()
	{
		rootNode->removeAndDestroyAllChildren();
		visualEngine->getSceneManager()->destroyAllManualObjects();
		nameCounter = 0;
		entity->clearSubEntities();
		releaseSubEntities();
	}

	namespace
	{
		// Gives each submesh the mesh bounding sphere on a scene node.
		void registerBounds(Ogre::MeshPtr& mesh, Ogre::RbxSceneNode* node)
		{
			Ogre::Sphere bounds(mesh->getBounds().getCenter(), mesh->getBoundingSphereRadius());
			for (int i = 0; i < static_cast<int>(mesh->getNumSubMeshes()); ++i)
				node->setSphere(mesh->getSubMesh(i), bounds);
		}
	}

	// Takes a sub-entity from the pool or creates one.
	Ogre::RbxSubEntity* AdornRbxGfx::allocateSubEntity()
	{
		Ogre::RbxSubEntity* subEntity;
		if (freeSubEntities.size() != 0)
		{
			subEntity = freeSubEntities[freeSubEntities.size() - 1];
			freeSubEntities.pop_back();
			usedSubEntities.push_back(subEntity);
			return subEntity;
		}
		subEntity = new Ogre::RbxSubEntity(entity);
		usedSubEntities.push_back(subEntity);
		return subEntity;
	}
}

namespace Ogre
{
	// INFERRED: converters returning by value (see RenderSceneNew2008.cpp).
	Vector3 toVector3(const G3D::Vector3& vector);
	ColourValue toColourValue(const G3D::Color4& color);
}

namespace RBX
{
	// Draws a box from a unit mesh cached by color.
	void AdornRbxGfx::box(const G3D::AABox& box, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
	{
		IndexBox indexBox(G3D::Vector3(-1.0f, -1.0f, -1.0f), G3D::Vector3(1.0f, 1.0f, 1.0f));

		char key[64];
		_snprintf(key, sizeof(key), "c%d%d%d", static_cast<int>(solidColor.r * 255.0f), static_cast<int>(solidColor.g * 255.0f),
		    static_cast<int>(solidColor.b * 255.0f));
		Ogre::MeshPtr mesh = getMesh(std::string(key));
		if (mesh.isNull())
		{
			Ogre::SceneManager* manager = visualEngine->getSceneManager();
			Ogre::ManualObject* object = manager->createManualObject("box" + uniqueName());
			object->begin("", Ogre::RenderOperation::OT_TRIANGLE_LIST);
			object->colour(Ogre::toColourValue(solidColor));

			int index = 0;
			for (int face = 0; face < 6; ++face)
			{
				G3D::Vector3 v0;
				G3D::Vector3 v1;
				G3D::Vector3 v2;
				G3D::Vector3 v3;
				indexBox.getFaceCorners(face, v0, v1, v2, v3);
				object->normal(Ogre::toVector3(G3D::Vector3(IndexBox::INDEXBOX_FACE_TO_NORMAL[face][0],
				    IndexBox::INDEXBOX_FACE_TO_NORMAL[face][1], IndexBox::INDEXBOX_FACE_TO_NORMAL[face][2])));
				object->position(Ogre::toVector3(v0));
				object->index(index++);
				object->position(Ogre::toVector3(v1));
				object->index(index++);
				object->position(Ogre::toVector3(v2));
				object->index(index++);
				object->position(Ogre::toVector3(v0));
				object->index(index++);
				object->position(Ogre::toVector3(v2));
				object->index(index++);
				object->position(Ogre::toVector3(v3));
				object->index(index++);
			}

			object->end();
			object->setMaterialName(0, solidMaterial->getName());
			mesh = object->convertToMesh(
			    visualEngine->getSceneManager()->getName() + "bmsh" + Ogre::StringConverter::toString(meshes.size()),
			    Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
			registerMesh(std::string(key), mesh);
			Ogre::Sphere bounds(mesh->getBounds().getCenter(), mesh->getBoundingSphereRadius());
			renderNode->setSphere(mesh->getSubMesh(0), bounds);
		}

		Ogre::Matrix4 local;
		Ogre::Matrix4 transform;
		getObjectToWorld(
		    transform, Ogre::Vector3(0.0f, 0.0f, 0.0f), Ogre::Vector3(1.0f, 1.0f, 1.0f), Ogre::Quaternion(1, 0, 0, 0));
		local.makeTransform(Ogre::toVector3(box.center()),
		    Ogre::Vector3((box.high().x - box.low().x) * 0.5f, (box.high().y - box.low().y) * 0.5f,
		        (box.high().z - box.low().z) * 0.5f),
		    Ogre::Quaternion(1, 0, 0, 0));

		Ogre::Matrix4 combined = transform.concatenate(local);
		addMesh(mesh, combined, solidMaterial);
	}

	int nameCounter; // numbers uniqueName(); reset by finishRenderPass

	void AdornRbxGfx::setObjectToWorldMatrix(const G3D::CoordinateFrame& c)
	{
		objectToWorld = c;
	}

	void AdornRbxGfx::setColor(const G3D::Color4& color) {}

	void AdornRbxGfx::lineSegment(const G3D::LineSegment& lineSegment, const G3D::Color4& color, float scale) {}

	void AdornRbxGfx::axes(const G3D::Color4& xColor, const G3D::Color4& yColor, const G3D::Color4& zColor, float scale)
	{
	}

	// G3D and Ogre Matrix3 / Vector3 share their float layout, so the rotation and translation are passed straight through.
	void AdornRbxGfx::getObjectToWorld(Ogre::Matrix4& transform, const Ogre::Vector3& offset,
	    const Ogre::Vector3& scale, const Ogre::Quaternion& rotation)
	{
		Ogre::Quaternion q;
		q.FromRotationMatrix(reinterpret_cast<const Ogre::Matrix3&>(objectToWorld.rotation));
		q = q * rotation;
		transform.makeTransform(offset + reinterpret_cast<const Ogre::Vector3&>(objectToWorld.translation), scale, q);
	}

	// Builds an Ogre transform from the current object frame.
	void AdornRbxGfx::getObjectToWorld(Ogre::Matrix4& transform)
	{
		Ogre::Quaternion q;
		q.FromRotationMatrix(reinterpret_cast<const Ogre::Matrix3&>(objectToWorld.rotation));
		transform.makeTransform(
		    reinterpret_cast<const Ogre::Vector3&>(objectToWorld.translation), Ogre::Vector3(1, 1, 1), q);
	}

	std::string AdornRbxGfx::uniqueName()
	{
		int id = nameCounter++;
		return StringConverter<int>::convertToString(id);
	}

	// Returns used sub-entities to the pool.
	void AdornRbxGfx::releaseSubEntities()
	{
		for (int i = 0; i < static_cast<int>(usedSubEntities.size()); ++i)
			freeSubEntities.push_back(usedSubEntities[i]);
		usedSubEntities.clear();
	}

	TextureProxyBaseRef AdornRbxGfx::createTextureProxy(const std::string& filename)
	{
		return new RenderNew::TextureProxy(filename);
	}

	static Ogre::MeshPtr adornCylinderMesh;
	static std::string adornMeshSuffix("c01adorn");

	// Packs a radius and center into a shader vector.
	static inline void setSphereParam(Ogre::Vector4& p, float r, const Ogre::Vector3& c)
	{
		p.x = r;
		p.y = c.x;
		p.z = c.y;
		p.w = c.z;
	}

	static inline Ogre::SceneManager* cylSceneManager(Ogre::VisualEngine* e)
	{
		return e->getSceneManager();
	}

	// Draws a cylinder along the X axis if visible.
	void AdornRbxGfx::cylinderAlongX(
	    float radius, float length, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
	{
		const Ogre::Vector3& position = reinterpret_cast<const Ogre::Vector3&>(objectToWorld.translation);
		Ogre::Sphere bounds(Ogre::Vector3(length * 0.5f + position.x, position.y, position.z),
		    (radius > length ? radius * 1.4f : length * 1.4f));
		if (!visualEngine->camera->isVisible(bounds, 0))
			return;
		setColorMaterial(solidColor, 0);
		Ogre::RbxAdornState state;
		if (adornCylinderMesh.isNull())
		{
			Ogre::ManualObject* object =
			    state.cylinder(cylSceneManager(visualEngine), "cyl" + uniqueName(), NULL, 1.0f, 1.0f, 1.0f, 12, 1);
			state.setOffset(Ogre::Vector3(0, 0, 1));
			state.disk(cylSceneManager(visualEngine), "dsk" + uniqueName(), object, 0.0f, 1.0f, 12, 1);
			state.setOffset(Ogre::Vector3(0, 0, 0));
			state.orientation = Ogre::RbxAdornState::Inside;
			state.disk(cylSceneManager(visualEngine), "dsk" + uniqueName(), object, 0.0f, 1.0f, 12, 1);
			object->setMaterialName(0, textureMaterial->getName());
			object->setMaterialName(1, textureMaterial->getName());
			object->setMaterialName(2, textureMaterial->getName());
			adornCylinderMesh = object->convertToMesh(cylSceneManager(visualEngine)->getName() + adornMeshSuffix,
			    Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
			Ogre::Mesh* mesh = adornCylinderMesh.getPointer();
			float meshRadius = adornCylinderMesh->getBoundingSphereRadius();
			Ogre::Vector4 parameter;
			setSphereParam(parameter, meshRadius, mesh->getBounds().getCenter());
			for (int i = 0; i < adornCylinderMesh->getNumSubMeshes(); ++i)
				renderNode->setSphere(adornCylinderMesh->getSubMesh(static_cast<unsigned short>(i)),
				    reinterpret_cast<const Ogre::Sphere&>(parameter));
		}
		Ogre::Matrix4 world;
		{
			Ogre::Quaternion orientation(1, 0, 0, 0);
			orientation.FromRotationMatrix(reinterpret_cast<const Ogre::Matrix3&>(objectToWorld.rotation));
			world.makeTransform(position, Ogre::Vector3(1, 1, 1), orientation);
		}
		Ogre::Matrix4 local;
		local.makeTransform(Ogre::Vector3(length * -0.5f, 0, 0), Ogre::Vector3(radius, radius, length),
		    Ogre::Quaternion(Ogre::Radian(Ogre::Degree(90)), Ogre::Vector3(0, 1, 0)));
		{
			Ogre::Matrix4 transform = world.concatenate(local);
			addMesh(adornCylinderMesh, transform, textureMaterial);
		}
	}

	std::string explosionMaterialScript = "material explosion/explosionMatl\n"
	                                      "{\n"
	                                      "\ttechnique\n"
	                                      "\t{\n"
	                                      "\t\tpass\n"
	                                      "\t\t{\n"
	                                      "\t\t\tlighting off\n"
	                                      "\t\t\tdepth_write off\n"
	                                      "\t\t\tscene_blend add\n"
	                                      "\n"
	                                      "\t\t\ttexture_unit\n"
	                                      "\t\t\t{\n"
	                                      "\t\t\t\ttexture explosion.png\n"
	                                      "\t\t\t\tcolour_op modulate\n"
	                                      "\t\t\t}\n"
	                                      "\t\t}\n"
	                                      "\t}\n"
	                                      "}\n";
	std::string explosionParticleScript = "explosion/explosion1\n"
	                                      "{\n"
	                                      "\tquota\t400\n"
	                                      "\tmaterial\texplosion/explosionMatl\n"
	                                      "\tparticle_width\t5\n"
	                                      "\tparticle_height\t5\n"
	                                      "\tcull_each\tfalse\n"
	                                      "\trenderer\tbillboard\n"
	                                      "\tsorted\tfalse\n"
	                                      "\tlocal_space\tfalse\n"
	                                      "\titeration_interval\t0\n"
	                                      "\tnonvisible_update_timeout\t0\n"
	                                      "\tbillboard_type\tpoint\n"
	                                      "\tbillboard_origin\tcenter\n"
	                                      "\tbillboard_rotation_type\tvertex\n"
	                                      "\tcommon_up_vector\t0 1 0\n"
	                                      "\tpoint_rendering\tfalse\n"
	                                      "\taccurate_facing\tfalse\n"
	                                      "\n"
	                                      "\temitter Point\n"
	                                      "\t{\n"
	                                      "\t\tangle\t180\n"
	                                      "\t\tcolour\t0.3 0.3 0.3 .6\n"
	                                      "\t\tcolour_range_start\t0.25 0.25 0.25 1\n"
	                                      "\t\tcolour_range_end\t0.5 0.5 0.5 1\n"
	                                      "\t\tdirection\t0 -1 0\n"
	                                      "\t\temission_rate\t20000\n"
	                                      "\t\tposition\t0 0 0\n"
	                                      "\t\tvelocity\t30\n"
	                                      "\t\tvelocity_min\t20\n"
	                                      "\t\tvelocity_max\t30\n"
	                                      "\t\ttime_to_live\t0.3\n"
	                                      "\t\ttime_to_live_min\t0.25\n"
	                                      "\t\ttime_to_live_max\t0.35\n"
	                                      "\t\tduration\t1.2\n"
	                                      "\t\tduration_min\t1.2\n"
	                                      "\t\tduration_max\t1.2\n"
	                                      "\t\trepeat_delay\t10000\n"
	                                      "\t\trepeat_delay_min\t10000\n"
	                                      "\t\trepeat_delay_max\t10000\n"
	                                      "\t}\n"
	                                      "\n"
	                                      "\taffector DeflectorPlane\n"
	                                      "\t{\n"
	                                      "\t\tplane_point\t0 0 0\n"
	                                      "\t\tplane_normal\t0 1 0\n"
	                                      "\t\tbounce\t0\n"
	                                      "\t}\n"
	                                      "\n"
	                                      "\taffector DirectionRandomiser\n"
	                                      "\t{\n"
	                                      "\t\trandomness\t0\n"
	                                      "\t\tscope\t1\n"
	                                      "\t\tkeep_velocity\tfalse\n"
	                                      "\t}\n"
	                                      "}\n";
	Ogre::MaterialPtr explosionMaterial;

	// Scales explosion particle count, speed and duration.
	// atoi("1.2") is 1, so the duration starts from 1 second, not the script's 1.2.
	static __forceinline void explosionParameters(
	    Ogre::ParticleSystem* system, Ogre::ParticleEmitter* emitter, float scale)
	{
		system->setParticleQuota(static_cast<unsigned>(static_cast<float>(atoi("400")) * scale));
		float minVelocity = static_cast<float>(pow(static_cast<double>(scale), static_cast<double>(0.333333343f)));
		emitter->setMinParticleVelocity(atoi("20") * minVelocity);
		float maxVelocity = static_cast<float>(pow(static_cast<double>(scale), static_cast<double>(0.333333343f)));
		emitter->setMaxParticleVelocity(atoi("30") * maxVelocity);
		emitter->setMinDuration(atoi("1.2") + (scale - 1.0f) * 0.4f);
		emitter->setMaxDuration(atoi("1.2") + (scale - 1.0f) * 0.4f);
	}

	// Creates or updates an explosion particle effect.
	void AdornRbxGfx::explosion(const G3D::Sphere& sphere, const G3D::Color4&, const G3D::Color4&)
	{
		Ogre::SceneNode* node;
		{
			const Ogre::Matrix3& rotation = reinterpret_cast<const Ogre::Matrix3&>(objectToWorld.rotation);
			Ogre::Quaternion orientation(1, 0, 0, 0);
			orientation.FromRotationMatrix(rotation);
			node = rootNode->createChildSceneNode(
			    reinterpret_cast<const Ogre::Vector3&>(objectToWorld.translation), orientation);
		}
		Ogre::Vector3 position;
		position = node->getPosition();
		char name[64];
		_snprintf(name, 64, "%.3f %.3f %.3f", position.x, position.y, position.z);
		Ogre::LogManager::getSingleton().logMessage(
		    Ogre::String("RBX expl ") + " r=" + Ogre::StringConverter::toString(sphere.radius));
		typedef std::map<Ogre::String, Ogre::SceneNode*> Cache;
		if (explosions.find(name) != explosions.end())
		{
			Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(explosions[name]->getAttachedObject(0));
			if (system->getNumParticles())
				return;
			Ogre::ParticleEmitter* emitter = system->getEmitter(0);
			explosionParameters(system, emitter, 1.0f);
			emitter->setEnabled(false);
			explosions.erase(explosions.find(name));
			return;
		}
		std::vector<Cache::iterator> retired;
		Cache::iterator it;
		for (it = explosions.begin(); it != explosions.end(); ++it)
			if (!static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0))->getNumParticles())
				retired.push_back(it);
		for (unsigned i = 0; i < retired.size(); ++i)
		{
			Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(retired[i]->second->getAttachedObject(0));
			Ogre::ParticleEmitter* emitter = system->getEmitter(0);
			emitter->setEnabled(false);
			explosions.erase(retired[i]);
			Ogre::LogManager::getSingleton().logMessage("RBX retired " + system->getName());
			explosionParameters(system, emitter, 1.0f);
		}
		float scale = sphere.radius * 0.25f;
		if (scale > 3.0f)
			scale = 3.0f;
		std::vector<Ogre::SceneNode*>& nodePool = explosionNodes;
		unsigned index;
		Ogre::SceneNode* selected;
		for (index = 0; index < nodePool.size(); ++index)
		{
			if (!static_cast<Ogre::ParticleSystem*>(nodePool[index]->getAttachedObject(0))->getEmitter(0)->getEnabled())
			{
				selected = nodePool[index];
				explosions[name] = selected;
				selected->setPosition(position.x, position.y, position.z);
				Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(selected->getAttachedObject(0));
				Ogre::ParticleEmitter* emitter = system->getEmitter(0);
				explosionParameters(system, emitter, scale);
				emitter->setEnabled(true);
				system->_update(0.001f);
				Ogre::LogManager::getSingleton().logMessage("RBX use " + system->getName());
				break;
			}
		}
		if (index == nodePool.size())
		{
			if (!Ogre::MaterialManager::getSingleton().resourceExists("explosion/explosionMatl"))
			{
				Ogre::DataStreamPtr script(new Ogre::MemoryDataStream(
				    const_cast<char*>(explosionMaterialScript.c_str()), explosionMaterialScript.size() + 1, false));
				Ogre::MaterialManager::getSingleton().parseScript(script, "General");
				explosionMaterial = Ogre::MaterialManager::getSingleton().getByName("explosion/explosionMatl");
				explosionMaterial->getTechnique(0)->getPass(0)->getTextureUnitState(0)->setTextureName(
				    LDraw2Lua::resolveMapPath("textures\\explosion.png"), Ogre::TEX_TYPE_2D);
				if (!Ogre::ParticleSystemManager::getSingleton().getTemplate("explosion/explosion1"))
				{
					Ogre::DataStreamPtr particles(new Ogre::MemoryDataStream(
					    const_cast<char*>(explosionParticleScript.c_str()), explosionParticleScript.size() + 1, false));
					Ogre::ParticleSystemManager::getSingleton().parseScript(particles, "General");
				}
			}
			if (!explosionRoot)
			{
				explosionRoot = visualEngine->getSceneManager()->getRootSceneNode()->createChildSceneNode(
				    visualEngine->getSceneManager()->getName() + "rbxexpl");
			}
			Ogre::ParticleSystem* system;
			{
				Ogre::String templateName("explosion/explosion1");
				Ogre::SceneManager* receiver = visualEngine->getSceneManager();
				system = receiver->createParticleSystem(
				    visualEngine->getSceneManager()->getName() + "expl" + Ogre::StringConverter::toString(index),
				    templateName);
			}
			if (!system)
			{
				Ogre::LogManager::getSingleton().logMessage("RBX Error creating psys");
				return;
			}
			Ogre::ParticleEmitter* emitter = system->getEmitter(0);
			explosionParameters(system, emitter, scale);
			selected = explosionRoot->createChildSceneNode();
			selected->attachObject(system);
			nodePool.push_back(selected);
			explosions[name] = selected;
			Ogre::LogManager::getSingleton().logMessage("RBX created " + system->getName());
		}
		selected->setPosition(position.x, position.y, position.z);
	}

	// Adds one vertex of the unit quad, which lies in the YZ plane and faces X.
	// INFERRED: a helper, because the compiler stops inlining in quad() as early as shipped only with these extra calls.
	static __forceinline void quadVertex(Ogre::ManualObject* object, float y, float z, int index)
	{
		object->position(0, y, z);
		object->normal(Ogre::Vector3(1, 0, 0));
		object->index(index);
	}

	static Ogre::MeshPtr adornQuadMesh;
	static std::string adornQuadSuffix("q0adorn");

	// Draws a quad facing X, skipping it when off screen or too far away.
	void AdornRbxGfx::quad(const G3D::Vector3& v0, const G3D::Vector3& v1, const G3D::Vector3& v2,
	    const G3D::Vector3& v3, const G3D::Color4& color)
	{
		float y = v0.y - v2.y;
		float z = v0.z - v2.z;
		if (y < 0)
			y = -y;
		if (z < 0)
			z = -z;
		float extent = y > z ? y : z;
		Ogre::Vector3 center(v0.x, (v1.y + v3.y + v2.y + v0.y) * 0.25f, (v1.z + v3.z + v0.z + v2.z) * 0.25f);
		const Ogre::Vector3& position = reinterpret_cast<const Ogre::Vector3&>(objectToWorld.translation);
		Ogre::Sphere bounds(position + center, extent * 1.4f);
		Ogre::Vector3 delta = position - visualEngine->getCamera()->getDerivedPosition();
		if (!visualEngine->getCamera()->isVisible(bounds, 0))
			return;
		if (delta.squaredLength() > extent * extent * 3600.0f)
			return;
		setColorMaterial(color, 0);
		if (!(v0.x == v1.x && v1.x == v2.x && v2.x == v3.x))
			throw std::runtime_error("Bad: quad not handled");
		if (adornQuadMesh.isNull())
		{
			Ogre::ManualObject* object = cylSceneManager(visualEngine)->createManualObject("ln" + uniqueName());
			object->begin("", Ogre::RenderOperation::OT_TRIANGLE_LIST);
			quadVertex(object, 0.5f, 0.5f, 0);
			quadVertex(object, -0.5f, 0.5f, 1);
			quadVertex(object, -0.5f, -0.5f, 2);
			quadVertex(object, 0.5f, 0.5f, 3);
			quadVertex(object, -0.5f, -0.5f, 4);
			quadVertex(object, 0.5f, -0.5f, 5);
			object->end();
			adornQuadMesh = object->convertToMesh(cylSceneManager(visualEngine)->getName() + adornQuadSuffix,
			    Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
			Ogre::Mesh* mesh = adornQuadMesh.getPointer();
			Ogre::Sphere meshBounds(mesh->getBounds().getCenter(), mesh->getBoundingSphereRadius());
			renderNode->setSphere(adornQuadMesh->getSubMesh(0), meshBounds);
		}
		Ogre::Matrix4 world;
		getObjectToWorld(world);
		Ogre::Matrix4 local;
		local.makeTransform(center, Ogre::Vector3(1, v2.y - v0.y, v2.z - v0.z), Ogre::Quaternion(1, 0, 0, 0));
		world = world * local;
		addMesh(adornQuadMesh, world, textureMaterial);
	}

	// Draws a thin cylinder along a ray.
	void AdornRbxGfx::ray(const G3D::Ray& value, const G3D::Color4& color, float)
	{
		setColorMaterial(color, 0);
		Ogre::RbxAdornState unusedQuadric;
		std::string key("ray0001");
		Ogre::MeshPtr mesh = getMesh(key);
		if (mesh.isNull())
		{
			Ogre::RbxAdornState quadric;
			Ogre::ManualObject* object =
			    quadric.cylinder(cylSceneManager(visualEngine), uniqueName(), 0, 0.05f, 0.05f, 1, 12, 1);
			quadric.setOffset(Ogre::Vector3(0, 0, 1));
			quadric.cylinder(cylSceneManager(visualEngine), uniqueName(), object, 0.15f, 0, 0.3f, 12, 1);
			quadric.orientation = Ogre::RbxAdornState::Inside;
			quadric.disk(cylSceneManager(visualEngine), uniqueName(), object, 0, 0.15f, 12, 1);
			quadric.setOffset(Ogre::Vector3(0, 0, 0));
			quadric.disk(cylSceneManager(visualEngine), uniqueName(), object, 0, 0.05f, 12, 1);
			for (int i = 0; i < 4; ++i)
				object->setMaterialName(i, textureMaterial->getName());
			mesh = object->convertToMesh(
			    cylSceneManager(visualEngine)->getName() + "amsh" + Ogre::StringConverter::toString(meshes.size()),
			    Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
			meshes[key] = mesh;
			Ogre::Mesh* rawMesh = mesh.getPointer();
			float radius = rawMesh->getBoundingSphereRadius();
			Ogre::Sphere parameter(rawMesh->getBounds().getCenter(), radius);
			for (int i = 0; i < mesh->getNumSubMeshes(); ++i)
			{
				renderNode->setSphere(mesh->getSubMesh(static_cast<unsigned short>(i)), parameter);
			}
		}
		float length = std::sqrt(value.direction.x * value.direction.x + value.direction.y * value.direction.y +
		                   value.direction.z * value.direction.z) *
		    (1.0f / 1.3f); // the arrow built above is 1.3 units long
		Ogre::Quaternion rotation = Ogre::Vector3(0, 0, 1).getRotationTo(
		    Ogre::Vector3(value.direction.x, value.direction.y, value.direction.z), Ogre::Vector3::ZERO);
		Ogre::Matrix4 world;
		getObjectToWorld(world, Ogre::Vector3(value.origin.x, value.origin.y, value.origin.z),
		    Ogre::Vector3(length * 0.5f, length * 0.5f, length), rotation);
		addMesh(mesh, world, textureMaterial);
	}

	static inline Ogre::ManualObject* emitUnitSphere(
	    Ogre::SceneManager* scene, const std::string& name, Ogre::RbxAdornState& quadric)
	{
		return quadric.sphere(scene, name, 0, 1, 17, 17);
	}

	// Draws a sphere using a shared unit sphere mesh.
	void AdornRbxGfx::sphere(const G3D::Sphere& value, const G3D::Color4& color, const G3D::Color4&)
	{
		Ogre::RbxAdornState quadric;
		int section = 0;
		setColorMaterial(G3D::Color4(color.r * 0.8f, color.g * 0.8f, color.b * 0.8f, color.a * 0.8f), 0);
		std::string key("sph0001");
		Ogre::MeshPtr mesh = getMesh(key);
		if (mesh.isNull())
		{
			Ogre::ManualObject* object = emitUnitSphere(visualEngine->getSceneManager(), "sph" + uniqueName(), quadric);
			for (; section < static_cast<int>(object->getNumSections()); ++section)
				object->setMaterialName(section, textureMaterial->getName());
			mesh = object->convertToMesh(
			    visualEngine->getSceneManager()->getName() + "smsh" + Ogre::StringConverter::toString(meshes.size()),
			    Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
			meshes[key] = mesh;
			Ogre::Mesh* sphereMesh = mesh.getPointer();
			float radius = sphereMesh->getBoundingSphereRadius();
			Ogre::Sphere parameter(sphereMesh->getBounds().getCenter(), radius);
			for (int i = 0; i < mesh->getNumSubMeshes(); ++i)
			{
				renderNode->setSphere(mesh->getSubMesh(static_cast<unsigned short>(i)), parameter);
			}
		}
		Ogre::Matrix4 world;
		getObjectToWorld(world, Ogre::Vector3(value.center.x, value.center.y, value.center.z),
		    Ogre::Vector3(value.radius, value.radius, value.radius), Ogre::Quaternion(1, 0, 0, 0));
		addMesh(mesh, world, textureMaterial);
	}

	// Returns the cached mesh with the given name, or a null pointer.
	// INFERRED: the method name; the signature is from the call sites.
	Ogre::MeshPtr AdornRbxGfx::getMesh(std::string name)
	{
		std::map<std::string, Ogre::MeshPtr>::iterator it;
		it = meshes.find(name);
		if (it != meshes.end())
			return it->second;
		return Ogre::MeshPtr();
	}

	G3D::Vector2 AdornRbxGfx::get2DStringBounds(const std::string& s, double size, Spacing spacing) const
	{
		G3D::Vector2 bounds = font2d->get2DStringBounds(s, size, (Ogre::RbxFont::Spacing)spacing);
		return G3D::Vector2(bounds.x, bounds.y);
	}

	// Caches a mesh by name with its bounds.
	void AdornRbxGfx::registerMesh(const std::string& name, const Ogre::MeshPtr& mesh)
	{
		meshes[name] = mesh;
		Ogre::Sphere bounds(mesh->getBounds().getCenter(), mesh->getBoundingSphereRadius());
		for (int i = 0; i < static_cast<int>(mesh->getNumSubMeshes()); ++i)
			renderNode->setSphere(mesh->getSubMesh(i), bounds);
	}

	// INFERRED: name; counter behind the "a3dr%d" / "loff%d" names (post-increment, then loff uses counter - 1).
	int adornNodeCounter;

	// Loads the fonts and creates the scene nodes used for adornments.
	AdornRbxGfx::AdornRbxGfx(Ogre::VisualEngine* context) : texture2d(""), explosionRoot(0), sparkleRoot(0)
	{
		visualEngine = context;
		if (font2d.isNull())
		{
			try
			{
				font2d = Ogre::RbxFont::fromFile(LDraw2Lua::resolveMapPath("Fonts\\comics.fnt"));
			}
			catch (std::exception&)
			{
			}
		}

		char name[8];
		_snprintf(name, 8, "a3dr%d", adornNodeCounter++);
		rootNode = visualEngine->getSceneManager()->createSceneNode(name);
		visualEngine->getSceneManager()->getRootSceneNode()->addChild(rootNode);

		renderNode = new Ogre::RbxSceneNode(context->getSceneManager(), std::string(name) + "opt");
		visualEngine->getSceneManager()->getRootSceneNode()->addChild(renderNode);

		entity = new Ogre::RbxEntity();
		entity->mVisibilityCulling = false;
		entity->mRecordHistory = false;
		Ogre::VisualEngine* engine = visualEngine;
		entity->setFrameHistory(&engine->frameHistory);
		renderNode->attachObject(entity);

		Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName("rbxdummymesh");
		if (mesh.isNull())
			mesh = Ogre::MeshManager::getSingleton().createOrRetrieve("rbxdummymesh", "General").first;
		entity->setMesh(mesh);

		_snprintf(name, 8, "loff%d", adornNodeCounter - 1);
		solidMaterial = Ogre::MaterialManager::getSingleton().create(name, "General");
		solidMaterial->setLightingEnabled(false);
	}
}

#include <AppDraw/HitTest.h>
#include "G3D/CollisionDetection.h"
#include "G3D/AABox.h"
#include "G3D/Capsule.h"
#include "G3D/Sphere.h"

namespace RBX
{
	// Returns a handle radius that grows with distance so it stays clickable.
	float HitTest::distanceToHandleRadius(const G3D::Vector3& origin, const G3D::Vector3& point)
	{
		float distance = (origin - point).magnitude();
		float radius = 0.5f;
		if (distance > 0.5f / (3.14f / 180.0f))
			radius = distance * (3.14f / 180.0f);
		return radius;
	}

	// Tests a ray against a box part.
	bool HitTest::hitTestBox(
	    const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		G3D::Vector3 halfRealSize = part.gridSize * gridToReal * 0.5;
		return G3D::CollisionDetection::collisionLocationForMovingPointFixedAABox(rayInPartCoords.origin,
		    rayInPartCoords.direction, G3D::AABox(-halfRealSize, halfRealSize), hitPointInPartCoords);
	}

	// Tests a ray against a ball part.
	bool HitTest::hitTestBall(
	    const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		float radius = part.gridSize.x * gridToReal * 0.5;
		return G3D::CollisionDetection::collisionTimeForMovingPointFixedSphere(rayInPartCoords.origin,
		           rayInPartCoords.direction, G3D::Sphere(G3D::Vector3::ZERO3, radius),
		           hitPointInPartCoords) != G3D::inf();
	}

	// Tests a ray against a cylinder part.
	bool HitTest::hitTestCylinder(
	    const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		float radius = part.gridSize.z * gridToReal * 0.5;
		G3D::Vector3 p0(part.gridSize.x * gridToReal * 0.5, 0, 0);
		return G3D::CollisionDetection::collisionTimeForMovingPointFixedCapsule(rayInPartCoords.origin,
		           rayInPartCoords.direction, G3D::Capsule(G3D::Vector3::ZERO3, p0, radius),
		           hitPointInPartCoords) != G3D::inf();
	}

	// Runs the hit test matching the part's shape.
	bool HitTest::hitTest(
	    const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		switch (part.type)
		{
		case Part::BALL_PART:
			return hitTestBall(part, rayInPartCoords, hitPointInPartCoords, gridToReal);

		case Part::BLOCK_PART:
			return hitTestBox(part, rayInPartCoords, hitPointInPartCoords, gridToReal);

		case Part::CYLINDER_PART:
			return hitTestCylinder(part, rayInPartCoords, hitPointInPartCoords, gridToReal);
		}

		return false;
	}
}

#include "AppDraw/Textures.h"

namespace RBX
{
	extern ContentProvider* guiContentProvider;

	// Returns a texture proxy for a content id, or null if loading fails.
	TextureProxyBaseRef Textures::getTextureProxy(Adorn* adorn, const ContentId& id)
	{
		try
		{
			std::string fileName = guiContentProvider->getFile(id);
			return adorn->createTextureProxy(fileName);
		}
		catch (std::exception&)
		{
			return NULL;
		}
	}
}

#include "AppDraw/Fonts.h"
#include "ContentPaths.h"

namespace RBX
{
	G3D::GFontRef Fonts::fontRef;

	// Loads the Comics font on first use and returns it, ignoring load errors.
	G3D::GFontRef Fonts::getFont()
	{
		if (fontRef.isNull())
		{
			try
			{
				fontRef = G3D::GFont::fromFile(LDraw2Lua::resolveMapPath("Fonts\\comics.fnt"));
			}
			catch (std::exception&)
			{
			}
		}

		return fontRef;
	}
}
