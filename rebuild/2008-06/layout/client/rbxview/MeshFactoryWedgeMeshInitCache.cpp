// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: the target is a cached factory. It looks up a 24-byte key
#include <new>
#include <G3D/CoordinateFrame.h>
#include "util/GuidRegistry.h"
#include <G3D/Color4.h>
#include <G3D/System.h>
#include <boost/thread/once.hpp> // 00557330 boost::call_once (Boostonce.cpp exact)
#include <limits>
#include <G3D/ReferenceCountedObject.h>
#include <windows.h>

extern "C"
{
void fn_004d98d0(); // once-init routine
extern long g_once_flag_0097274c;
extern char* g_registry_00972734; // singleton registry

int __fastcall fn_004e8720(void* self, int unusedEdx, int a1, int a2);
int __fastcall fn_005004d0(void* self, int unusedEdx, int a1, int a2, int a3);
int __fastcall fn_004ea000(void* self, int unusedEdx, int a1);
void __fastcall fn_00598fa0(void* self, int unusedEdx, int ptr); // ReferenceCountedPointer<Texture>::setPointer
}

namespace
{
	struct LockGuard
	{
		void* m;

		explicit LockGuard(void* mm) : m(mm) { ((RBX::GuidRegistryMutex*)m)->lock(); }

		~LockGuard() { ((RBX::GuidRegistryMutex*)m)->unlock(); }
	};

	struct Key
	{
		float x, y, z;
		int i;
		float u, v;
	};
}

extern "C" int fn_004ef7b0(const float* a, int b, const float* c)
{
	boost::call_once(fn_004d98d0, g_once_flag_0097274c);

	char* reg = g_registry_00972734;
	LockGuard guard(reg + 0x10);

	Key key;
	key.x = a[0];
	key.y = a[1];
	key.z = a[2];
	key.i = b;
	key.u = c[0];
	key.v = c[1];

	char* map = reg + 0x3c;

	// equal_range-style lookup: range[0] = lower bound, range[1] = upper bound
	int range[2];
	fn_004e8720(map, 0, (int)range, (int)&key);

	int endMarker = *(int*)(map + 0x18);

	if (range[1] == endMarker)
	{
		// not found: create and insert
		int mem = (int)::operator new(0x8c);
		int obj = 0;
		if (mem)
			obj = fn_005004d0((void*)mem, 0, (int)a, b, (int)c);
		int slot = fn_004ea000(map, 0, (int)&key);
		fn_00598fa0((void*)slot, 0, obj);
		return obj;
	}

	// found: return cached value stored in the node
	return *(int*)((char*)range[1] + 0x24);
}

// INFERRED: arg1 is a render-device-like object with vtable slots 0x38 (set frame) and 0x40 (draw).
// INFERRED: callees are named only by mangled symbol, so they use the fn_ convention.
struct Dev;

struct Dev
{
	void** vtbl;
};

struct Pts
{
	float* data; // INFERRED: array of 16-byte elements (x,y,z,w)
	int size;
};

extern const float kA; // 0x8249f8
extern const float kC; // 0x819bac
extern const float kB; // 0x8222f0

typedef void(__fastcall* SetFrameFn)(Dev*, int, void*);
typedef void(__fastcall* DrawFn)(Dev*, int, void*, void*, const void*);

extern "C" void __fastcall fn_00608890(Pts* self, int unusedEdx, Dev* dev)
{
	// INFERRED: one scratch block (CoordinateFrame, then per-item struct reuses it)
	float buf[16];
	void* cf = ::new (&buf[4]) G3D::CoordinateFrame;
	((SetFrameFn)dev->vtbl[0x38 / 4])(dev, 0, cf);

	for (int i = 0; i < self->size; ++i)
	{
		const float* p = self->data + i * 4;
		float x = p[0], y = p[1], z = p[2], w = p[3];
		buf[0] = 1.0f;
		buf[1] = kA;
		buf[2] = kA;
		buf[3] = kC;
		buf[4] = x;
		buf[5] = 0.0f;
		buf[6] = y;
		buf[7] = z;
		buf[8] = kB;
		buf[9] = w;
		((DrawFn)dev->vtbl[0x40 / 4])(dev, 0, &buf[4], &buf[0], &G3D::Color4::zero());
	}
}

// INFERRED: this is the static initializer for a G3D Vector3 constant
// (Vector3::inf) built from three inlined calls to G3D::inf().
// inf() holds a function-local static, which explains the repeated guard
// checks on the one guard bit at 0x96f020.
// INFERRED: the three destination floats are the x/y/z members of a global
// Vector3 at 0x973834.
extern float g_00973834;
extern float g_00973838;
extern float g_0097383c;

static inline double g3d_inf()
{
	static double i = std::numeric_limits<double>::infinity();
	return i;
}

extern "C" void fn_007f25e0()
{
	float x = (float)g3d_inf();
	float y = (float)g3d_inf();
	float z = (float)g3d_inf();
	g_00973834 = x;
	g_00973838 = y;
	g_0097383c = z;
}

// INFERRED: registry layout from offsets; globals named by address.
struct TreeNode
{
	TreeNode* left;
	TreeNode* parent;
	TreeNode* right;
};

extern "C" void __cdecl fn_004d9870(); // once initializer
extern "C" int __fastcall fn_004d8f10(void* self, int unusedEdx);
extern "C" void __fastcall fn_004d83e0(void* tree, int unusedEdx, TreeNode* root); // _Tree::_Erase (decal map)
extern "C" void __fastcall fn_004d8470(void* tree, int unusedEdx, TreeNode* root); // _Tree::_Erase (texture map)

extern char* g_registry_00972730;
extern long g_onceFlag_00972748;

namespace
{
	struct MutexGuard
	{
		void* m;

		explicit MutexGuard(void* mm) : m(mm) { ((RBX::GuidRegistryMutex*)m)->lock(); }

		~MutexGuard() { ((RBX::GuidRegistryMutex*)m)->unlock(); }
	};

	inline void clearTree(char* tree, void(__fastcall* erase)(void*, int, TreeNode*))
	{
		TreeNode* head = *(TreeNode**)(tree + 0x18);
		erase(tree, 0, head->parent);
		head = *(TreeNode**)(tree + 0x18);
		head->parent = head;
		head = *(TreeNode**)(tree + 0x18);
		*(int*)(tree + 0x1c) = 0;
		head->left = head;
		head = *(TreeNode**)(tree + 0x18);
		head->right = head;
	}
}

extern "C" void fn_004db220()
{
	boost::call_once(fn_004d9870, g_onceFlag_00972748);
	char* reg = g_registry_00972730;
	MutexGuard lock(reg + 0x10);

	fn_004d8f10(reg, 0);
	*(int*)(reg + 0xc) = 0x14;
	*(int*)(reg + 4) = 0;
	void* buf = G3D::System::alignedMalloc(0x50, 0x10);
	*(void**)(reg + 8) = buf;
	G3D::System::memset(buf, 0, *(int*)(reg + 0xc) * 4);

	clearTree(reg + 0x1c, fn_004d83e0);
	clearTree(reg + 0x3c, fn_004d8470);
}

struct Local_004d8700
{
	int f(int a, int b, int c);
};

// INFERRED: convertToValue(const std::string&, CoordinateFrame&) takes a single stack arg here (pointer to the 2-dword local)
extern "C" bool __cdecl fn_0060a2f0(int* p);

extern "C" char g_00826be8[]; // INFERRED: unnamed global at 0x00826be8 in the original

// INFERRED: the callee takes (const std::string&, CoordinateFrame&) style args; modeled as the analog's
// pointer-to-local with the two string-ish dwords stored in the local, matching the verified analog.
struct Local_004d8760
{
	int f(int a, int b, int c);
};

extern "C" bool __cdecl fn_0060a2f0(int* p);

extern "C" Local_004d8760* __fastcall fn_004d8760(Local_004d8760* self, int unusedEdx, int a, int b, int c)
{
	int local[2];
	local[0] = a;
	local[1] = b;
	*(int*)self = 0;
	if (!fn_0060a2f0(local))
	{
		int* p = (int*)((char*)self + 8);
		if (p)
		{
			p[0] = local[0];
			p[1] = local[1];
		}
		*(int*)self = ((int)&g_00826be8);
		return self;
	}
	*(int*)self = 0;
	return self;
}

// INFERRED: the original defines a static SignalDesc in RunStateOwner.cpp.
// A header for this template is not available, so a minimal local declaration is used.
// Its constructor is emitted at 0x556960 and the destructor at 0x7fc810 (the atexit handler).

namespace RBX
{
	class RunService;

	namespace Reflection
	{
		template<class C, class Sig>
		class SignalDesc
		{
		public:
			SignalDesc(const char* name, const char* arg0);
			~SignalDesc();
		};
	}

	// INFERRED: the object lives at 0x973b40 as a static of type SignalDesc<RunService, void(float)>
	static Reflection::SignalDesc<RunService, void(float)> event_Heartbeat("Heartbeat", "interval");
}

// INFERRED: minimal local stand-ins for the types involved (no headers were provided).
struct RcObject
{
	virtual void* deleting_dtor(unsigned flags) = 0;
	volatile LONG refCount;
};

struct LevelPtr
{
	RcObject* p;
	~LevelPtr();
};

struct DerivedBuilder
{
	void* vtbl;
	char base[0x1c];
	float f20;
	int i24;
};

// INFERRED: vtable of the derived builder class (unknown global at 0x00827194)
extern "C" void* g_00827194[];

// ReferenceCountedObject::zeroWeakPointers

// LevelBuilder::LevelBuilder(ReferenceCountedPointer<Level>&, 3 floats by value, int)
extern "C" DerivedBuilder* __fastcall fn_00500d80(
    DerivedBuilder* self, int unusedEdx, LevelPtr& level, float x, float y, float z, int arg);

inline LevelPtr::~LevelPtr()
{
	if (p)
	{
		if (InterlockedDecrement(&p->refCount) == 0)
		{
			((G3D::ReferenceCountedObject*)p)->ReferenceCountedObject_zeroWeakPointers();
			if (p)
				p->deleting_dtor(1);
		}
	}
}

extern "C" DerivedBuilder* __fastcall fn_004fdaf0(
    DerivedBuilder* self, int unusedEdx, LevelPtr level, float a, float y, float b, int arg5, int arg6, float arg7)
{
	const float* p1 = (b < a) ? &b : &a;
	const float* p2 = (b < a) ? &b : &a;
	fn_00500d80(self, 0, level, *p2, y, *p1, arg5);
	self->f20 = arg7;
	self->vtbl = g_00827194; // INFERRED: vtable of derived class
	self->i24 = arg6;
	return self;
}

// ---- merged from MeshCtorLevelBuilder.cpp ----
namespace MeshCtorLevelNs {
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: no native headers were visible, so all types and callees are declared locally.
// INFERRED: this is a Mesh-derived constructor that builds one Level via a LevelBuilder.
// INFERRED: the exact LevelBuilder layout and the mapToUvw_Legacy signature are guesses.

struct Vec3
{
	float x, y, z;
};

struct Vec2
{
	float x, y;
};

struct MeshSelf;

extern "C"
{
// INFERRED: vtable of the derived mesh class (unknown global)
extern void* g_008271b8[];

void __fastcall fn_00548570(void* self, int unusedEdx);                // Mesh::Mesh()
void* __fastcall fn_004dd2e0(void* self, int unusedEdx, int prim);     // Level::Level(Primitive)
void __fastcall fn_004dcbb0(void* arr, int unusedEdx, void* rcpLevel); // Array<RCP<Level>>::append
void __fastcall fn_00598fa0(void* slot, int unusedEdx, void* p);       // RCP::setPointer
int __fastcall fn_004fdaf0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7);
// INFERRED: 3 visible args (hidden return, vector, face).
Vec3* fn_005ec9d0(Vec3* out, const Vec3* v, int face);
Vec2* __fastcall fn_005185d0(void* self, int unusedEdx);                          // x0y0 (returns pointer to data)
void __fastcall fn_00500ca0(void* builder, int unusedEdx, int face, int purpose); // buildFace
}

static inline int fbits(float f)
{
	union {
		float f;
		int i;
	} u;

	u.f = f;
	return u.i;
}

struct RcObj
{
	void** vtbl;
	volatile LONG refCount;
};

static void releaseRc(RcObj* p)
{
	if (p)
	{
		if (InterlockedDecrement(&p->refCount) == 0)
		{
			((G3D::ReferenceCountedObject*)p)->ReferenceCountedObject_zeroWeakPointers();
			((void(__thiscall*)(void*, int))p->vtbl[0])(p, 1);
		}
	}
}

extern "C" MeshSelf* __fastcall fn_005004d0(
    MeshSelf* self, int unusedEdx, const Vec3* size, int face, const Vec2* scale)
{
	fn_00548570(self, 0);
	// INFERRED: derived-class vtable assignment
	*(void***)self = g_008271b8;

	const float* pz = &size->z;
	const float* pm = (size->x > *pz) ? pz : &size->x;
	// INFERRED: bevel factor constant (global float in original)
	float bevel = *pm * 0.1f;

	RcObj* level = 0;
	void* mem = (void*)::operator new(0x28);
	if (mem)
		level = (RcObj*)fn_004dd2e0(mem, 0, 5);

	RcObj* held = 0;
	if (level)
	{
		held = level;
		InterlockedIncrement(&level->refCount);
	}
	fn_004dcbb0((char*)self + 0xc, 0, &held);
	releaseRc(held);

	void* slot = 0;
	fn_00598fa0(&slot, 0, level);

	char builder[0x40];
	fn_004fdaf0(builder, 0, (int)slot, fbits(size->x), fbits(size->y), fbits(size->z), 0, 9, fbits(bevel));

	Vec3 uvw;
	Vec3* r = fn_005ec9d0(&uvw, size, face);
	Vec2* xy = fn_005185d0(r, 0);
	// INFERRED: scale constant (global float in original)
	const float k = 1.0f;
	float a = xy->x * k;
	float b = k * xy->y;
	*(float*)(builder + 0x18) = a / scale->x;
	*(float*)(builder + 0x1c) = b / scale->y;

	fn_00500ca0(builder, 0, face, 1);

	releaseRc(*(RcObj**)(builder + 0xc));
	return self;
}

}
