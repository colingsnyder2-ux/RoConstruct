// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/ClumpStage2008.h"
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"
#define NATIVE_CLUMP_DECL // the native 2008 RBX::Clump / RBX::Assembly (getCanSleep inline, onPrimitiveCanSleepChanged 005e6530)
#include "v8world/SleepStage2008.h"
#include "v8world/CleanStage2008.h"
#include "v8world/JointStage2008.h"

namespace RBX
{
	Joint* getJoint(Primitive* p, Joint::JointType jointType);

	void ClumpStage::onPrimitiveRemoving(Primitive* p)
	{
		Joint* j = p->getFirstJoint();
		static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(j);
		static_cast<TreeStage*>(getDownstream())->onPrimitiveRemoving(p);
		j->removeFromPipeline(this);
		delete j;
		p->removeFromStage(this);
	}

	void ClumpStage::onPrimitiveAdded(Primitive* p)
	{
		p->putInStage(this);
		static_cast<TreeStage*>(getDownstream())->onPrimitiveAdded(p);

		Joint* joint;

		if (p->getAnchor())
			joint = new AnchorJoint(p);
		else
			joint = new FreeJoint(p);

		joint->putInStage(this);
		static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(joint);
	}

	void ClumpStage::stepUi(int uiStepId)
	{
		for (std::set<Edge*>::iterator it = set10.begin(); it != set10.end(); ++it)
			static_cast<Joint*>(*it)->stepUi(uiStepId);
	}

	void ClumpStage::onPrimitiveAddedAnchor(Primitive* p)
	{
		Joint* freeJoint = getJoint(p, Joint::FREE_JOINT);
		Joint* anchorJoint = new AnchorJoint(p);
		anchorJoint->putInStage(this);
		static_cast<IWorldStage*>(getDownstream())
		    ->onEdgeAdded(anchorJoint); // plain cast: no rbx_static_cast check in 2008
		onEdgeRemoving(freeJoint);
	}

	void ClumpStage::onPrimitiveRemovedAnchor(Primitive* p)
	{
		Joint* anchorJoint = getJoint(p, Joint::ANCHOR_JOINT);
		Joint* freeJoint = new FreeJoint(p);
		freeJoint->putInStage(this);
		static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(freeJoint);
		onEdgeRemoving(anchorJoint);
	}

	ClumpStage::ClumpStage(IStage* upstream, World* world) : IWorldStage(upstream, new TreeStage(this, world), world) {}

	ClumpStage::~ClumpStage() {}

	void ClumpStage::process()
	{
		static_cast<TreeStage*>(getDownstream())->process();
	}

	void ClumpStage::onPrimitiveCanSleepChanged(Primitive* p)
	{
		static_cast<TreeStage*>(getDownstream())->process();

		Assembly* assembly = p->getAssemblyNoCheck();
		bool before = assembly->getCanSleep();
		assembly->onPrimitiveCanSleepChanged(p);

		if (before != assembly->getCanSleep())
			static_cast<SleepStage*>(findStage(IStage::SLEEP_STAGE))->onWakeUpRequest(assembly, false);
	}

	// 0064a3d0
	int IWorldStage::getMetric(MetricType metricType)
	{
		return getDownstreamWS()->getMetric(metricType);
	}

	// 0064cec0
	void ClumpStage::onEdgeAdded(Edge* e)
	{
		IWorldStage::onEdgeAdded(e);
		if (e->getEdgeType() == Edge::JOINT)
		{
			Joint* joint = static_cast<Joint*>(e);
			Edge* entry = e;
			if (joint->canStepUi())
				set10.insert(entry);
		}
	}

	// 0064cf10
	void ClumpStage::onEdgeRemoving(Edge* e)
	{
		if (e->getEdgeType() == Edge::JOINT)
		{
			Joint* joint = static_cast<Joint*>(e);
			Edge* entry = e;
			if (joint->canStepUi())
				set10.erase(entry);
		}
		IWorldStage::onEdgeRemoving(e);
	}
}

extern "C" char g_0083a5d8[]; // INFERRED: unnamed global at 0x0083a5d8 in the original
extern "C" char g_0083a5e8[]; // INFERRED: unnamed global at 0x0083a5e8 in the original
extern "C" char g_0083a5f8[]; // INFERRED: unnamed global at 0x0083a5f8 in the original
extern "C" char g_0083a608[]; // INFERRED: unnamed global at 0x0083a608 in the original
extern "C" char g_0083a618[]; // INFERRED: unnamed global at 0x0083a618 in the original
extern "C" char g_0083a628[]; // INFERRED: unnamed global at 0x0083a628 in the original
extern "C" char g_0083a638[]; // INFERRED: unnamed global at 0x0083a638 in the original
extern "C" char g_0083a640[]; // INFERRED: unnamed global at 0x0083a640 in the original
extern "C" char g_0083a648[]; // INFERRED: unnamed global at 0x0083a648 in the original
extern "C" char g_0083a654[]; // INFERRED: unnamed global at 0x0083a654 in the original
extern "C" long __cdecl _InterlockedDecrement(volatile long*);
#pragma intrinsic(_InterlockedDecrement)

struct Local_005cdbf0_Control
{
	virtual void unused();
	virtual void dispose();
	virtual void destroy();
	volatile long strong;
	volatile long weak;
};

struct Local_005cdbf0_Shared
{
	void* object;
	Local_005cdbf0_Control* volatile control;

	__forceinline ~Local_005cdbf0_Shared()
	{
		Local_005cdbf0_Control* p = control;
		if (p)
		{
			if (_InterlockedDecrement(&p->strong) == 0)
			{
				p->dispose();
				if (_InterlockedDecrement(&p->weak) == 0)
					p->destroy();
			}
		}
	}
};

struct Local_005cdbf0_Member
{
	char pad[0xac];
	void Destroy(); // INFERRED: thiscall helper corresponding to fn_005107a0
};

struct Local_005cdbf0_Base
{
	volatile unsigned long table0;
	char pad04[0x0c];
	volatile unsigned long table10;
	volatile unsigned long table14;
	char pad18[8];
	volatile unsigned long table20;
	volatile unsigned long table24;
	char pad28[0x1c];
	volatile unsigned long table44;
	char pad48[0x1c];
	volatile unsigned long table64;
	char pad68[0x1c];
	volatile unsigned long table84;
	char pad88[0x1c];
	volatile unsigned long tableA4;
	char padA8[0x1c];
	volatile unsigned long tableC4;
	char padC8[0x68];
	int Destroy(); // INFERRED: thiscall helper corresponding to fn_005cc120
};

struct Local_005cdbf0
{
	Local_005cdbf0_Base base;
	Local_005cdbf0_Member member;
	Local_005cdbf0_Shared shared;
};

__forceinline void Local_005cdbf0_body(Local_005cdbf0* self)
{
	self->base.table0 = (unsigned long)&g_0083a654;
	self->base.table10 = (unsigned long)&g_0083a648;
	self->base.table14 = (unsigned long)&g_0083a640;
	self->base.table20 = (unsigned long)&g_0083a638;
	self->base.table24 = (unsigned long)&g_0083a628;
	self->base.table44 = (unsigned long)&g_0083a618;
	self->base.table64 = (unsigned long)&g_0083a608;
	self->base.table84 = (unsigned long)&g_0083a5f8;
	self->base.tableA4 = (unsigned long)&g_0083a5e8;
	self->base.tableC4 = (unsigned long)&g_0083a5d8;
	Local_005cdbf0_Control* p = self->shared.control;
	if (p)
	{
		if (_InterlockedDecrement(&p->strong) == 0)
		{
			p->dispose();
			if (_InterlockedDecrement(&p->weak) == 0)
				p->destroy();
		}
	}
	self->member.Destroy();
	volatile int sink = self->base.Destroy();
	(void)sink;
}

extern "C" void __fastcall fn_005cdbf0(Local_005cdbf0* self, int unusedEdx)
{
	Local_005cdbf0_body(self);
}

// INFERRED: minimal stand-ins; real headers not available.

namespace RBX
{
	struct TextureId
	{
	};

	namespace Reflection
	{
		struct DescriptorBase
		{
			virtual ~DescriptorBase() {}

			virtual void f1() {}
		};

		struct StringHolder : DescriptorBase
		{
			char pad[0x14];
			void* buffer; // INFERRED: offset 0x18

			StringHolder() : buffer(0) {}

			virtual ~StringHolder()
			{
				if (buffer)
					operator delete(buffer);
			}
		};

		template<class T, int N>
		struct BoundProp : StringHolder
		{
			BoundProp() {}

			virtual ~BoundProp() {}
		};
	}

	class Sky
	{
	public:
		static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
	};

	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

// INFERRED: all type layouts are local; the originals are not in the headers.
struct Local_00607f90_Vec3
{
	float x, y, z;
};

struct Local_00607f90_Geom
{
	char pad[0x10];
	Local_00607f90_Vec3* vertices;
};

struct Local_00607f90_Obj
{
	char pad[0x9c];
	Local_00607f90_Geom* geometry;
	void* data;
};

struct Local_00607f90_Contact
{
	char pad0[8];
	int type;
	Local_00607f90_Vec3* first;
	Local_00607f90_Vec3* second;
	char pad1[0x10];
	int secondIndex;
	int firstIndex;
};

struct Local_00607f90_Self
{
	char pad[0x0c];
	Local_00607f90_Obj* objects[2];
};

extern int g_0084aec8[][4];

extern "C" Local_00607f90_Contact* __fastcall fn_00607cc0(
    Local_00607f90_Self* self, int unusedEdx, void* a, void* b, int type, int c, int d);

extern "C" Local_00607f90_Contact* __fastcall fn_00607f90(Local_00607f90_Self* self, int unusedEdx, int firstObject,
    int secondObject, int firstIndex, int faceIndex, int secondIndex)
{
	Local_00607f90_Obj* secondObjectPtr = self->objects[secondObject];
	Local_00607f90_Obj* firstObjectPtr = self->objects[firstObject];
	void* secondData = secondObjectPtr->data;
	void* firstData = firstObjectPtr->data;
	Local_00607f90_Contact* result = fn_00607cc0(self, 0, firstData, secondData, 4, firstIndex, secondIndex);

	int offset = g_0084aec8[secondIndex][0] * 3;
	Local_00607f90_Vec3* second = reinterpret_cast<Local_00607f90_Vec3*>(
	    reinterpret_cast<float*>(self->objects[secondObject]->geometry->vertices) + offset);
	Local_00607f90_Vec3* first = self->objects[firstObject]->geometry->vertices + g_0084aec8[faceIndex][firstIndex];

	result->secondIndex = secondIndex;
	result->firstIndex = firstIndex;
	result->first = first;
	result->second = second;
	result->type = 4;
	return result;
}

extern "C" char g_00944328[]; // INFERRED: unnamed global at 0x00944328 in the original
// INFERRED: the disassembly pushes four stack args and the caller pops them (add esp, 0x10), so the helper is plain cdecl here.
extern "C" void __cdecl fn_0055cfa0(int a1, int a2, int a3, int a4);

// INFERRED: signature (a, b, c), cdecl
extern "C" void __cdecl fn_0055d670(int a, int b, int c)
{
	if (c != 3)
	{
		char zero = 0;
		fn_0055cfa0(a, b, c, *(int*)&zero);
		return;
	}
	// INFERRED: ((int)&g_00944328) is an address in the original, written as a plain immediate.
	*(int*)b = ((int)&g_00944328);
}

// INFERRED: the target looks like a bound-functor invoker. The argument is a
// pointer to a record whose first field is a call function pointer, whose
// +8 field is a polymorphic helper object, and whose +0x10 field is inline
// data. The call function takes (a1, a2, 32-byte struct by value).

struct FunctorHelper;
typedef void (*HelperOp)(void* src, void* dst, int op);

struct FunctorHelperVtbl
{
	HelperOp op;
};

struct FunctorHelper
{
	FunctorHelperVtbl* vt;
};

struct BoundArg
{
	FunctorHelper* helper;
	int pad4;
	char rest[24];
};

struct BoundFunctor
{
	void (*call)(int a1, int a2, BoundArg arg);
	int pad4;
	FunctorHelper* helper;
	int padC;
	char data[16];
};

extern "C" void fn_0055edd0(BoundFunctor** self, int a1, int a2)
{
	BoundFunctor* f = *self;
	BoundArg arg;
	arg.helper = 0;
	if (f->helper)
	{
		arg.helper = f->helper;
		f->helper->vt->op(f->data, arg.rest, 0);
	}
	f->call(a1, a2, arg);
}

// INFERRED: heap-stored functor of size 0x28 (boost::function-style manager)
struct ManagerVT
{
	void(__cdecl* fn)(void* a, void* b, int op);
};

struct StoredFunctor
{
	char pad0[8];
	ManagerVT* mgr; // +8
	char pad1[8];
	char inner[0x18]; // +0x10 embedded sub-functor storage
};

extern "C" int fn_0055f6a0(void* dst, void* src);

void __cdecl manage(void const* const* in, void** out, int op)
{
	if (op == 0)
	{
		void* src = (void*)*in;
		void* p = ::operator new(0x28);
		fn_0055f6a0(p, src);
		*out = p;
		return;
	}
	if (op == 1)
	{
		StoredFunctor* f = (StoredFunctor*)*out;
		if (f->mgr)
		{
			void(__cdecl * d)(void*, void*, int) = f->mgr->fn;
			void* inner = f->inner;
			if (d)
				d(inner, inner, 1);
			f->mgr = 0;
		}
		::operator delete(f);
		*out = 0;
		return;
	}
	// INFERRED: type query; original compares against type_info at 0x944430
	if (*(const std::type_info*)*out == typeid(StoredFunctor))
	{
		*out = (void*)*in;
	}
	else
	{
		*out = 0;
	}
}

extern "C" char g_00944430[]; // INFERRED: unnamed global at 0x00944430 in the original
// INFERRED: signature of boost-style functor manager (a, b, op); callee is manage(const void* const*, void**, int)
extern "C" void __cdecl fn_00560f00(int, int, int, int);

extern "C" void __cdecl fn_005613b0(int a, int b, int c)
{
	if (c != 3)
	{
		char zero = 0;
		fn_00560f00(a, b, c, *(int*)&zero);
		return;
	}
	*(int*)b = ((int)&g_00944430);
}

// INFERRED: layout from disassembly (string at 0, int at 0x1c).
struct ContentId
{
	std::string id;
	int type;
};

struct CachedContent
{
	int pad0;
	int pad1;
	std::string data; // +8
};

struct ContentProvider;

extern "C" CachedContent* __fastcall fn_00561980(
    ContentProvider* self, int unusedEdx, ContentId id, int a, const void* b);
extern "C" bool __fastcall fn_0055bb50(const ContentId* self, int unusedEdx);
extern "C" bool __fastcall fn_0055f7b0(ContentProvider* self, int unusedEdx, const char* url);
extern "C" bool __fastcall fn_00560200(ContentProvider* self, int unusedEdx, CachedContent* c);

extern "C" void __fastcall fn_00562670(
    ContentProvider* self, int unusedEdx, const ContentId* id, int* result, std::string* out)
{
	CachedContent* c = fn_00561980(self, 0, *id, 1, 0);
	if (!c)
	{
		if (fn_0055bb50(id, 0) && !fn_0055f7b0(self, 0, id->id.c_str()))
		{
			*result = 0;
			return;
		}
		*result = 2;
		return;
	}
	if (!fn_00560200(self, 0, c))
	{
		*result = 2;
		return;
	}
	*out = c->data;
	*result = 1;
}

namespace RBX
{
	CleanStage::CleanStage(IStage* upstream, World* world) : IWorldStage(upstream, new JointStage(this, world), world)
	{
	}

	IStage::StageType CleanStage::getStageType()
	{
		return CLEAN_STAGE;
	}

	void CleanStage::onPrimitiveAdded(Primitive* p)
	{
		p->putInStage(this);
		getJointStage()->onPrimitiveAdded(p);
	}

	void CleanStage::onPrimitiveRemoving(Primitive* p)
	{
		getJointStage()->onPrimitiveRemoving(p);
		p->removeFromPipeline(this);
	}

	void CleanStage::onJointPrimitiveNulling(Joint* j, Primitive* nulling)
	{
		if (j->downstreamOfStage(this))
			getDownstreamWS()->onEdgeRemoving(j);
	}

	void CleanStage::onJointPrimitiveSet(Joint* j, Primitive* p)
	{
		if (j->getPrimitive(0) && j->getPrimitive(1) && j->getPrimitive(0) != j->getPrimitive(1))
		{
			if (!j->downstreamOfStage(this))
				getDownstreamWS()->onEdgeAdded(j);
		}
		else
		{
			if (j->downstreamOfStage(this))
				getDownstreamWS()->onEdgeRemoving(j);
		}
	}

	void CleanStage::onEdgeRemoving(Edge* e)
	{
		if (e->downstreamOfStage(this))
			getDownstreamWS()->onEdgeRemoving(e);
		e->removeFromPipeline(this);
	}
}
