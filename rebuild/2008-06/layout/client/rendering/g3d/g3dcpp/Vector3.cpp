// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/signals/connection.hpp>
#include "util/GuidRegistry.h"
#include <boost/thread/once.hpp> // 00557330 boost::call_once (Boostonce.cpp exact)
#include "AppUnit49C_2008/Streaming2008.h"
#include <BitStream.h>
#include <G3D/CoordinateFrame.h>
#include <G3D/Color3.h>
#include "reflection/property.h"
#include <typeinfo>
#include <G3D/Vector3.h>
#include "ViewNew/SphereMesh.h"
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/HeadMesh.h"
#include "ViewNew/WedgeMesh.h"
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNewPartMesh2008/MeshFactoryCache2008.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ShootTools.h"
#include "util/Units.h"
#include "v8kernel/Constants.h"
#include <math.h>
#include "axis-vector-negation/G3D/Vector3.h"
#include "G3D/g3dmath.h"
#include "G3D/stringutils.h"
#include "G3D/TextInput.h"
#include "G3D/TextOutput.h"
#include "G3D/Vector3int16.h"
#include "G3D/Matrix3.h"
#include "G3D/Vector2.h"
#include "ActiveDocView.h"
#include "CRobloxDoc.h"
#include "RenderLib/ViewNew2008.h"
#include "RenderLib/RenderSceneNew2008.h"
#include "v8datamodel/Lighting2008.h"
#include "v8tree/Service.h"
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "ViewNew/PartChunk.h"
#include "v8tree/Instance.h"
#include <new>
#include <intrin.h>
#include <boost/any.hpp>
#include <G3D/System.h>

namespace RBX
{
	namespace Network
	{
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Color3& value);
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::Color3& value);
	}

	namespace Reflection
	{
		template<typename T>
		T ConstProperty::getValue() const
		{
			const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
			if (typed == NULL)
				throw std::bad_cast();
			return typed->getValue(getInstance());
		}

		template<typename T>
		void Property::setValue(const T& value)
		{
			const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
			if (typed == NULL)
				throw std::bad_cast();
			typed->setValue(getInstance(), value);
		}
	}

	namespace Network
	{
		template<typename T>
		void serialize(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream)
		{
			bitStream << property.getValue<T>();
		}

		template<typename T>
		void deserialize(Reflection::Property& property, RakNet::BitStream& bitStream)
		{
			T value;
			bitStream >> value;
			if (property.getInstance())
				property.setValue<T>(value);
		}

		template void serialize<G3D::Vector3>(const Reflection::ConstProperty&, RakNet::BitStream&);
		template void deserialize<G3D::Vector3>(Reflection::Property&, RakNet::BitStream&);
		template void serialize<G3D::Color3>(const Reflection::ConstProperty&, RakNet::BitStream&);
		template void deserialize<G3D::Color3>(Reflection::Property&, RakNet::BitStream&);
		template void serialize<G3D::CoordinateFrame>(const Reflection::ConstProperty&, RakNet::BitStream&);
		template void deserialize<G3D::CoordinateFrame>(Reflection::Property&, RakNet::BitStream&);
		template void deserialize<float>(Reflection::Property&, RakNet::BitStream&);
		template void serialize<double>(const Reflection::ConstProperty&, RakNet::BitStream&);
		template void deserialize<double>(Reflection::Property&, RakNet::BitStream&);
	}
}

struct CSHA1
{
	char padding[0x270];
	float x, y, z;
	G3D::Vector3 getVector() const;
};

G3D::Vector3 CSHA1::getVector() const
{
	G3D::Vector3 result;
	result.x = x;
	result.y = y;
	result.z = z;
	return result;
}

namespace RBX
{
	namespace ViewNew
	{
		template class MeshFactory<SphereMesh, 1>;
		template class MeshFactory<CylinderAlongXMesh, 1>;
		template class MeshFactory<HeadMesh, 1>;
		template class MeshFactory<WedgeMesh, 1>;
		template class MeshFactory<TorsoMesh, 1>;
		template class MeshFactory<PBBMesh, 4>;
	}

	PV RocketTool::launch(const UIEvent& event, const G3D::CoordinateFrame& frame)
	{
		G3D::Vector3 hit;
		G3D::Vector3 forward = getPart(event, 0, hit) ? (hit - frame.translation).direction() : frame.lookVector();
		G3D::CoordinateFrame result;
		result.lookAt(forward);
		G3D::Vector3 position;
		position = forward;
		position *= 5.0f;
		position += frame.translation;
		result.translation = position;
		return PV(result, Velocity::zero());
	}

	float __cdecl ballisticAngle(float, float, float, float);

	PV SlingshotTool::launch(const UIEvent& event, const G3D::CoordinateFrame& frame)
	{
		float unused1 = 0, unused2 = 0;
		G3D::Vector3 hit;
		PartInstance* part = getPart(event, 0, hit);
		G3D::Vector3 direction = part ? (hit - frame.translation).direction() : frame.lookVector();
		G3D::Vector3 position = frame.translation + direction * 3.0f;
		if (!part)
		{
			G3D::CoordinateFrame launchFrame(position);
			return PV(launchFrame, Velocity(direction * 85.0f, G3D::Vector3::zero()));
		}
		else
		{
			G3D::Vector3 delta = hit;
			delta -= position;
			float height = delta.y;
			delta.y = 0;
			float distance = delta.unitize(0.000001f);
			float angle =
			    ballisticAngle(85.0f, distance, height, Units::kmsAccelerationToRbx(Constants::getKmsGravity()).y);
			delta.y = sinf(angle);
			float c = cosf(angle);
			delta.x *= c;
			delta.z *= c;
			G3D::CoordinateFrame launchFrame(position);
			return PV(launchFrame, Velocity(delta * 85.0f, G3D::Vector3::zero()));
		}
	}

	int SlingshotTool::getShootSound()
	{
		return 6;
	}
}

// n80/n81: Vector3::xy cut; provider is client/rendering/g3d/g3dcpp/G3DVector3.cpp

extern CRobloxDoc* activeRobloxDoc;

void setActiveDocument(bool active, CRobloxDoc* document)
{
	boost::shared_ptr<RBX::DataModel> previous(activeDocDataModel);
	if (active)
	{
		activeRobloxDoc = document;
		activeDocDataModel = document->getDataModel();
	}
	else
	{
		if (document == activeRobloxDoc)
			activeRobloxDoc = NULL;
		if (document->getDataModel() == activeDocDataModel)
			activeDocDataModel.reset();
	}
	if (activeDocDataModel != previous)
	{
		for (std::set<ActiveDocView*>::iterator it = activeDocViews.begin(); it != activeDocViews.end(); ++it)
			(*it)->update(activeDocDataModel, previous);
	}
}

// INFERRED: two bool globals set from one argument; addresses fixed by link layout
extern "C" bool g_flag_0094065c;

namespace RBX
{
	namespace ViewNew
	{
		extern bool useBevels;
	}
}

extern "C" void fn_004d71a0(bool value)
{
	g_flag_0094065c = value;
	RBX::ViewNew::useBevels = value;
}

// INFERRED: the target is __stdcall with 1 argument (ret 4). It never sets ecx, so ecx
// reaches the callees unchanged; the callees are declared with no arguments so the
// compiler leaves ecx alone.
extern "C" void __cdecl fn_004e68b0(); // PartChunk::invalidateMaterial
extern "C" void __cdecl fn_004e6740(); // PartChunk::invalidateMesh

// INFERRED: the compared values are addresses of unknown globals (likely property descriptors).
extern "C" char g_0097b57c;
extern "C" char g_00975f14;
extern "C" char g_00975ef8;
extern "C" char g_00975f30;
extern "C" char g_00975f68;
extern "C" char g_00975f4c;

extern "C" void __stdcall fn_004e6bc0(const void* type)
{
	if (type == &g_0097b57c)
		goto call_6740;
	if (type == &g_00975f14)
		goto call_68b0;
	if (type == &g_00975ef8)
		goto call_68b0;
	if (type == &g_00975f30)
		goto call_68b0;
	if (type == &g_00975f68)
		goto call_6740;
	if (type == &g_00975f4c)
		goto call_6740;
	return;

call_68b0:
	fn_004e68b0();
	return;

call_6740:
	fn_004e6740();
	return;
}

#define NOMINMAX

namespace RBX
{
	namespace ViewNew
	{
		float ViewRbxGfx::getShadingQuality() const
		{
			return renderLibScene->getShadingQuality();
		}

		float ViewRbxGfx::getMeshDetail() const
		{
			return renderLibScene->getMeshDetail();
		}

		void ViewRbxGfx::updateSettings(float shadingQuality, float meshDetail, bool shadows, float cameraDistance)
		{
			renderLibScene->setThrottle(shadingQuality, meshDetail, shadows, cameraDistance);
		}

		// 004d9c90
		void ViewRbxGfx::suppressSkybox()
		{
			Lighting* lighting = ServiceProvider::create<Lighting>(static_cast<ServiceProvider*>(dataModel.get()));
			renderLibScene->presetLighting(
			    NULL, lighting->getSkyParameters(), lighting->getAmbientTop(), lighting->getAmbientBottom());
			renderLibScene->colorClearValue = lighting->getClearColor();
			dynamic_cast<RenderNew::RenderScene*>(renderLibScene.get())->shadowColor = lighting->getShadowColor();
		}

		Instance* ViewRbxGfx::getWorkspace()
		{
			return dataModel->getWorkspace();
		}

		RenderStats& ViewRbxGfx::getRenderStats()
		{
			return renderLibScene->renderStats;
		}

		void ViewRbxGfx::updateLighting() {}

		void ViewRbxGfx::invalidateLighting(bool updateSkybox)
		{
			lightingValid = false;
			if (updateSkybox)
				skyValid = false;
		}
	}
}

// 004e9e80: boost machinery instantiated for the functor whose typeid the binary names here

typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::ViewNew::PartChunk, boost::shared_ptr<RBX::Instance> >,
    boost::_bi::list2<boost::_bi::value<RBX::ViewNew::PartChunk*>, boost::arg<1> > >
    F;

// INFERRED: object layout {void* px; void* pn; sub-object at +8}; arg is a pair of dwords.
struct Pair
{
	int a;
	int b;
};

struct Obj
{
	int px;
	int pn;
};

namespace G3D
{
	class CoordinateFrame;
}

namespace RBX
{
	template<typename T>
	class StringConverter;

	template<>
	class StringConverter<G3D::CoordinateFrame>
	{
	public:
		static bool convertToValue(const std::string& text,
		    G3D::CoordinateFrame& value); // 0060a2f0 (body AutoRecover_0060a2f0.cpp: always false)
		static std::string convertToString(const G3D::CoordinateFrame& value);
	};
}

extern "C" char g_00826be0_004d8700[];

// INFERRED: convertToValue-clone ctor (body AutoRecover_004d8700.cpp, adapted signature).
extern "C" int __fastcall fn_004d8700(void* self, int unusedEdx, int a, int b, int c)
{
	int local[2];
	local[0] = a;
	local[1] = b;
	*(int*)self = 0;
	if (!RBX::StringConverter<G3D::CoordinateFrame>::convertToValue(
	        *reinterpret_cast<const std::string*>(local), *reinterpret_cast<G3D::CoordinateFrame*>(local)))
	{
		int* p = (int*)((char*)self + 8);
		if (p)
		{
			p[0] = local[0];
			p[1] = local[1];
		}
		*(int*)self = ((int)&g_00826be0_004d8700);
		return (int)self;
	}
	*(int*)self = 0;
	return (int)self;
}

// 006a0920: ::operator new(size) (6-byte import thunk jmp [IAT]; ??2@YAPAXI@Z)
// 0041ad40: boost::signals::detail::slot_base::data_t ctor (real header type, placement-new at call site).
// 0041b0f0: boost::shared_ptr<slot_base::data_t>::reset<data_t> (registry pdb mangling).
extern "C" int __fastcall fn_00595840(void* self, int unusedEdx);

extern "C" Obj* __fastcall fn_004d9610(Obj* self, int unusedEdx, Pair* arg)
{
	self->px = 0;
	self->pn = 0;
	fn_004d8700((char*)self + 8, 0, arg->a, arg->b, 0);
	void* d = (void*)::operator new(0x28);
	if (d)
		new (d) boost::signals::detail::slot_base::data_t(); // 0041ad40
	reinterpret_cast<boost::shared_ptr<boost::signals::detail::slot_base::data_t>*>(self)->reset(
	    (boost::signals::detail::slot_base::data_t*)d); // 0041b0f0
	fn_00595840(self, 0);
	return self;
}

extern "C" char g_00826df8[]; // INFERRED: unnamed global at 0x00826df8 in the original

// INFERRED: layout of the target object; only the first dword (vtable-like tag) and the pair at +8 are touched.
struct Local_004dba40
{
	int tag;
	int pad;
	int v[2];
};

// (StringConverter<CoordinateFrame> declared above at the fn_004d8700 region.)

extern "C" Local_004dba40* __fastcall fn_004dba40(Local_004dba40* self, int unusedEdx, int a, int b, int c)
{
	int local[2];
	local[0] = a;
	local[1] = b;
	*(int*)self = 0;
	if (!RBX::StringConverter<G3D::CoordinateFrame>::convertToValue(
	        *reinterpret_cast<const std::string*>(local), *reinterpret_cast<G3D::CoordinateFrame*>(local)))
	{ // 0060a2f0
		int* p = (int*)((char*)self + 8);
		if (p)
		{
			p[0] = local[0];
			p[1] = local[1];
		}
		*(int*)self = ((int)&g_00826df8);
		return self;
	}
	*(int*)self = 0;
	return self;
}

// INFERRED: hash-table iterator (bucket index, node, bucket count, bucket array, end flag); postfix ++ returns old state in *out.
struct HashNode
{
	int pad[5];
	HashNode* next; // 0x14
};

struct HashIter
{
	int bucket;         // 0x00
	HashNode* node;     // 0x04
	int f8;             // 0x08
	int bucketCount;    // 0x0c
	HashNode** buckets; // 0x10

	union {
		int f14;
		char done; // 0x14
	};
};

// INFERRED: layout from the disassembly. Only the touched offsets are modeled.
struct SpCountedBase
{
	virtual void dispose() = 0;
	virtual void destroy() = 0;
	long useCount;
	long weakCount;
};

struct ViewNewDerived
{
	void* vtbl;
	char pad0[0xdc - 4];
	SpCountedBase* pn;
	char connB[0x14];
	char connA[0x14];
};

extern "C" char g_00826f2c[];                                      // INFERRED: derived-class vtable

struct Slot
{
	int a;
	int b;
	int c;
};

struct SpCounted_4e8e70
{
	virtual void dispose();
	virtual void destroy();
	long use;
	long weak;
};

struct SharedCount_4e8e70
{
	SpCounted_4e8e70* pi;
};

struct SlotData_4e8e70
{
	int unk0;
	int unk4;
	int unk8;
};

struct SlotImpl_4e8e70
{
	char pad[0x1c];
	SlotData_4e8e70* data;
};

struct Slot_4e8e70
{
	SlotImpl_4e8e70* impl;
	int unk4;
	char function[1];
};

struct Connection_4e8e70
{
	int unk0;
	void* weakPtr;
	void* weakCnt;
	bool blocked;
};

struct AnyHolder_4e8e70
{
	virtual void destroyDeleting(int flags);
};

// 0042a800

// INFERRED: G3D Table<MeshDirectedEdgeKey, Array<int>>::set. Node layout and
// helper roles are guessed from the disassembly; I did not compile or diff this.

struct HashTable47880
{
	int pad0;
	int count;
	void** buckets;
	int numBuckets;
};

extern "C" void __fastcall fn_004e7880(HashTable47880* self, int unusedEdx, HashTable47880* other);

// 004e6f50: G3D Table Node::clone() chain copy (G3D/Table.h:164 Node::clone; Node layout from
// AutoRecover_004e93b0 Node {hashCode, key, ArrayInt value[16], next}, alloc 0x1c via System::malloc).
struct CloneNode4e6f50
{
	unsigned int hashCode;
	unsigned int key;
	char value[16];
	CloneNode4e6f50* next;

	CloneNode4e6f50* clone()
	{
		CloneNode4e6f50* nn = (CloneNode4e6f50*)G3D::System::malloc(0x1c); // 00508530
		if (nn)
		{
			nn->hashCode = hashCode;
			nn->key = key;
			fn_004e7880((HashTable47880*)&nn->value, 0, (HashTable47880*)&value);
			nn->next = next ? next->clone() : 0;
		}
		return nn;
	}
};

extern "C" int __fastcall fn_004e6f50(void* self)
{
	return (int)((CloneNode4e6f50*)self)->clone();
}

extern "C" void __fastcall fn_004e7880(HashTable47880* self, int unusedEdx, HashTable47880* other)
{
	self->count = other->count;
	self->numBuckets = other->numBuckets;
	self->buckets = (void**)G3D::System::alignedMalloc(self->numBuckets * 4, 16); // 00508580
	G3D::System::memset(self->buckets, 0, self->numBuckets * 4);                  // 00508a30
	for (int i = 0; i < self->numBuckets; ++i)
	{
		if (other->buckets[i])
		{
			self->buckets[i] = (void*)fn_004e6f50(other->buckets[i]);
		}
	}
}

// 006a165b: compiler helper __ehvec_dtor(ptr, size, count, dtor) - expanded to an explicit loop.
namespace G3D
{
	class VertexAndPixelShader;
}

// 00502a70
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx)
{
	reinterpret_cast<G3D::ReferenceCountedPointer<G3D::VertexAndPixelShader>*>(self)->~ReferenceCountedPointer();
}

// 00507d00: G3D::System::free; 00507d20: G3D::System::alignedFree (registry mangled names).
struct TableNode4d7e30
{
	int pad[4];
	int value;
	TableNode4d7e30* next;
};

struct Table4d7e30
{
	int unused0;
	int _size;
	TableNode4d7e30** bucket;
	int numBuckets;
};

// INFERRED: hash-table clear-and-deallocate (body AutoRecover_004d7e30.cpp).
extern "C" int __fastcall fn_004d7e30(Table4d7e30* self)
{
	for (int i = 0; i < self->numBuckets; ++i)
	{
		TableNode4d7e30* node = self->bucket[i];
		while (node)
		{
			TableNode4d7e30* next = node->next;
			for (int k = 0; k < 1; ++k)
				reinterpret_cast<void(__thiscall*)(void*)>(&fn_00502a70)(
				    (char*)&node->value + k * 4); // 006a165b __ehvec_dtor
			G3D::System::free(node);              // 00507d00
			node = next;
		}
	}
	G3D::System::alignedFree(self->bucket); // 00507d20
	self->bucket = 0;
	self->numBuckets = 0;
	self->_size = 0;
	return 0;
}

struct Table1648940
{
	void* vptr;
	int count;
	void* buffer;
	int capacity;
};

struct Obj_004e8940
{
	int field0;
	int field4;
	Table1648940 table;
	int field18;
};

extern "C" void* g_00826c0c[];

// (fn_004d7e30 defined above)
// 004e5e10: G3D::Table<MeshDirectedEdgeKey, Array<int> >::resize (registry pdb mangling;
// private member in Table.h, so the body is defined locally from Table.h:190 resize logic).
struct ResizeNode4e5e10
{
	unsigned int hashCode;
	unsigned int key;
	char value[16];
	ResizeNode4e5e10* next;
};

struct ResizeTable4e5e10
{
	void* vtbl;
	int count;
	ResizeNode4e5e10** bucket;
	unsigned int numBuckets;
};

extern "C" void __fastcall fn_004e5e10(ResizeTable4e5e10* self, int unusedEdx, int newNumBuckets)
{
	ResizeNode4e5e10** oldBucket = self->bucket;
	self->bucket = (ResizeNode4e5e10**)G3D::System::alignedMalloc(sizeof(ResizeNode4e5e10*) * newNumBuckets, 16);
	G3D::System::memset(self->bucket, 0, sizeof(ResizeNode4e5e10*) * newNumBuckets);
	for (int b = 0; b < (int)self->numBuckets; b++)
	{
		ResizeNode4e5e10* node = oldBucket[b];
		while (node != 0)
		{
			ResizeNode4e5e10* nextNode = node->next;
			int i = node->hashCode % newNumBuckets;
			node->next = self->bucket[i];
			self->bucket[i] = node;
			node = nextNode;
		}
	}
	G3D::System::alignedFree(oldBucket);
	self->numBuckets = newNumBuckets;
}

// INFERRED: vtable of the 16-byte Array<int> temporary

struct ArrayInt
{ // INFERRED: 16-byte G3D Array<int> with vtable
	void* vtbl;
	int a, b, c;
};

struct Node
{
	unsigned int hashCode; // INFERRED
	unsigned int key;
	ArrayInt value;
	Node* next;
};

struct EdgeTable
{
	void* vtbl;
	int count;
	Node** bucket;
	unsigned int numBuckets;
};

// INFERRED: the CRT header in this toolchain does not declare this, so declare the MSVCR90 import here.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: layouts reconstructed from raw offsets in the disassembly.
struct TreeNode
{
	TreeNode* left;   // +0
	TreeNode* parent; // +4
	TreeNode* right;  // +8
	int data[5];      // +0xc .. +0x1f (key/value storage)
	char color;       // +0x20
	char isnil;       // +0x21
};

struct TreeIter
{
	void* proxy;
	TreeNode* node;
};

struct TreeObj
{
	void* proxy;    // +0
	int pad4;       // +4
	int comp;       // +8 (comparator, address passed as 'this')
	int pad0c[3];   // +0xc
	TreeNode* head; // +0x18
	unsigned size;  // +0x1c
};

struct UE
{
	int v;
}; // INFERRED layout (name-only for mangling; pair instantiation needs completeness)

struct TreeInsertVec
    : std::_Tree<std::_Tmap_traits<int, UE, std::less<int>, std::allocator<std::pair<const int, UE> >, false> >
{
	iterator insertNodeRaw(bool b, void* n, const std::pair<const int, UE>& v)
	{
		return this->_Insert(b, (_Node*)n, v);
	}
};

// 004e7ad0: std::_Tree<_Tmap_traits<int,UE,...>>::_Insert (registry mangled name, server MATCH).

extern "C" char g_00826ea8[]; // INFERRED: unnamed global at 0x00826ea8 in the original

// INFERRED: object layout is a vptr at +0 and a two-dword payload at +8.
struct Local_004e9e80
{
	int dummy;
};

// (convertToValue declared above at the fn_004dba40 region.)

// INFERRED: best-effort draft. Types and the registry layout are guessed from the disassembly. It has not been compiled or diffed.

extern "C"
{
int __fastcall fn_004e9070(void* self, int unusedEdx, int a1, int a2);
int __fastcall fn_004d7dc0(void* self, int unusedEdx);
int __fastcall fn_004e5c70(void* self, int unusedEdx, int a1);
int __fastcall fn_004e7450(void* self, int unusedEdx, int a1, int a2);
int __fastcall fn_004e5c10(void* self, int unusedEdx, int a1);
int __fastcall fn_004f4cb0(void* self, int unusedEdx, int a1, int a2);
// 006a0920: ::operator new(size) (6-byte import thunk jmp [IAT]; ??2@YAPAXI@Z)
int fn_004ec220(void);
void fn_004d9750(void);
int __cdecl fn_00515780(int lo, int hi);
void __fastcall fn_00598fa0(void* slot, int unusedEdx, void* p);
}

struct RegNode
{
	unsigned key0;
	unsigned key1;
	char pad[0x10];
	RegNode* next;
};

struct Registry
{
	char pad0[8];
	RegNode** buckets;
	unsigned bucketCount;
	char mutex[0x4c];
	int counter;
};

extern long g_registryOnce;
extern Registry* g_registry;

void RBX::ViewNew::ViewRbxGfx::render(G3D::RenderDevice* rd)
{
	// INFERRED: Ogre context passes through the common render-device ABI.
	updateLighting(reinterpret_cast<Ogre::VisualEngine*>(rd));
	renderLibScene->render(rd, dataModel->getWorkspace()->getGCamera());
}

template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > > >;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0>;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<
    RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey, G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<
    RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey, G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
    std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey>,
    std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
    0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>,
        std::less<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey>,
        std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey const,
            G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >,
        0> >::_Node*>;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::DecalKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<
    std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::TextureKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::DecalKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::HeadMesh, 1>::TextureKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::DecalKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::TextureKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::DecalKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::SphereMesh, 1>::TextureKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::DecalKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::TorsoMesh, 1>::TextureKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::DecalKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::allocator<std::pair<RBX::ViewNew::MeshFactory<RBX::ViewNew::WedgeMesh, 1>::TextureKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> > >;
template class std::_Tree<
    std::_Tset_traits<ActiveDocView*, std::less<ActiveDocView*>, std::allocator<ActiveDocView*>, 0> >;
template class std::auto_ptr<RBX::RenderBase::RenderSceneBase>;
template class std::deque<G3D::Token, std::allocator<G3D::Token> >;
template boost::slot<boost::function<void(boost::shared_ptr<RBX::Instance>), std::allocator<void> > >::slot(const F&);

typedef G3D::Vector3 (G3D::Vector3::*VectorSubtract)(const G3D::Vector3&) const;
VectorSubtract keepVectorSubtract = &G3D::Vector3::operator-;

namespace G3D
{
	typedef Vector3 (Vector3::*VectorSubtract)(const Vector3&) const;
	VectorSubtract keepVectorSubtract = &Vector3::operator-;
}
