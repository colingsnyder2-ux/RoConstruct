// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: no class headers were provided, so every layout and callee below is reconstructed
// from the disassembly. Exception-unwind state (the fs:[0] frame) is not reproduced.
// INFERRED: the five 0x18-byte members at +0x70..+0xd0 are modelled as a head-node container.
#include <G3D/System.h>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "util/Name.h"

struct HeadNode
{
	void* owner;
};

struct NodeContainer
{
	HeadNode* head; // +0x00
	int pad[2];     // +0x04, +0x08 left untouched
	int a;          // +0x0c
	int b;          // +0x10
	int c;          // +0x14
};

struct FormFactorEnumDesc
{
	const void* vtable; // +0x00
	char base[0x2c];    // EnumDescriptor base data up to +0x30
	char mapA[0x20];    // +0x30
	char mapB[0x20];    // +0x50
	NodeContainer c0;   // +0x70
	NodeContainer c1;   // +0x88
	NodeContainer c2;   // +0xa0
	NodeContainer c3;   // +0xb8
	NodeContainer c4;   // +0xd0
};

extern "C" int g_0094ab60;    // type_info for the enum type
extern "C" char g_00832db8[]; // INFERRED: vtable of the FormFactor enum descriptor
extern "C" void __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const void* ti);
extern "C" void __fastcall fn_00446110(void* self, int unusedEdx, void* a, void* b);
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);
extern "C" const void* fn_00553f90(const char* name, int n);
extern "C" int* __fastcall fn_005644a0(void* self, int unusedEdx, const void** key);

static inline void initContainer(NodeContainer* c)
{
	HeadNode* n = (HeadNode*)::operator new(4);
	if (n)
		n->owner = c;
	else
		n = 0;
	c->head = n;
	c->a = 0;
	c->b = 0;
	c->c = 0;
}

extern "C" FormFactorEnumDesc* __fastcall fn_0059c4a0(FormFactorEnumDesc* self, int unusedEdx)
{
	char t1, t2;
	fn_0056c590(self, 0, "FormFactor", &g_0094ab60);
	self->vtable = g_00832db8;
	fn_00446110(self->mapA, 0, &t2, &t1);
	fn_00446110(self->mapB, 0, &t2, &t1);
	initContainer(&self->c0);
	initContainer(&self->c1);
	initContainer(&self->c2);
	initContainer(&self->c3);
	initContainer(&self->c4);
	fn_0064d530(self, 0, 0, "Symmetric");
	fn_0064d530(self, 0, 1, "Brick");
	fn_0064d530(self, 0, 2, "Plate");
	const void* key = fn_00553f90("Block", -1);
	*fn_005644a0(self->mapB, 0, &key) = 1;
	return self;
}

// INFERRED: class names and layouts are unknown; these file-local types only
// reproduce the member offsets and the RTTI dynamic_cast used by the target.
struct RbxBaseObj
{
	virtual void anchor() = 0;
};

struct RbxDerivedObj : public RbxBaseObj
{
	char pad0[0x1e8 - 4];
	float valueA; // +0x1e8
	char pad1[0x328 - 0x1ec];
	float valueB; // +0x328
};

struct RbxOwner
{
	char pad[0x104];
	RbxBaseObj* target; // +0x104
};

extern "C" float __fastcall fn_0059eca0(RbxOwner* self, int unusedEdx)
{
	if (self->target)
	{
		RbxDerivedObj* d = dynamic_cast<RbxDerivedObj*>(self->target);
		if (d)
		{
			return 1.0f - (1.0f - d->valueA) * d->valueB;
		}
	}
	return 0.0f;
}

// INFERRED: unknown global holding the declared 'Position' name.
extern "C" const RBX::Name* g_009761b4;

extern "C" void fn_007f4310()
{
	g_009761b4 = &RBX::Name::declare("Position", 0x3ea);
}

// INFERRED: the two by-value 12-byte arguments are small POD structs whose first
// dword is a constant pointer into .rdata and whose other two dwords are zero.
struct RocArgA
{
	const void* p;
	int a;
	int b;
};

struct RocArgB
{
	const void* p;
	int a;
	int b;
};

extern "C" char g_0059d8a0[];
extern "C" char g_00598cb0[];
extern "C" char g_00976198[];

extern "C" int __fastcall fn_0059c860(
    void* self, int unusedEdx, const char* name, const char* member, RocArgB b, RocArgA a, int flags);

// INFERRED: static destructor registered with atexit
extern "C" void fn_007fdd90(void);

extern "C" void fn_007f4330(void)
{
	RocArgA a = {g_0059d8a0, 0, 0};
	RocArgB b = {g_00598cb0, 0, 0};
	fn_0059c860(g_00976198, 0, "CFrame", "Data", b, a, 5);
	atexit(fn_007fdd90);
}

// INFERRED: minimal local declarations, since no native headers were shown.
namespace RBX
{
	class Instance;

	namespace Reflection
	{
		class Type;
	}
}

typedef boost::shared_ptr<RBX::Instance> InstancePtr;

// RBX::Reflection::Value::convert<int>()
extern "C" int* __fastcall fn_0056ea60(void* self, int unusedEdx);
// RBX::Reflection::Type::singleton<shared_ptr<Instance>>()
extern "C" const RBX::Reflection::Type* fn_0056cae0();

// INFERRED: a reflection value holding a type pointer and a boost::any.
struct ReflValue
{
	const RBX::Reflection::Type* type;
	boost::any value;

	template<class T>
	void set(const T& v)
	{
		type = fn_0056cae0();
		value = v;
	}
};

// INFERRED: a single-inheritance target class, so the member pointer is 4 bytes.
class InvokeTarget
{
public:
	InstancePtr callFn(int);
};

typedef InstancePtr (InvokeTarget::*InstanceMethod)(int);

// INFERRED: a bound member-function descriptor, with the member pointer at +0x38 and the object offset at +0x3c.
struct InstanceMethodInvoker
{
	char pad[0x38];
	InstanceMethod fn;
	int thisAdjust;
};

extern "C" void __fastcall fn_0049b0b0(
    InstanceMethodInvoker* self, int unusedEdx, int object, ReflValue* result, void* args)
{
	result->set((((InvokeTarget*)(object + self->thisAdjust))->*(self->fn))(*fn_0056ea60(args, unusedEdx)));
}

// INFERRED: unnamed thiscall member (this in ecx, float[4] out on stack); signed 16-bit fields at +0x1c8..+0x1ce widened to float.
extern "C" void __fastcall fn_00489910(char* self, int unusedEdx, float* out)
{
	out[0] = (float)*(short*)(self + 0x1c8);
	out[1] = (float)*(short*)(self + 0x1ca);
	out[2] = (float)*(short*)(self + 0x1cc);
	out[3] = (float)*(short*)(self + 0x1ce);
}
