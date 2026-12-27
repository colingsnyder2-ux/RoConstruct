// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RbxGraphics/AdornRbxGfx2008.h"
#include "OgreRbx/VisualEngine2008.h"
#include "OgreRbx/VRbxFont2008.h"
#include <OgreViewport.h>
#include "OgreRbxNode/RbxSceneNode2008.h"
#include "OgreRbx/RbxEntity2008.h"
#include "AppUnit67C_2008/RbxSubEntity2008.h"
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreParticleSystem.h>
#include <OgreParticleEmitter.h>
#include <math.h>
#include <GLG3D/Texture.h>
#include <OgreTextureManager.h>
#include <OgreTexture.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>
#include <stdio.h>
#include <OgreManualObject.h>
#include <OgreMesh.h>
#include <OgreSubMesh.h>
#include <OgreStringConverter.h>
#include <OgreResourceGroupManager.h>
#include <OgreSphere.h>
#include "OgreRbx/RbxAdornState2008.h"
#include "CRobloxView.h"
#include "v8datamodel/DataModel.h"
#include "RenderLib/ViewNew2008.h"
#include "OgreRbxNode/TwoDManager2008.h"
#include <OgreQuaternion.h>
#include <OgreMatrix4.h>
#include <new>
#include <OgreParticleSystemManager.h>
#include <OgreTextureUnitState.h>
#include <OgreLogManager.h>
#include <OgreDataStream.h>
#include <stdlib.h>
#include <cmath>
#include <G3D/Sphere.h>
#include <OgreColourValue.h>
#include <OgreCamera.h>
#include <stdexcept>
#include "leaves2008/IndexBox2008.h"
#include <OgreMatrix3.h>
#include <OgreVector3.h>
#include "util/Utilities.h"
#include "RenderLib/TextureProxy2008.h"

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

	G3D::Vector2 AdornRbxGfx::drawFont2D(const std::string& s, const G3D::Vector2& pos2d, double size,
	    const G3D::Color4& color, const G3D::Color4& outline, XAlign xalign, YAlign yalign, Spacing spacing) const
	{
		G3D::Vector2 pos(pos2d.x, (getHeight() - 1) - pos2d.y);
		G3D::Vector2 bounds = font2d->draw2D(visualEngine, s, pos, size, color, outline, (Ogre::RbxFont::XAlign)xalign,
		    (Ogre::RbxFont::YAlign)yalign, (Ogre::RbxFont::Spacing)spacing);
		return G3D::Vector2(bounds.x, bounds.y);
	}

	AdornRbxGfx::~AdornRbxGfx()
	{
		Ogre::SceneManager* sm;
		meshes.clear();
		Ogre::SceneNode* root = visualEngine->sceneManager->getRootSceneNode();
		root->removeAndDestroyChild(rootNode->getName());
		visualEngine->sceneManager->getRootSceneNode()->removeChild(renderNode);
		delete renderNode;
		delete entity;
		for (int i = 0; i < (int)freeSubEntities.size(); ++i)
			delete freeSubEntities[i];
		for (int i = 0; i < (int)usedSubEntities.size(); ++i)
			delete usedSubEntities[i];
		for (int i = 0; i < (int)explosionNodes.size(); ++i)
		{
			Ogre::ParticleSystem* e = static_cast<Ogre::ParticleSystem*>(explosionNodes[i]->getAttachedObject(0));
			sm = visualEngine->sceneManager;
			sm->destroyParticleSystem(e->getName());
			sm = visualEngine->sceneManager;
			sm->destroySceneNode(explosionNodes[i]->getName());
		}
		if (explosionRoot)
		{
			sm = visualEngine->sceneManager;
			sm->destroySceneNode(explosionRoot->getName());
		}
		for (int i = 0; i < (int)sparkleNodes.size(); ++i)
		{
			Ogre::ParticleSystem* e = static_cast<Ogre::ParticleSystem*>(sparkleNodes[i]->getAttachedObject(0));
			sm = visualEngine->sceneManager;
			sm->destroyParticleSystem(e->getName());
			sm = visualEngine->sceneManager;
			sm->destroySceneNode(sparkleNodes[i]->getName());
		}
		if (sparkleRoot)
		{
			sm = visualEngine->sceneManager;
			sm->destroySceneNode(sparkleRoot->getName());
		}
		explosionNodes.clear();
		explosions.clear();
		sparkleNodes.clear();
		sparkles.clear();
	}

	G3D::Rect2D AdornRbxGfx::getTextureSize(TextureProxyBaseRef _texture) const
	{
		_texture->resolve(reinterpret_cast<G3D::RenderDevice*>(visualEngine));
		Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().getByName(_texture->filename);
		size_t width = texture->getWidth();
		size_t height = texture->getHeight();
		return G3D::Rect2D(G3D::Vector2(width, height));
	}

	void AdornRbxGfx::prepareRenderPass()
	{
		DWORD videoMemory = Ogre::getVideoMemory();
		int maxParticles = 10000;
		if (videoMemory < 60000000)
			maxParticles = 5000;
		else if (videoMemory > 300000000)
			maxParticles = 12000;

		particleCount = 0;
		for (std::map<std::string, Ogre::SceneNode*>::const_iterator it = explosions.begin(); it != explosions.end();
		    ++it)
			particleCount += static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0))->getParticleQuota();
		for (std::map<std::string, Ogre::SceneNode*>::const_iterator it = sparkles.begin(); it != sparkles.end(); ++it)
			particleCount += static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0))->getParticleQuota();

		if (particleCount > maxParticles)
		{
			float scale = (float)maxParticles / particleCount;
			for (std::map<std::string, Ogre::SceneNode*>::const_iterator it = explosions.begin();
			    it != explosions.end(); ++it)
			{
				Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0));
				Ogre::ParticleEmitter* emitter = system->getEmitter(0);
				int quota = system->getParticleQuota();
				float minVelocity = emitter->getMinParticleVelocity();
				float maxVelocity = emitter->getMaxParticleVelocity();
				float duration = emitter->getDuration();
				system->setParticleQuota((size_t)(quota * scale));
				float velocityScale = pow(scale, 1.0f / 3.0f);
				emitter->setMinParticleVelocity(velocityScale * minVelocity);
				emitter->setMaxParticleVelocity(velocityScale * maxVelocity);
				duration = (scale - 1.0f) * 0.4f + duration;
				emitter->setMinDuration(duration);
				emitter->setMaxDuration(duration);
			}
			for (std::map<std::string, Ogre::SceneNode*>::const_iterator it = sparkles.begin(); it != sparkles.end();
			    ++it)
			{
				Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0));
				system->getEmitter(0);
				system->setParticleQuota(1);
			}
			particleCount = maxParticles;
		}
	}

	void AdornRbxGfx::addMesh(
	    const Ogre::MeshPtr& mesh, const Ogre::Matrix4& transform, const Ogre::MaterialPtr& material)
	{
		for (int i = 0; i < mesh->getNumSubMeshes(); ++i)
		{
			Ogre::RbxSubEntity* subEntity = allocateSubEntity();
			subEntity->setSubMesh(mesh->getSubMesh(i));
			subEntity->mTransform = transform;
			subEntity->setMaterial(material);
			entity->func_0067da50(subEntity);
		}
	}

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
}

// INFERRED: name attachRbxGfxAdorn (CRobloxView.h); member form of AutoRecover_0045b3a0.cpp (was extern "C" fn_0045b3a0).

void CRobloxWnd::attachRbxGfxAdorn()
{
	RBX::ViewBase* view = new RBX::ViewNew::ViewRbxGfx(dataModelPtr);
	slot_b0.reset(
	    view); // INFERRED: slot_b0/slot_b4 are std::auto_ptr in CRobloxView.h; reset() is the compare/delete/store sequence

	RBX::AdornRbxGfx* adorn = new RBX::AdornRbxGfx(visualEngine);
	slot_b4.reset(adorn);
}

namespace RBX
{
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

	G3D::Rect2D AdornRbxGfx::getViewport() const
	{
		Ogre::Viewport* viewport = visualEngine->viewport;
		return G3D::Rect2D::xywh(viewport->getActualLeft(), viewport->getActualTop(), viewport->getActualWidth(),
		    viewport->getActualHeight());
	}

	void AdornRbxGfx::finishRenderPass()
	{
		rootNode->removeAndDestroyAllChildren();
		visualEngine->sceneManager->destroyAllManualObjects();
		nameCounter = 0;
		entity->func_0067d3d0();
		releaseSubEntities();
	}

	namespace
	{
		void registerBounds(Ogre::MeshPtr& mesh, Ogre::RbxSceneNode* node)
		{
			Ogre::Sphere bounds(mesh->getBounds().getCenter(), mesh->getBoundingSphereRadius());
			for (int i = 0; i < (int)mesh->getNumSubMeshes(); ++i)
				node->setSphere(mesh->getSubMesh(i), bounds);
		}
	}

	class AdornRbxGfx;

// INFERRED: no header for AdornRbxGfx was provided, so the destructor body at 0x00673a90

// INFERRED: this is the compiler-generated scalar deleting destructor of RBX::AdornRbxGfx, so it is written as a plain function with the flags dword (bit 0 = also delete).

	extern Ogre::SharedPtr<Ogre::RbxFont> font2d;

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
	// INFERRED: 006784d0 (Vector3) / 006784f0 (ColourValue) converters, cdecl by-value returns (see RenderSceneNew2008.cpp).
	Vector3 toVector3(const G3D::Vector3& vector);
	ColourValue toColourValue(const G3D::Color4& color);
}

namespace RBX
{
	void AdornRbxGfx::box(const G3D::AABox& box, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
	{
		IndexBox indexBox(G3D::Vector3(-1.0f, -1.0f, -1.0f), G3D::Vector3(1.0f, 1.0f, 1.0f));

		char key[64];
		_snprintf(key, sizeof(key), "c%d%d%d", (int)(solidColor.r * 255.0f), (int)(solidColor.g * 255.0f),
		    (int)(solidColor.b * 255.0f));
		Ogre::MeshPtr mesh = getMesh(std::string(key));
		if (mesh.isNull())
		{
			Ogre::SceneManager* manager = visualEngine->sceneManager;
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
			    visualEngine->sceneManager->getName() + "bmsh" + Ogre::StringConverter::toString(meshes.size()),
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
}

template class std::_Tree<std::_Tmap_traits<std::string, Ogre::MeshPtr, std::less<std::string>,
    std::allocator<std::pair<const std::string, Ogre::MeshPtr> >, false> >;
template class std::_Tree<std::_Tmap_traits<std::string, Ogre::SceneNode*, std::less<std::string>,
    std::allocator<std::pair<const std::string, Ogre::SceneNode*> >, false> >;

namespace RBX
{
	int nameCounter; // global 0097da58: external linkage (AdornRbxGfx2d.cpp finishRenderPass is exact only so)

	void AdornRbxGfx::setObjectToWorldMatrix(const G3D::CoordinateFrame& c)
	{
		objectToWorld = c;
	}

	void AdornRbxGfx::setColor(const G3D::Color4& color) {}

	void AdornRbxGfx::lineSegment(const G3D::LineSegment& lineSegment, const G3D::Color4& color, float scale) {}

	void AdornRbxGfx::axes(const G3D::Color4& xColor, const G3D::Color4& yColor, const G3D::Color4& zColor, float scale)
	{
	}

	// G3D::Matrix3 / Vector3 and Ogre::Matrix3 / Vector3 share their float layout; the original passes the addresses of
	// objectToWorld.rotation (+0x114) and .translation (+0x138) straight to the Ogre calls.
	void AdornRbxGfx::getObjectToWorld(Ogre::Matrix4& transform, const Ogre::Vector3& offset,
	    const Ogre::Vector3& scale, const Ogre::Quaternion& rotation)
	{
		Ogre::Quaternion q;
		q.FromRotationMatrix(reinterpret_cast<const Ogre::Matrix3&>(objectToWorld.rotation));
		q = q * rotation;
		transform.makeTransform(offset + reinterpret_cast<const Ogre::Vector3&>(objectToWorld.translation), scale, q);
	}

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

	void AdornRbxGfx::releaseSubEntities()
	{
		for (int i = 0; i < (int)usedSubEntities.size(); ++i)
			freeSubEntities.push_back(usedSubEntities[i]);
		usedSubEntities.clear();
	}

	TextureProxyBaseRef AdornRbxGfx::createTextureProxy(const std::string& filename)
	{
		return new RenderNew::TextureProxy(filename);
	}
}

template class std::map<std::string, Ogre::MeshPtr>;
template class std::map<std::string, Ogre::SceneNode*>;
template class std::vector<Ogre::RbxSubEntity*>;
template class std::vector<Ogre::SceneNode*>;
template class std::_Container_base_aux_alloc_real<std::allocator<Ogre::RbxSubEntity*> >;
template class std::_Container_base_aux_alloc_real<std::allocator<Ogre::SceneNode*> >;
template class std::_Container_base_aux_alloc_real<std::allocator<
    std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, Ogre::MeshPtr> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<
    std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, Ogre::SceneNode*> > >;
template class std::_Revranit<std::_Vector_const_iterator<Ogre::RbxSubEntity*, std::allocator<Ogre::RbxSubEntity*> >,
    std::iterator<std::random_access_iterator_tag, Ogre::RbxSubEntity*, int, Ogre::RbxSubEntity* const*,
        Ogre::RbxSubEntity* const&> >;
template class std::_Revranit<std::_Vector_const_iterator<Ogre::SceneNode*, std::allocator<Ogre::SceneNode*> >,
    std::iterator<std::random_access_iterator_tag, Ogre::SceneNode*, int, Ogre::SceneNode* const*,
        Ogre::SceneNode* const&> >;
template class std::_Revranit<std::_Vector_iterator<Ogre::RbxSubEntity*, std::allocator<Ogre::RbxSubEntity*> >,
    std::iterator<std::random_access_iterator_tag, Ogre::RbxSubEntity*, int, Ogre::RbxSubEntity**,
        Ogre::RbxSubEntity*&> >;
template class std::_Revranit<std::_Vector_iterator<Ogre::SceneNode*, std::allocator<Ogre::SceneNode*> >,
    std::iterator<std::random_access_iterator_tag, Ogre::SceneNode*, int, Ogre::SceneNode**, Ogre::SceneNode*&> >;
template class std::_Vector_const_iterator<Ogre::RbxSubEntity*, std::allocator<Ogre::RbxSubEntity*> >;
template class std::_Vector_const_iterator<Ogre::SceneNode*, std::allocator<Ogre::SceneNode*> >;
template class std::_Vector_iterator<Ogre::RbxSubEntity*, std::allocator<Ogre::RbxSubEntity*> >;
template class std::_Vector_iterator<Ogre::SceneNode*, std::allocator<Ogre::SceneNode*> >;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
        Ogre::MeshPtr, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, Ogre::MeshPtr> >,
        0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
        Ogre::SceneNode*, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, Ogre::SceneNode*> >,
        0> >::_Node*>;
template class std::allocator<
    std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, Ogre::MeshPtr> >;
template class std::pair<
    std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, Ogre::MeshPtr,
        std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, Ogre::MeshPtr> >,
        0> >::const_iterator,
    std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, Ogre::MeshPtr,
        std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, Ogre::MeshPtr> >,
        0> >::const_iterator>;
template class std::pair<
    std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, Ogre::MeshPtr,
        std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, Ogre::MeshPtr> >,
        0> >::iterator,
    std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, Ogre::MeshPtr,
        std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, Ogre::MeshPtr> >,
        0> >::iterator>;
template class std::pair<
    std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
        Ogre::SceneNode*, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, Ogre::SceneNode*> >,
        0> >::const_iterator,
    std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
        Ogre::SceneNode*, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, Ogre::SceneNode*> >,
        0> >::const_iterator>;
template class std::pair<
    std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
        Ogre::SceneNode*, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, Ogre::SceneNode*> >,
        0> >::iterator,
    std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
        Ogre::SceneNode*, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, Ogre::SceneNode*> >,
        0> >::iterator>;
template class std::reverse_iterator<
    std::_Vector_const_iterator<Ogre::RbxSubEntity*, std::allocator<Ogre::RbxSubEntity*> > >;
template class std::reverse_iterator<std::_Vector_const_iterator<Ogre::SceneNode*, std::allocator<Ogre::SceneNode*> > >;
template class std::reverse_iterator<std::_Vector_iterator<Ogre::RbxSubEntity*, std::allocator<Ogre::RbxSubEntity*> > >;
template class std::reverse_iterator<std::_Vector_iterator<Ogre::SceneNode*, std::allocator<Ogre::SceneNode*> > >;

static Ogre::MeshPtr adornCylinderMesh;         // 0097dabc
static std::string adornMeshSuffix("c01adorn"); // 0097dad4 (orig string; distinct from quad suffix q0adorn at 0097da68)

namespace RBX
{
	static inline void setSphereParam(Ogre::Vector4& p, float r, const Ogre::Vector3& c)
	{
		p.x = r;
		p.y = c.x;
		p.z = c.y;
		p.w = c.z;
	}

	static inline Ogre::SceneManager* cylSceneManager(Ogre::VisualEngine* e)
	{
		return e->sceneManager;
	}

	void AdornRbxGfx::cylinderAlongX(
	    float radius, float length, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
	{
		const Ogre::Vector3& position = reinterpret_cast<const Ogre::Vector3&>(objectToWorld.translation);
		Ogre::Sphere bounds(Ogre::Vector3(length * 0.5f + position.x, position.y, position.z),
		    (radius > length ? radius * 1.4f : length * 1.4f));
		if (!visualEngine->camera->isVisible(bounds, 0))
			return;
		setColorMaterial(solidColor, 0);
		{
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
					renderNode->setSphere(adornCylinderMesh->getSubMesh((unsigned short)i),
					    reinterpret_cast<const Ogre::Sphere&>(parameter));
			}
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

	static __forceinline void explosionParameters(Ogre::ParticleSystem* system, Ogre::ParticleEmitter* emitter, float scale)
	{
		system->setParticleQuota(static_cast<unsigned>(static_cast<float>(atoi("400")) * scale));
		float minVelocity = static_cast<float>(pow(static_cast<double>(scale), static_cast<double>(0.333333343f)));
		emitter->setMinParticleVelocity(atoi("20") * minVelocity);
		float maxVelocity = static_cast<float>(pow(static_cast<double>(scale), static_cast<double>(0.333333343f)));
		emitter->setMaxParticleVelocity(atoi("30") * maxVelocity);
		emitter->setMinDuration(atoi("1.2") + (scale - 1.0f) * 0.4f);
		emitter->setMaxDuration(atoi("1.2") + (scale - 1.0f) * 0.4f);
	}

	void AdornRbxGfx::explosion(const G3D::Sphere& sphere, const G3D::Color4&, const G3D::Color4&)
	{
		Ogre::SceneNode* node;
		{
			const Ogre::Matrix3& rotation = reinterpret_cast<const Ogre::Matrix3&>(objectToWorld.rotation);
			Ogre::Quaternion orientation(1, 0, 0, 0);
			orientation.FromRotationMatrix(rotation);
			node = rootNode->createChildSceneNode(reinterpret_cast<const Ogre::Vector3&>(objectToWorld.translation), orientation);
		}
		Ogre::Vector3 position;
		position = node->getPosition();
		char name[64];
		_snprintf(name, 64, "%.3f %.3f %.3f", position.x, position.y, position.z);
		Ogre::LogManager::getSingleton().logMessage(Ogre::String("RBX expl ") + " r=" + Ogre::StringConverter::toString(sphere.radius));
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
				explosionRoot =
				    visualEngine->sceneManager->getRootSceneNode()->createChildSceneNode(visualEngine->getSceneManager()->getName() + "rbxexpl");
			}
			Ogre::ParticleSystem* system;
			{
				Ogre::String templateName("explosion/explosion1");
				Ogre::SceneManager* receiver = visualEngine->sceneManager;
				system = receiver->createParticleSystem(
				    visualEngine->getSceneManager()->getName() + "expl" + Ogre::StringConverter::toString(index), templateName);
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
}

#pragma float_control(precise, on, push)
// INFERRED: no Ogre header is visible, so the types are declared opaquely here.
namespace Ogre
{
	class Radian;
	class Vector3;
	class Quaternion;
}

// INFERRED: callee 0x5428f0 has the same mangled name as this constructor, so it is declared as a __fastcall helper.
extern "C" void __fastcall fn_005428f0(void* self, int unusedEdx);

namespace Wml
{
	template<class Real>
	class ConvexHull2
	{
	public:
		// INFERRED: member layout is unknown, so only a placeholder is declared.
		class SortedVertex
		{
		public:
			SortedVertex();
			Real mData[3];
		};
	};

	template<class Real>
	ConvexHull2<Real>::SortedVertex::SortedVertex()
	{
		fn_005428f0(this, 0);
	}

	template class ConvexHull2<float>::SortedVertex;
}
#pragma float_control(pop)

namespace RBX
{
	void AdornRbxGfx::ray(const G3D::Ray& value, const G3D::Color4& color, float)
	{
		setColorMaterial(color, 0);
		Ogre::RbxAdornState unusedQuadric;
		std::string key("ray0001");
		Ogre::MeshPtr mesh = getMesh(key);
		if (mesh.isNull())
		{
			Ogre::RbxAdornState quadric;
			Ogre::ManualObject* object = quadric.cylinder(cylSceneManager(visualEngine), uniqueName(), 0, 0.05f, 0.05f, 1, 12, 1);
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
				renderNode->setSphere(mesh->getSubMesh((unsigned short)i), parameter);
			}
		}
		float length = std::sqrt(value.direction.x * value.direction.x + value.direction.y * value.direction.y +
		                         value.direction.z * value.direction.z) *
		               0.7692307829856873f;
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

	void AdornRbxGfx::sphere(const G3D::Sphere& value, const G3D::Color4& color, const G3D::Color4&)
	{
		Ogre::RbxAdornState quadric;
		int section = 0;
		setColorMaterial(G3D::Color4(color.r * 0.8f, color.g * 0.8f, color.b * 0.8f, color.a * 0.8f), 0);
		std::string key("sph0001");
		Ogre::MeshPtr mesh = getMesh(key);
		if (mesh.isNull())
		{
			Ogre::ManualObject* object = emitUnitSphere(
			    visualEngine->sceneManager, "sph" + uniqueName(), quadric);
			for (; section < (int)object->getNumSections(); ++section)
				object->setMaterialName(section, textureMaterial->getName());
			mesh = object->convertToMesh(visualEngine->sceneManager->getName() +
			                                 "smsh" + Ogre::StringConverter::toString(meshes.size()),
			    Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
			meshes[key] = mesh;
			Ogre::Mesh* sphereMesh = mesh.getPointer();
			float radius = sphereMesh->getBoundingSphereRadius();
			Ogre::Sphere parameter(sphereMesh->getBounds().getCenter(), radius);
			for (int i = 0; i < mesh->getNumSubMeshes(); ++i)
			{
				renderNode->setSphere(mesh->getSubMesh((unsigned short)i), parameter);
			}
		}
		Ogre::Matrix4 world;
		getObjectToWorld(world, Ogre::Vector3(value.center.x, value.center.y, value.center.z),
		    Ogre::Vector3(value.radius, value.radius, value.radius), Ogre::Quaternion(1, 0, 0, 0));
		addMesh(mesh, world, textureMaterial);
	}

	// INFERRED: the method name; the signature is from the call sites.
	Ogre::MeshPtr AdornRbxGfx::getMesh(std::string name)
	{
		std::map<std::string, Ogre::MeshPtr>::iterator it;
		it = meshes.find(name);
		if (it != meshes.end())
			return it->second;
		return Ogre::MeshPtr();
	}
}
