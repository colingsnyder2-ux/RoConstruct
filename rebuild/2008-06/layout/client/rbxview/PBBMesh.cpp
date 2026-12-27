// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /GS- /EHsc /MD /fp:fast /I{headers}/variants/pbb-surface-profile /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
#include "ViewNew/PBBMesh.h"
#include "ViewNewBrickBuild2008/BrickMeshCache2008.h"
#include "RenderLib/ViewBase2008.h"
#include "util/GuidRegistry.h"

namespace RBX
{
	namespace ViewNew
	{
		PBBMesh::PBBMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
		{
			{
				G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
				    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
				levels.push_back(level);

				PBBBuilder builder(level, size, surfaceTypes);
				builder.build(LevelBuilder::Surface);
			}

			if (ViewBase::getShadowsEnabled())
				buildShadowBox(size * 0.5f, shadowVertices, shadowIndices);
		}
	}
}

extern "C" void fn_004d9750();

struct RefBase
{
	virtual void destroy(int del) = 0;
};

struct RefNode
{
	RefBase* obj;
	RefNode* next;
};

struct RefCount
{
	void* vt;
	long count;
	RefNode* nodes;
};

static void releaseRef(RefCount** slot)
{
	RefCount* rc = *slot;
	if (!rc)
		return;
	if (rc->count != 1)
	{
		*slot = 0;
		return;
	}
	if (InterlockedDecrement(&rc->count) == 0)
	{
		RefNode* n = rc->nodes;
		while (n)
		{
			RefNode* cur = n;
			cur->obj->destroy(0);
			n = n->next;
			operator delete(cur);
		}
		(*(void (**)(RefCount*, int))(*(void***)rc))(rc, 1);
	}
	*slot = 0;
}

struct TreeNode
{
	TreeNode* left;
	TreeNode* parent;
	TreeNode* right;
};

struct Registry
{
	char pad0[8];
	void** buckets;   // +8
	int bucketCount;  // +0xc
	char mutex[0x10]; // +0x10 (lock object)
};

extern Registry* g_registry; // 0x972724
extern long g_registryOnce;  // 0x97273c

extern "C" void fn_004ec220()
{
	boost::call_once(fn_004d9750, g_registryOnce);
	Registry* r = g_registry;
	((RBX::GuidRegistryMutex*)((char*)r + 0x10))->lock();

	void** buckets = r->buckets;
	int count = r->bucketCount;
	for (int i = 0; i < count; ++i)
	{
		char* entry = (char*)buckets[i];
		if (!entry)
			continue;
		RefCount** slots = (RefCount**)(entry + 0x10);
		for (int k = 0; k < 4; ++k)
			releaseRef(&slots[k]);
	}

	TreeNode* head = *(TreeNode**)((char*)r + 0x34);
	for (TreeNode* n = head->left; n != head; n = n->right)
		releaseRef((RefCount**)((char*)n + 0x1c));

	head = *(TreeNode**)((char*)r + 0x54);
	for (TreeNode* n = head->left; n != head; n = n->right)
		releaseRef((RefCount**)((char*)n + 0x24));

	((RBX::GuidRegistryMutex*)((char*)r + 0x10))->unlock();
}

// INFERRED: opaque types; singleton cache with mutex at +0x10 and map at +0x3c
struct Vec3
{
	float x, y, z;
};

struct Vec2
{
	float x, y;
};

struct Key
{
	Vec3 v;
	int normalId;
	Vec2 uv;
};

extern long g_once_flag_00972738;

struct Cache
{
	char pad[0x10];
	char mutex[0x2c];
	char map[1];
};

extern Cache* g_cache_00972724;
