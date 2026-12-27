// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "variants/g3d-image-2008/G3D/GImage.h"
#include "ViewG3D2008/ViewG3D2008.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Lighting2008.h"
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/SphereMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNew/WedgeMesh.h"
#include "ViewNew/HeadMesh.h"
#include "ViewNew/TorsoMesh.h"
#include "RenderLib/RenderSceneRender2008.h"
#include "ViewNewBrickBuild2008/BrickMeshCache2008.h"
#include "v8tree/Instance.h"
#include "RenderLib/ViewNew2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Sky.h"
#include "util/standardout.h"

namespace RBX
{
	namespace ViewNew
	{
		// 004dbbe0
		ViewG3D::ViewG3D(boost::shared_ptr<DataModel> dataModel) : ViewBase(dataModel)
		{
			renderLibScene.reset(new Render::RenderScene);
			textureManager.reset(new G3D::TextureManager(0xa00000));
			sceneManager.reset(new RenderBase::AggregatingSceneManager(renderLibScene.get()));
			materialFactory.reset(new MaterialFactory(textureManager.get()));
			renderLibScene->setThrottle(0.f, 0.f, false, 0.f);
			Lighting* lighting =
			    ServiceProvider::create<Lighting>(static_cast<ServiceProvider*>(dataModel.get())); // 004b3870
			lightingChangedConnection = Lighting::event_LightingChanged.connect(
			    lighting, boost::bind(&ViewG3D::invalidateLighting, this, _1), 10);
			dataModel->getWorkspace()->visitDescendents(boost::bind(&ViewG3D::onWorkspaceDescendentAdded, this, _1));
			workspaceDescendentAddedConnection = Instance::event_descendentAdded.connect(
			    dataModel->getWorkspace(), boost::bind(&ViewG3D::onWorkspaceDescendentAdded, this, _1), 10);
		}

		// 004dc270
		ViewG3D::~ViewG3D()
		{
			sceneManager->clear();
			ServiceProvider::find<Lighting>(dataModel.get());
			CylinderAlongXMesh::flushCache();
			SphereMesh::flushCache();
			PBBMesh::flushCache();
			BrickMesh::flushCache();
			WedgeMesh::flushCache();
			HeadMesh::flushCache();
			TorsoMesh::flushCache();
		}

		// 004dbf00: presetLighting slot 1 with a NULL sky (004dbfbe), sky = NULL after it, then the clear colour copy.
		void ViewG3D::suppressSkybox()
		{
			Lighting* lighting = ServiceProvider::create<Lighting>(static_cast<ServiceProvider*>(dataModel.get()));
			renderLibScene->presetLighting(
			    NULL, lighting->getSkyParameters(), lighting->getAmbientTop(), lighting->getAmbientBottom());
			sky = NULL;
			renderLibScene->colorClearValue = lighting->getClearColor();
		}

		void ViewG3D::render(G3D::RenderDevice* rd)
		{
			updateLighting();
			sceneManager->prerender(0.1f);
			Workspace* workspace = dataModel->getWorkspace();
			RenderBase::RenderSceneBase* scene = renderLibScene.get();
			scene->render(rd, workspace->getGCamera());
		}

		// INFERRED: an always-true inlined temporary keeps a zero register live, as 004dc040 does (xor ebx, ebx).
		struct EmptyD
		{
			int v;
			EmptyD(int x) : v(x) {}
			~EmptyD() {}
			int get() const { return v; }
		};

		// 004dc040
		void ViewG3D::updateLighting()
		{
			if (lightingValid)
				return;
			Lighting* lighting = (dataModel && EmptyD(1).get())
			    ? ServiceProvider::create<Lighting>(static_cast<ServiceProvider*>(dataModel.get())) : NULL;
			if (!lighting->hasSky)
				sky = NULL;
			else if (sky.isNull())
			{
				try
				{
					sky = Sky::getG3DSky(lighting->sky.get());
				}
				catch (G3D::GImage::Error& e)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Failed to load sky box. %s", e.reason.c_str());
				}
				catch (...)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Failed to load sky box");
				}
			}
			renderLibScene->presetLighting(
			    sky, lighting->getSkyParameters(), lighting->getAmbientTop(), lighting->getAmbientBottom());
			renderLibScene->colorClearValue = lighting->getClearColor();
			lightingValid = true;
		}

		void ViewG3D::invalidateLighting(bool updateSkybox)
		{
			lightingValid = false;
			if (updateSkybox)
				sky = NULL;
		}
	}
}

static int orderedCompare(const G3D::Vector3& a, const G3D::Vector3& b) // 004dc360
{
	if (a.x < b.x)
		return -1;
	if (a.x > b.x)
		return 1;

	if (a.y < b.y)
		return -1;
	if (a.y > b.y)
		return 1;

	if (a.z < b.z)
		return -1;
	if (a.z > b.z)
		return 1;

	return 0;
}

inline bool Lookup::operator<(const Lookup& other) const
{
	int c = orderedCompare(size, other.size);
	if (c < 0)
		return true;
	if (c > 0)
		return false;
	if (surfaceTypes.data < other.surfaceTypes.data)
		return true;
	if (surfaceTypes.data > other.surfaceTypes.data)
		return false;
	if (color < other.color) // an if statement: `return color < other.color` materializes the bool (setl)
		return true;
	return false;
}

static void appendQuad(std::vector<unsigned short>& indices, int a, int b, int c, int d) // 004de1d0
{
	indices.push_back(a);
	indices.push_back(b);
	indices.push_back(c);
	indices.push_back(a);
	indices.push_back(c);
	indices.push_back(d);
}

namespace RBX
{
	namespace ViewNew
	{
		// 004dcaa0 (thiscall ret 0x18, this unused; only caller the seven-argument buildBevel 004e3720, four calls):
		// four shared vertices from the Mesh geometry statics (vertexArray 009738f0, normalArray 009738fc,
		// texCoordArray 00973934) through allocVertex 00548000, stored to corners[0..3], then one quad on
		// level->indexArray (append 004dc6a0 on copies of the four indices). INFERRED: the name.
		void BrickMesh::appendBevelQuad(RenderBase::Mesh::LevelRef& level, int a, int b, int c, int d, int* corners)
		{
			// The int corners bind to the unsigned append parameters through copies (the original copies all four).
			corners[0] =
			    allocVertex(visibleGeometry.vertexArray[a], visibleGeometry.normalArray[a], texCoordArray[a], true);
			corners[1] =
			    allocVertex(visibleGeometry.vertexArray[b], visibleGeometry.normalArray[b], texCoordArray[b], true);
			corners[2] =
			    allocVertex(visibleGeometry.vertexArray[c], visibleGeometry.normalArray[c], texCoordArray[c], true);
			corners[3] =
			    allocVertex(visibleGeometry.vertexArray[d], visibleGeometry.normalArray[d], texCoordArray[d], true);
			level->indexArray.append(corners[0], corners[1], corners[2], corners[3]);
		}

		void buildShadowBox(
		    const G3D::Vector3& halfSize, std::vector<G3D::Vector3>& vertices, std::vector<unsigned short>& indices)
		{
			vertices.reserve(8);
			indices.reserve(36);
			vertices.push_back(G3D::Vector3(-halfSize.x, -halfSize.y, -halfSize.z));
			vertices.push_back(G3D::Vector3(-halfSize.x, -halfSize.y, halfSize.z));
			vertices.push_back(G3D::Vector3(-halfSize.x, halfSize.y, -halfSize.z));
			vertices.push_back(G3D::Vector3(-halfSize.x, halfSize.y, halfSize.z));
			vertices.push_back(G3D::Vector3(halfSize.x, -halfSize.y, -halfSize.z));
			vertices.push_back(G3D::Vector3(halfSize.x, -halfSize.y, halfSize.z));
			vertices.push_back(G3D::Vector3(halfSize.x, halfSize.y, -halfSize.z));
			vertices.push_back(G3D::Vector3(halfSize.x, halfSize.y, halfSize.z));
			appendQuad(indices, 7, 5, 4, 6);
			appendQuad(indices, 2, 0, 1, 3);
			appendQuad(indices, 7, 6, 2, 3);
			appendQuad(indices, 1, 0, 4, 5);
			appendQuad(indices, 3, 1, 5, 7);
			appendQuad(indices, 6, 4, 0, 2);
		}

		BrickMesh::Cache* BrickMesh::cache;
		boost::once_flag BrickMesh::cacheFlag = BOOST_ONCE_INIT;

		void BrickMesh::initCache()
		{
			cache = new Cache();
		}

		void BrickMesh::flushCache()
		{
			boost::call_once(&initCache, cacheFlag);
			Cache& c = *cache;
			boost::recursive_mutex::scoped_lock lock(c.mutex);
			c.meshes.clear();
		}

		void BrickMesh::releaseUnused()
		{
			boost::call_once(&initCache, cacheFlag);
			Cache& c = *cache;
			boost::recursive_mutex::scoped_lock lock(c.mutex);
			for (std::map<Lookup, Variations>::iterator i = c.meshes.begin(); i != c.meshes.end(); ++i)
			{
				for (int k = 0; k < 4; ++k)
				{
					if (i->second.meshes[k].notNull() && i->second.meshes[k].isLastReference())
						i->second.meshes[k] = NULL;
				}
			}
		}
	}
}

template Variations& std::map<Lookup, Variations>::operator[](const Lookup&);
template class std::vector<G3D::Vector3, std::allocator<G3D::Vector3> >;

namespace RBX
{
	class Texture : public Instance
	{
	};

	class Decal : public Instance
	{
	};

	boost::shared_ptr<PartInstance> __cdecl shared_from(PartInstance*);

	template<class T>
	inline T* w0(T* p)
	{
		return p;
	}

	template<class T>
	inline T* w1(T* p)
	{
		return w0(p);
	}

	template<class T>
	inline T* w2(T* p)
	{
		return w1(p);
	}

	template<class T>
	inline T* w3(T* p)
	{
		return w2(p);
	}

	template<class T>
	inline T* w4(T* p)
	{
		return w3(p);
	}

	template<class T>
	inline T* w5(T* p)
	{
		return w4(p);
	}

	template<class T>
	inline T* w6(T* p)
	{
		return w5(p);
	}

	template<class T>
	inline T* w7(T* p)
	{
		return w6(p);
	}

	template<class T>
	inline T* w8(T* p)
	{
		return w7(p);
	}

	template<class T>
	inline T* w9(T* p)
	{
		return w8(p);
	}

	template<class T>
	inline T* w10(T* p)
	{
		return w9(p);
	}

	template<class T>
	inline T* w11(T* p)
	{
		return w10(p);
	}

	template<class T>
	inline T* w12(T* p)
	{
		return w11(p);
	}

	template<class T>
	inline T* w13(T* p)
	{
		return w12(p);
	}

	template<class T>
	inline T* w14(T* p)
	{
		return w13(p);
	}

	template<class T>
	inline T* w15(T* p)
	{
		return w14(p);
	}

	template<class T>
	inline T* w16(T* p)
	{
		return w15(p);
	}

	template<class T>
	inline T* w17(T* p)
	{
		return w16(p);
	}

	template<class T>
	inline T* w18(T* p)
	{
		return w17(p);
	}

	template<class T>
	inline T* w19(T* p)
	{
		return w18(p);
	}

	template<class T>
	inline T* w20(T* p)
	{
		return w19(p);
	}

	template<class T>
	inline T* w21(T* p)
	{
		return w20(p);
	}

	template<class T>
	inline T* w22(T* p)
	{
		return w21(p);
	}

	template<class T>
	inline T* w23(T* p)
	{
		return w22(p);
	}

	template<class T>
	inline T* w24(T* p)
	{
		return w23(p);
	}

	template<class T>
	inline T* w25(T* p)
	{
		return w24(p);
	}

	template<class T>
	inline T* w26(T* p)
	{
		return w25(p);
	}

	template<class T>
	inline T* w27(T* p)
	{
		return w26(p);
	}

	template<class T>
	inline T* w28(T* p)
	{
		return w27(p);
	}

	template<class T>
	inline T* w29(T* p)
	{
		return w28(p);
	}

	template<class T>
	inline T* w30(T* p)
	{
		return w29(p);
	}

	template<class T>
	inline T* w31(T* p)
	{
		return w30(p);
	}

	template<class T>
	inline T* w32(T* p)
	{
		return w31(p);
	}

	template<class T>
	inline T* w33(T* p)
	{
		return w32(p);
	}

	template<class T>
	inline T* w34(T* p)
	{
		return w33(p);
	}

	template<class T>
	inline T* w35(T* p)
	{
		return w34(p);
	}

	template<class T>
	inline T* w36(T* p)
	{
		return w35(p);
	}

	template<class T>
	inline T* w37(T* p)
	{
		return w36(p);
	}

	template<class T>
	inline T* w38(T* p)
	{
		return w37(p);
	}

	template<class T>
	inline T* w39(T* p)
	{
		return w38(p);
	}

	template<class T>
	inline T* fastDynamicCast(Instance* i)
	{
		return w39(w39(dynamic_cast<T*>(w39(w39(i)))));
	}

	namespace ViewNew
	{
		class ViewRbxGfx;

		class Part
		{
			char storage[0xf0];

		public:
			Part(const boost::shared_ptr<PartInstance>&, ViewRbxGfx*);
		};

		class Texture
		{
			char storage[0x108];

		public:
			Texture(RBX::Texture&, PartInstance&, ViewRbxGfx*);
		};

		class Decal
		{
			char storage[0x108];

		public:
			Decal(RBX::Decal&, PartInstance&, ViewRbxGfx*);
		};

		void ViewRbxGfx::onWorkspaceDescendentAdded(boost::shared_ptr<Instance> instance)
		{
			if (PartInstance* part = fastDynamicCast<PartInstance>(instance.get()))
			{
				new Part(shared_from(part), this);
				return;
			}
			{
				PartInstance* parent = fastDynamicCast<PartInstance>(instance->getParent());
				RBX::Texture* texture;
				if (parent && (texture = fastDynamicCast<RBX::Texture>(instance.get())))
				{
					new Texture(*texture, *parent, this);
				}
				else if (RBX::Decal* decal = fastDynamicCast<RBX::Decal>(instance.get()))
				{
					new Decal(*decal, *dynamic_cast<PartInstance*>(decal->getParent()), this);
				}
			}
		}
	}
}

#include <boost/bind.hpp>
#include <boost/shared_ptr.hpp>

struct fn_004db760_Buffer
{
	union {
		const std::type_info* type;
		void* obj_ptr;
		int words[2];
	};
};

extern "C" void fn_004db760(const fn_004db760_Buffer* in, fn_004db760_Buffer* out, int op)
{
	if (op == 3)
	{
		// get_functor_type_tag
		out->type =
		    &typeid(boost::bind(&RBX::ViewNew::ViewG3D::onWorkspaceDescendentAdded, (RBX::ViewNew::ViewG3D*)0, _1));
		return;
	}
	if (op == 0)
	{
		// clone
		if (out)
		{
			out->words[0] = in->words[0];
			out->words[1] = in->words[1];
		}
		return;
	}
	if (op == 1)
	{
		// destroy: trivial
		return;
	}
	// check_functor_type
	if (*out->type ==
	    typeid(boost::bind(&RBX::ViewNew::ViewG3D::onWorkspaceDescendentAdded, (RBX::ViewNew::ViewG3D*)0, _1)))
		out->obj_ptr = (void*)in;
	else
		out->obj_ptr = 0;
}

// 004db9e0: boost machinery instantiated for the functor whose typeid the binary names here

typedef boost::_bi::bind_t<void,boost::_mfi::mf1<void,RBX::ViewNew::ViewG3D,bool>,boost::_bi::list2<boost::_bi::value<RBX::ViewNew::ViewG3D *>,boost::arg<1> > > F;

// 004dbaa0: boost machinery instantiated for the functor whose typeid the binary names here
typedef boost::_bi::bind_t<void,boost::_mfi::mf1<void,RBX::ViewNew::ViewG3D,bool>,boost::_bi::list2<boost::_bi::value<RBX::ViewNew::ViewG3D *>,boost::arg<1> > > F;

template boost::slot<boost::function<void (bool), std::allocator<void> > >::slot(const F&);
template boost::slot<boost::function<void (bool), std::allocator<void> > >::slot(const F&);
