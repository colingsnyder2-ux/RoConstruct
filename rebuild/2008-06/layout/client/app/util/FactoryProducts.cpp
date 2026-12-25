// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// 005802b0 ?create@Creator@?$FactoryProduct@VHole@RBX@@VFeature@2@$1?sHole@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@boost@@XZ: explicit template instantiation
#include "v8datamodel/Feature.h"
#include "util/Object.h"
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/FaceInstance.h"
#include "v8datamodel/Sky.h"
#include "util/Object.inl"
#include "Network/Player.h"
#include "reflection/reflection.inl"
#include "Network/Client2008.h"
#include "v8datamodel/Lighting2008.h"
#include "SoundChannel/SoundChannel.h"
#include "v8datamodel/FlagStandService.h"
#include "Network/ClientProxy2008.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/Seat.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/DebugSettings.h"
#include "CRenderSettings.h"
#include "v8datamodel/Team.h"
#include "v8datamodel/Selection.h"
#include "ChatEnter.h"
#include "Network/Players.h"
#include "v8datamodel/ModelInstance.h"
#include "script/Script.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/BodyColors.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/Message.h"
#include <string>

// INFERRED: the function is the compiler-generated atexit destructor for this
// static, so I define the static. The destructor body deletes a heap pointer
// at offset 0x18 and resets the vtable to the base descriptor's. I did not
// compile this or check the header names.
namespace RBX
{
	const char* const sSkyRt = "SkyboxRt";
	// removed: prop_SkyRt is initialized by its gated unit.
}

extern "C" char g_00846144[]; // INFERRED: unnamed global at 0x00846144 in the original
extern "C" char g_00846264[]; // INFERRED: unnamed global at 0x00846264 in the original
extern "C" char g_00846280[]; // INFERRED: unnamed global at 0x00846280 in the original
extern "C" char g_00846288[]; // INFERRED: unnamed global at 0x00846288 in the original
extern "C" char g_00846294[]; // INFERRED: unnamed global at 0x00846294 in the original
extern "C" char g_008462ac[]; // INFERRED: unnamed global at 0x008462ac in the original
extern "C" char g_008462b8[]; // INFERRED: unnamed global at 0x008462b8 in the original
extern "C" char g_008462c8[]; // INFERRED: unnamed global at 0x008462c8 in the original
extern "C" char g_008462d4[]; // INFERRED: unnamed global at 0x008462d4 in the original
extern "C" char g_008462e4[]; // INFERRED: unnamed global at 0x008462e4 in the original
extern "C" char g_008462f4[]; // INFERRED: unnamed global at 0x008462f4 in the original
extern "C" char g_00846304[]; // INFERRED: unnamed global at 0x00846304 in the original
extern "C" char g_00846314[]; // INFERRED: unnamed global at 0x00846314 in the original
extern "C" char g_00846324[]; // INFERRED: unnamed global at 0x00846324 in the original
extern "C" char g_00846334[]; // INFERRED: unnamed global at 0x00846334 in the original
extern "C" char g_0084633c[]; // INFERRED: unnamed global at 0x0084633c in the original
extern "C" char g_00846344[]; // INFERRED: unnamed global at 0x00846344 in the original
extern "C" char g_00846354[]; // INFERRED: unnamed global at 0x00846354 in the original
extern "C" char g_00849e6c[]; // INFERRED: unnamed global at 0x00849e6c in the original
// INFERRED: class layout unknown; modeled as raw dword array with the analog's structure.
extern "C" int __stdcall fn_0062bc80(int a1);
extern "C" unsigned int __cdecl fn_005c38f0();

struct Local_0062c660
{
	unsigned int data[257];
	~Local_0062c660();
};

struct Local_0062c660_Cleanup
{
	Local_0062c660* object;
	Local_0062c660_Cleanup(Local_0062c660* p, int initialize);
	~Local_0062c660_Cleanup();
};

inline Local_0062c660_Cleanup::Local_0062c660_Cleanup(Local_0062c660* p, int initialize) : object(p)
{
	volatile int state = 0;
	if (initialize)
	{
		p->data[0x134 / 4] = ((int)&g_00849e6c);
		p->data[0x400 / 4] = ((int)&g_00846144);
	}
	fn_0062bc80(0);
}

inline Local_0062c660_Cleanup::~Local_0062c660_Cleanup()
{
	if (object)
		object->~Local_0062c660();
}

extern "C" Local_0062c660* __fastcall fn_0062c660(Local_0062c660* self, int unusedEdx, int initialize)
{
	Local_0062c660_Cleanup cleanup(self, initialize);
	self->data[0x1c / 4] = fn_005c38f0();
	self->data[0] = ((int)&g_00846354);
	self->data[0x10 / 4] = ((int)&g_00846344);
	self->data[0x14 / 4] = ((int)&g_0084633c);
	self->data[0x20 / 4] = ((int)&g_00846334);
	self->data[0x24 / 4] = ((int)&g_00846324);
	self->data[0x44 / 4] = ((int)&g_00846314);
	self->data[0x64 / 4] = ((int)&g_00846304);
	self->data[0x84 / 4] = ((int)&g_008462f4);
	self->data[0xa4 / 4] = ((int)&g_008462e4);
	self->data[0xc4 / 4] = ((int)&g_008462d4);
	self->data[0x130 / 4] = ((int)&g_008462c8);
	self->data[0x1a0 / 4] = ((int)&g_008462b8);
	self->data[0x1c0 / 4] = ((int)&g_008462ac);
	self->data[0x1cc / 4] = ((int)&g_00846294);

	*(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[1]) = ((int)&g_00846288);
	*(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[2]) = ((int)&g_00846280);
	*(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[3]) = ((int)&g_00846264);

	int offset = ((int*)self->data[0x134 / 4])[1];
	*(int*)((char*)self + 0x130 + offset) = offset - 0x2b8;
	offset = ((int*)self->data[0x134 / 4])[2];
	*(int*)((char*)self + 0x130 + offset) = offset - 0x2c0;
	offset = ((int*)self->data[0x134 / 4])[3];
	*(int*)((char*)self + 0x130 + offset) = offset - 0x2c8;

	cleanup.object = 0;
	return self;
}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Hole, RBX::Feature, RBX::sHole>::Creator::create()
    const;
template class RBX::Reflection::EnumPropDescriptor<class RBX::FaceInstance, enum RBX::NormalId>;
template RBX::Reflection::EnumPropDescriptor<class RBX::FaceInstance, enum RBX::NormalId>::EnumPropDescriptor(
    char const*, char const*, RBX::NormalId (RBX::FaceInstance::*)() const, void (RBX::FaceInstance::*)(RBX::NormalId),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::FaceInstance, enum RBX::NormalId>::EnumPropDescriptor(
    char const*, char const*, RBX::NormalId (RBX::FaceInstance::*)() const,
    void (RBX::FaceInstance::*)(RBX::NormalId const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::FaceInstance, enum RBX::NormalId>::EnumPropDescriptor(
    char const*, char const*, RBX::NormalId (RBX::FaceInstance::*)(), void (RBX::FaceInstance::*)(RBX::NormalId),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::FaceInstance, enum RBX::NormalId>::EnumPropDescriptor(
    char const*, char const*, RBX::NormalId (RBX::FaceInstance::*)(), void (RBX::FaceInstance::*)(RBX::NormalId const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

namespace RBX
{
	template class FactoryProduct<Network::Player, Instance, Network::sPlayer>;

	char sArrowTool[] = "Arrow";

}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Network::Client, RBX::Network::Peer,
    RBX::Network::sClient>::Creator::create(void) const;

namespace RBX
{
	template class FactoryProduct<Lighting, Instance, sLighting>;
	template class FactoryProduct<Soundscape::SoundChannel, Instance, Soundscape::sSoundChannel>;

	template FactoryProduct<Camera, Instance, sCamera>::FactoryProduct();
	template DescribedCreatable<Camera, Instance, sCamera>::DescribedCreatable();
	template FactoryProduct<RunService, Instance, sRunService>::FactoryProduct();
	template DescribedCreatable<RunService, Instance, sRunService>::DescribedCreatable();
	template FactoryProduct<FlagStandService, Instance, sFlagStandService>::FactoryProduct();
	template DescribedCreatable<FlagStandService, Instance, sFlagStandService>::DescribedCreatable();

	template<typename Class, typename DerivedClass, const char* ClassName>
	const typename FactoryProduct<Class, DerivedClass, ClassName>::Creator
	    FactoryProduct<Class, DerivedClass, ClassName>::creator;
}

// One explicit instantiation per class (getCreator() is public; creator is private): it instantiates that class's creator object, initializer and atexit destructor.
template const RBX::ICreator& RBX::FactoryProduct<RBX::Soundscape::SoundChannel, RBX::Instance,
    RBX::Soundscape::sSoundChannel>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Soundscape::SoundService, RBX::Instance,
    RBX::Soundscape::sSoundService>::getCreator();

typedef RBX::Creatable<RBX::Instance>::Deleter CreatableInstanceDeleter;

template boost::detail::shared_count::shared_count(RBX::Network::Client*, CreatableInstanceDeleter);     // 0049a0a0
template boost::detail::shared_count::shared_count(RBX::Network::Server*, CreatableInstanceDeleter);     // 0049a310
template boost::detail::shared_count::shared_count(RBX::Network::Replicator*, CreatableInstanceDeleter); // 0049e590
template boost::detail::shared_count::shared_count(
    RBX::Network::Server::ClientProxy*, CreatableInstanceDeleter); // 004a1be0
template boost::detail::shared_count::shared_count(RBX::Network::Replicator::ReplicatorStatsItem*,
    CreatableInstanceDeleter); // 004ac3a0

struct NativeDebrisForceFieldLayout
{
	typedef char DebrisQueue[offsetof(RBX::DebrisService, queue) == 0x130 ? 1 : -1];
	typedef char DebrisMaxItems[offsetof(RBX::DebrisService, maxItems) == 0x150 ? 1 : -1];
	typedef char DebrisTimer[offsetof(RBX::DebrisService, timer) == 0x154 ? 1 : -1];
	typedef char ForceFieldRendered[offsetof(RBX::ForceField, rendered) == 0x140 ? 1 : -1];
	typedef char ForceFieldCycle[offsetof(RBX::ForceField, sparkleCycle) == 0x144 ? 1 : -1];
};

size_t nativeDebrisServiceSize()
{
	return sizeof(RBX::DebrisService);
}

size_t nativeForceFieldSize()
{
	return sizeof(RBX::ForceField);
}

// The original emits these creators in the units that first create each class.
template boost::shared_ptr<RBX::DebrisService> RBX::Creatable<RBX::Instance>::create<RBX::DebrisService>();
template boost::shared_ptr<RBX::ForceField> RBX::Creatable<RBX::Instance>::create<RBX::ForceField>();

static __forceinline void kill_instance(void* self)
{
	((RBX::Instance*)self)->RBX::Instance::~Instance();
}

extern "C" void __fastcall fn_0040a0e0(void* self, int edx)
{
	kill_instance(self);
}

extern "C" void __fastcall fn_005bf0d0(void* self, int edx)
{
	kill_instance(self);
}

extern "C" void __fastcall fn_005d1cb0(void* self)
{
	kill_instance(self);
}

extern "C" void __fastcall fn_005d3bc0(void* self)
{
	kill_instance(self);
}

extern "C" void __fastcall fn_0062ba70(void* self)
{
	kill_instance(self);
}

extern "C" void __fastcall fn_00563b40(void* self, int edx)
{
	kill_instance(self);
}

struct Local_004a9d00
{
	void fn_004a9b70();
};

void Local_004a9d00::fn_004a9b70()
{
	kill_instance(this);
}

struct Local_005640a0
{
	void fn_00563b40();
};

void Local_005640a0::fn_00563b40()
{
	kill_instance(this);
}

#pragma comment(linker, "/alternatename:_fn_0040a0e0=@fn_0040a0e0@8")
#pragma comment(linker, "/alternatename:_fn_005bf0d0=@fn_005bf0d0@8")

#define CREATOR(C, D, N) template const RBX::ICreator& RBX::FactoryProduct<C, D, N>::getCreator();
CREATOR(RBX::BodyAngularVelocity, RBX::BodyMover, RBX::sBodyAngularVelocity)
CREATOR(RBX::Rocket, RBX::BodyMover, RBX::sRocket)
CREATOR(RBX::ObjectValue, RBX::Instance, RBX::sObjectValue)
CREATOR(RBX::DebrisService, RBX::Instance, RBX::sDebrisService)
CREATOR(RBX::Seat, RBX::PartInstance, RBX::sSeat)
CREATOR(RBX::Sparkles, RBX::Instance, RBX::sSparkles)
CREATOR(RBX::IntValue, RBX::Instance, RBX::sIntValue)
CREATOR(RBX::BoolValue, RBX::Instance, RBX::sBoolValue)
CREATOR(RBX::DoubleValue, RBX::Instance, RBX::sDoubleValue)
CREATOR(RBX::StringValue, RBX::Instance, RBX::sStringValue)
CREATOR(RBX::Vector3Value, RBX::Instance, RBX::sVector3Value)
CREATOR(RBX::CFrameValue, RBX::Instance, RBX::sCFrameValue)
CREATOR(RBX::Color3Value, RBX::Instance, RBX::sColor3Value)
CREATOR(RBX::BrickColorValue, RBX::Instance, RBX::sBrickColorValue)

template boost::shared_ptr<RBX::RunService> RBX::Creatable<RBX::Instance>::create<RBX::RunService>();
template boost::shared_ptr<RBX::DebugSettings> RBX::Creatable<RBX::Instance>::create<RBX::DebugSettings>();
template boost::shared_ptr<CRenderSettings> RBX::Creatable<RBX::Instance>::create<CRenderSettings>();
template boost::shared_ptr<RBX::Team> RBX::Creatable<RBX::Instance>::create<RBX::Team>();
template boost::shared_ptr<RBX::Network::Player> RBX::Creatable<RBX::Instance>::create<RBX::Network::Player>();
template boost::shared_ptr<RBX::Selection> RBX::Creatable<RBX::Instance>::create<RBX::Selection>();

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::RunService, RBX::Instance,
    RBX::sRunService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::DebugSettings, RBX::GlobalSettings::Item,
    RBX::sDebugSettings>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<CRenderSettings, RBX::GlobalSettings::Item,
    sRenderSettings>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Team, RBX::Instance, RBX::sTeam>::Creator::create()
    const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Network::Player, RBX::Instance,
    RBX::Network::sPlayer>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Selection, RBX::Instance,
    RBX::sSelection>::Creator::create() const;

template class boost::shared_ptr<CRenderSettings>;
template class boost::shared_ptr<RBX::DebugSettings>;
template class boost::shared_ptr<RBX::Network::Player>;

template boost::shared_ptr<ChatEnter> RBX::Creatable<RBX::Instance>::create<ChatEnter>();
template boost::shared_ptr<RBX::Network::Players> RBX::Creatable<RBX::Instance>::create<RBX::Network::Players>();
template boost::shared_ptr<RBX::ModelInstance> RBX::Creatable<RBX::Instance>::create<RBX::ModelInstance>();
template boost::shared_ptr<RBX::Script> RBX::Creatable<RBX::Instance>::create<RBX::Script>();
template boost::shared_ptr<RBX::LocalScript> RBX::Creatable<RBX::Instance>::create<RBX::LocalScript>();
template boost::shared_ptr<RBX::ChangeHistoryService> RBX::Creatable<RBX::Instance>::create<
    RBX::ChangeHistoryService>();

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ModelInstance, RBX::PVInstance,
    RBX::sModel>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Script, RBX::Instance, RBX::sScript>::Creator::create()
    const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::LocalScript, RBX::Script,
    RBX::sLocalScript>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ChangeHistoryService, RBX::Instance,
    RBX::sChangeHistoryService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyAngularVelocity, RBX::BodyMover,
    RBX::sBodyAngularVelocity>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyColors, RBX::CharacterAppearance,
    RBX::sBodyColors>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyForce, RBX::BodyMover,
    RBX::sBodyForce>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyThrust, RBX::BodyMover,
    RBX::sBodyThrust>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyVelocity, RBX::BodyMover,
    RBX::sBodyVelocity>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::MotorFeature, RBX::Feature,
    RBX::sMotorFeature>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ShirtGraphic, RBX::CharacterAppearance,
    RBX::sShirtGraphic>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Skin, RBX::CharacterAppearance,
    RBX::sSkin>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::SpawnerService, RBX::Instance,
    RBX::sSpawnerService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::VelocityMotor, RBX::JointInstance,
    RBX::sVelocityMotor>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Visit, RBX::Instance, RBX::sVisit>::Creator::create()
    const;

template class boost::shared_ptr<ChatEnter>;
template class boost::shared_ptr<RBX::LocalScript>;
template class boost::shared_ptr<RBX::Network::Players>;
template class boost::shared_ptr<RBX::Script>;

#define CREATOR(C, D, N) template const RBX::ICreator& RBX::FactoryProduct<C, D, N>::getCreator();
CREATOR(RBX::Decal, RBX::FaceInstance, RBX::sDecal)
CREATOR(RBX::Texture, RBX::Decal, RBX::sTexture)
CREATOR(RBX::Message, RBX::Instance, RBX::sMessage)

// ---- merged from ContainerInstances.cpp ----
// INFERRED: globals at 0x97db4c (result) / 0x97db50 (initialized flag); GUIDs at 0x81e448 / 0x81e458.
extern void* g_cachedResult;
extern bool g_cachedInit;
extern const CLSID g_clsid;
extern const IID g_iid;

// INFERRED: COM interface, only vtable slots 0x48, 0x5c and Release(2) are used.
struct IUnknownLike
{
	void** vtbl;
};

extern "C" void* fn_00678510()
{
	if (!g_cachedInit)
	{
		IUnknownLike* obj = 0;
		void* out = 0;
		CoInitialize(0);
		if (CoCreateInstance(g_clsid, 0, CLSCTX_INPROC_SERVER, g_iid, (void**)&obj) >= 0)
		{
			((HRESULT(__stdcall*)(IUnknownLike*, int))obj->vtbl[0x48 / 4])(obj, 0);
			DWORD flags = 0x10004000;
			if (((HRESULT(__stdcall*)(IUnknownLike*, DWORD*, void**, void**))obj->vtbl[0x5c / 4])(
			        obj, &flags, &g_cachedResult, &out) < 0)
			{
				g_cachedResult = 0;
				out = 0;
			}
			((ULONG(__stdcall*)(IUnknownLike*))obj->vtbl[8 / 4])(obj);
		}
		CoUninitialize();
		g_cachedInit = true;
	}
	return g_cachedResult;
}

// INFERRED: std::__adjust_heap shape (sift down to leaf, then push-heap via fn_00678660)
extern "C" void fn_00678660(float* first, int hole, int top, float value);

extern "C" void fn_00678780(float* first, int hole, int len, float value)
{
	int top = hole;
	int child = 2 * hole + 2;
	while (child < len)
	{
		if (first[child - 1] > first[child])
			--child;
		first[hole] = first[child];
		hole = child;
		child = 2 * child + 2;
	}
	if (child == len)
	{
		first[hole] = first[len - 1];
		hole = len - 1;
	}
	fn_00678660(first, hole, top, value);
}

// INFERRED: red-black tree node layout of a std::map<std::string, T> (MSVC 2008 release).
struct MapNode
{
	MapNode* left;   // +0x00
	MapNode* parent; // +0x04
	MapNode* right;  // +0x08
	std::string key; // +0x0c
	char pad[0x7d - 0x0c - sizeof(std::string)];
	char isnil; // +0x7d
};

// INFERRED: owner class holds the map's head node pointer at +0x18
struct MapOwner
{
	char pad[0x18];
	MapNode* head;
};

// lower_bound on a string-keyed map; returns head node if not found
extern "C" MapNode* __fastcall fn_00678830(MapOwner* self, int unusedEdx, const std::string& key)
{
	MapNode* result = self->head;
	MapNode* node = result->parent;
	while (!node->isnil)
	{
		if (node->key < key)
		{
			node = node->right;
		}
		else
		{
			result = node;
			node = node->left;
		}
	}
	return result;
}

// INFERRED: this is an MSVC 2008 std::_Sort introsort loop on 4-byte elements.
// The disassembly pushes 3 args and pops them with add esp,0xc, so it is plain cdecl.

struct SortPair
{
	int* first;
	int* second;
};

// _Unguarded_partition(pair* out, first, last)
extern "C" int fn_006789e0(SortPair* out, int* first, int* last);
// _Insertion_sort-like helper (first, last, 0)
extern "C" int fn_00678950(int* first, int* last, int zero);
// make_heap-like helper (first, last, 0, 0)
extern "C" int fn_00678910(int* first, int* last, int a3, int a4);
// sort_heap-like helper (first, last)
extern "C" int fn_00678d70(int* first, int* last);

extern "C" void fn_006791e0(int* first, int* last, int ideal)
{
	while ((last - first) > 32)
	{
		if (ideal <= 0)
		{
			if ((last - first) > 1)
				fn_00678910(first, last, 0, 0);
			fn_00678d70(first, last);
			return;
		}

		SortPair mid;
		fn_006789e0(&mid, first, last);

		ideal /= 2;
		ideal += ideal / 2;

		if ((mid.first - first) < (last - mid.second))
		{
			fn_006791e0(first, mid.first, ideal);
			first = mid.second;
		}
		else
		{
			fn_006791e0(mid.second, last, ideal);
			last = mid.first;
		}
	}

	if ((last - first) > 1)
		fn_00678950(first, last, 0);
}

extern "C" int __fastcall fn_006790b0(void* self, int unusedEdx, int a1, int a2);

struct Node
{
	Node* owner;
};

struct Obj
{
	Node* node;
};

// INFERRED: __thiscall ctor, one stack arg forwarded to fn_006790b0 with a 0.0f float; node alloc size 4 with back pointer
extern "C" Obj* __fastcall fn_006798b0(Obj* self, int unusedEdx, int arg1)
{
	Node* n = (Node*)::operator new(4);
	if (n)
		n->owner = (Node*)self;
	self->node = n;
	float zero = 0.0f;
	fn_006790b0(self, 0, arg1, (int)&zero);
	return self;
}

// Draft file for RBX::World member functions

namespace RBX
{
	// TODO: Add function definitions here

} // namespace RBX
