// 2008-06 native RBX::ViewNew::MaterialFactory lookups (inactive), rows of the original MaterialFactory unit
// (ctor 004f0920 .. getMaterial 004f1c60): getSurfacesTexture 004f0a20, the material-cache singleton (ctor 004f1990,
// call_once initializer 004f1a00, pointer 00972880, once flag 00972884), getMegaMaterial 004f1a60, getMaterial 004f1c60.
// getSurfacesTexture identity: its only caller getMaterial 004f1c60 passes the BrickColor::color3 005b6270 result by
// value (three fstp into `sub esp, 0xc`) with a hidden result and this = the factory; the body loads +0x4
// (surfacesTexture, filled by the ctor from createPartTexture "textures\surfaces.png") and calls TextureProxyBase slot 7
// shade(color, TextureProxyBaseRef()) into the result, then releases the null temporary.
// Donor: tools/openrbx Client/RbxView/MaterialFactory.cpp getSurfacesTexture / getMegaMaterial / getMaterial.
// Flags from ViewRbxGfxConstructor2008.cpp (the MaterialFactory ctor 004f0920 unit); /D_AFXDLL because the runner
// force-includes afx.h for /EH sources (the client is an MFC-DLL application, mfcs90.lib).
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include <windows.h>
#include <map>
#include <boost/thread/once.hpp>
#include <boost/thread/recursive_mutex.hpp>
#include "v8datamodel/BrickColor.h"

namespace G3D { class TextureManager; }
#include "RbxGraphics/TextureProxyBase2008.h"
#include "RenderLib/Material2008.h"

// Unit-local declaration of RBX::ViewNew::MaterialFactory: the union of the two profile copies
// materialfactory-surfaces/ViewNew/MaterialFactory2008.h (layout, ctor, getSurfacesTexture) and
// partmaterial-profile/ViewNew/MaterialFactory2008.h (Attributes, getMegaMaterial, getMaterial), member for member
// as those headers declare them. Each copy lacks the other's members, so neither can be included here. Proposal:
// merge both into ViewNew/MaterialFactory2008.h and include it instead.
namespace RBX
{
	namespace RenderBase
	{
		// 00551730 (AppUnit550AggregateChunk.cpp; declared in RenderLib/AggregateChunk2008.h).
		MaterialBase* createMaterial();
	}

	namespace ViewNew
	{
		class MaterialFactory
		{
			// INFERRED: four reference-counted fields from destructor 004d7460; names follow donor.
			G3D::ReferenceCountedPointer<TextureProxyBase> megaTexture;
			G3D::ReferenceCountedPointer<TextureProxyBase> surfacesTexture;
			G3D::ReferenceCountedPointer<TextureProxyBase> fileMeshTexture;
			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> fileMeshMaterial;
		public:
			// INFERRED: 12-byte material-cache key used by the 2008 comparator.
			struct Attributes
			{
				BrickColor color;
				float transparency;
				float reflectance;
				bool operator<(const Attributes& other) const;
			};
			// INFERRED: 004d9aa3 passes textureManager to constructor 004f0920.
			MaterialFactory(G3D::TextureManager*);
			~MaterialFactory();                                          // 004d7460
			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> getMegaMaterial(Attributes attributes); // 004f1a60
			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> getMaterial(Attributes attributes);     // 004f1c60
			// INFERRED: 004f0a20 (thiscall, hidden result, Color3 by value, ret 0x10); name and shape follow the donor
			// tools/openrbx Client/RbxView/MaterialFactory.cpp getSurfacesTexture: surfacesTexture (+0x4) shade (slot 7).
			G3D::ReferenceCountedPointer<TextureProxyBase> getSurfacesTexture(G3D::Color3 tint);
		};
	}
}

namespace RBX { namespace ViewNew {

// 00941d5c / 00941d60: writable .data floats loaded by both lookups (donor `static float specular = 0.9f, shiny = 50.0f`).
static float specular = 0.9f;
static float shiny = 50.0f;

namespace {
// INFERRED: name. The 2007 donor keeps database / megaDatabase as MaterialFactory members; the 2008 lookups instead
// share one heap object (operator new 0x4c in 004f1a00): two map<Attributes, WeakReferenceCountedPointer<MaterialBase>>
// at +0x0 / +0x20 (map ctor 004f0fc0 twice in 004f1990; getMaterial searches +0x0, getMegaMaterial +0x20) and a
// boost::recursive_mutex at +0x40 (ctor 00563070, do_lock 00563090 / do_unlock 005630e0 through an inlined scoped_lock).
typedef std::map<MaterialFactory::Attributes, G3D::WeakReferenceCountedPointer<RenderBase::MaterialBase> > Database;
struct Databases
{
	Database database;
	Database megaDatabase;
	boost::recursive_mutex mutex;
};
Databases* databases;                              // 00972880
boost::once_flag databasesFlag = BOOST_ONCE_INIT;  // 00972884

// 004f1a00 (boost::call_once target; new 0x4c, ctor 004f1990, stores 00972880).
void initDatabases()
{
	databases = new Databases;
}

// Atomic weak->strong lock: prevents G3D WeakReferenceCountedPointer::createStrongPtr()
// from resurrecting a dying MaterialBase (refCount == 0) during Reset/render race.
G3D::ReferenceCountedPointer<RenderBase::MaterialBase> tryLockWeak(
	G3D::WeakReferenceCountedPointer<RenderBase::MaterialBase>& weak)
{
	RenderBase::MaterialBase* volatile* pSlot =
		reinterpret_cast<RenderBase::MaterialBase* volatile*>(reinterpret_cast<char*>(&weak) + 4);
	RenderBase::MaterialBase* raw = *pSlot;
	if (!raw) return G3D::ReferenceCountedPointer<RenderBase::MaterialBase>();
	volatile long* rc = reinterpret_cast<volatile long*>(reinterpret_cast<char*>(raw) + 4);
	for (;;) {
		long c = *rc;
		if (c <= 0) {
			for (int i = 0; i < 4000 && *pSlot == raw; ++i) Sleep(0);
			return G3D::ReferenceCountedPointer<RenderBase::MaterialBase>();
		}
		if (InterlockedCompareExchange(rc, c + 1, c) == c) {
			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> out(raw);
			InterlockedDecrement(rc);
			return out;
		}
	}
}
}

// 004f0a20. INFERRED: a named null base reference (the donor passes a temporary); with the temporary the load of
// +0x4 is scheduled before the EH-state store, the named local gives the original order.
G3D::ReferenceCountedPointer<TextureProxyBase> MaterialFactory::getSurfacesTexture(G3D::Color3 tint)
{
	TextureProxyBaseRef base;
	return surfacesTexture->shade(tint, base);
}

// 004f1a60 (thiscall, hidden result, Attributes by value, ret 0x10; callers Part::getMaterial 004eb190).
G3D::ReferenceCountedPointer<RenderBase::MaterialBase> MaterialFactory::getMegaMaterial(Attributes attributes)
{
	boost::call_once(initDatabases, databasesFlag);
	Databases* d = databases;
	boost::recursive_mutex::scoped_lock lock(d->mutex);

	Attributes filteredAttributes = {BrickColor::legoGray(), attributes.transparency, attributes.reflectance};

	G3D::ReferenceCountedPointer<RenderBase::MaterialBase> result;
	Database::iterator iter = d->megaDatabase.find(filteredAttributes);
	if (iter != d->megaDatabase.end()) {
		result = tryLockWeak(iter->second);
	}

	if (result.isNull()) {
		result = RenderBase::createMaterial();
		// INFERRED: the 2008 body reads the filtered copy (004f1b98 / 004f1bc5 load +0x30 / +0x34, not the arguments).
		if (filteredAttributes.transparency == 1.0f) {
			result->appendEmptyLevel();
		}
		else {
			result->appendLevel(megaTexture, G3D::Color3::white(), specular, shiny, filteredAttributes.reflectance, filteredAttributes.transparency);
		}
		d->megaDatabase[filteredAttributes] = result;
	}

	return result;
}

// 004f1c60 (thiscall, hidden result, Attributes by value, ret 0x10; callers Part::getMaterial 004eb190).
G3D::ReferenceCountedPointer<RenderBase::MaterialBase> MaterialFactory::getMaterial(Attributes attributes)
{
	boost::call_once(initDatabases, databasesFlag);
	Databases* d = databases;
	boost::recursive_mutex::scoped_lock lock(d->mutex);

	G3D::ReferenceCountedPointer<RenderBase::MaterialBase> result;
	Database::iterator iter = d->database.find(attributes);
	if (iter != d->database.end()) {
		result = tryLockWeak(iter->second);
	}

	if (result.isNull()) {
		G3D::Color3 color3 = attributes.color.color3();
		G3D::ReferenceCountedPointer<TextureProxyBase> texture = getSurfacesTexture(color3);

		result = RenderBase::createMaterial();
		if (attributes.transparency == 1.0f) {
			result->appendEmptyLevel();
		}
		else {
			result->appendLevel(texture, G3D::Color3::WHITE, specular, shiny, attributes.reflectance, attributes.transparency);
		}
		d->database[attributes] = result;
	}

	return result;
}
} }

// RBX::AdornRbxGfx mesh-cache lookup as compiled into the June 2008 client (inactive native recovery).
// Same original unit as AdornRbxGfx.cpp (image block 0066f900..006743eb). Declarations: RbxGraphics/AdornRbxGfx2008.h.
#include "RbxGraphics/AdornRbxGfx2008.h"

// Declaration: RbxGraphics/AdornRbxGfx2008.h (private, after releaseSubEntities; added in batch 37, so the former
// ADORNRBXGFX_HEADER_DECLARES_GETMESH guard is gone). Measured in batch 35 against a scratch header: 006712e0 and its
// __ehhandler 007dc8e3 compile byte-identical.
namespace RBX
{
    // 006712e0 (thiscall, ret 0x20 = hidden MeshPtr return + std::string by value): called by box 00671fd0,
    // sphere 00672ba0 and ray 006735a0 right after they build a mesh name with _snprintf; meshes (+0x78)
    // find 006710e0, MeshPtr copy ctor (rgmain import) on node +0x28 (value of pair<const string, MeshPtr>) when
    // found, MeshPtr() otherwise, then ~basic_string on the by-value name. EH: __ehhandler 007dc8e3, unwind
    // funclets 007dc8c0 / 007dc8c9.
    // INFERRED: the method name (registry placeholder func_006712e0); the signature is from the call sites.
    // The declare-then-assign iterator (not copy-initialisation) is what reads the find result through eax
    // as the original does (copy-initialisation reads the RVO slot and is 194 bytes).
    Ogre::MeshPtr AdornRbxGfx::getMesh(std::string name)
    {
        std::map<std::string, Ogre::MeshPtr>::iterator it;
        it = meshes.find(name);
        if (it != meshes.end())
            return it->second;
        return Ogre::MeshPtr();
    }
}

// INFERRED: object whose first dword is a pointer/handle; returns true when it is null.
struct fn_0054112_Obj {
    void* first;
};

extern "C" bool __fastcall fn_00541120(fn_0054112_Obj* self, int unusedEdx)
{
    return self->first == 0;
}

// INFERRED: no class header was provided, so this minimal ConvexHull2 template
// is declared locally to produce the right mangled name. The members of
// SortedVertex are guesses, and the body forwards to fn_00544500 and returns
// its result as a bool.

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);
extern "C" char __fastcall fn_00402410(void* self, int unusedEdx);

// INFERRED: checked vector iterator operator- (body AutoRecover_00544500.cpp).
extern "C" int __fastcall fn_00544500(void* self, int unusedEdx, void* other)
{
    struct VecIter { int proxy; int* ptr; };
    VecIter* a = (VecIter*)self;
    VecIter* b = (VecIter*)other;
    if (!fn_00402410(self, 0) ||
        !reinterpret_cast<std::_Iterator_base_aux*>(self)->_Same_container(
            *reinterpret_cast<std::_Iterator_base_aux*>(other))) {
        _invalid_parameter_noinfo();
    }
    return (int)(a->ptr - b->ptr);
}

namespace Wml {

template <class Real>
class ConvexHull2 {
public:
    class SortedVertex {
    public:
        // INFERRED: layout of the members is a guess (a 2D point plus an index)
        Real x, y;
        int  index;

        bool operator==(const SortedVertex& rkV) const;
    };
};

template <>
bool ConvexHull2<float>::SortedVertex::operator==(const SortedVertex& rkV) const
{
    return fn_00544500(const_cast<SortedVertex*>(this), 0, (void*)&rkV);
}

template <class Real>
class ConvexHull3 {
public:
    class Triangle {
    public:
        virtual ~Triangle();
    };
};

} // namespace Wml

namespace G3D { class VertexAndPixelShader; }

// INFERRED: this looks like a destructor body. It destroys a Wml ConvexHull3<float>::Triangle
// member at offset 0xc, then runs the base/cleanup helper fn_00540370 on the object.
// The original SEH frame (try level 0 then -1) comes from the member's unwind registration.
// This file does not reproduce that frame.

extern "C" void __fastcall fn_005411e0(void* self, int unusedEdx)
{
    reinterpret_cast<Wml::ConvexHull3<float>::Triangle*>(static_cast<char*>(self) + 0xc)->Wml::ConvexHull3<float>::Triangle::~Triangle(); // 00540e20 ??1Triangle@?$ConvexHull3@M@Wml@@UAE@XZ
    reinterpret_cast<G3D::ReferenceCountedPointer<G3D::VertexAndPixelShader>*>((char*)self + 8)->~ReferenceCountedPointer(); // 00540370 -> zeroPointer at this+8 (AutoRecover_00540370.cpp)
}

// INFERRED: cache lookup of a material by tint, with a weak-pointer map under GuidRegistryMutex.
// Signature guessed from the disassembly (ret 16: out pointer plus Color3 passed by value in 3 dwords).
// Every callee is declared as an opaque fn_ extern. The body is only a best-effort sketch. It has not been compiled or diffed.

#include "util/GuidRegistry.h"

struct Color3Args { float r, g, b; };

// (fn_00557330 boost::call_once declaration removed 2026-12-12: no call sites in this TU.)
namespace PlayerNativeMaterial {
class MaterialBase : public G3D::ReferenceCountedObject {};
struct Attributes {
    float r, g, b;
    bool operator<(const Attributes& o) const { return r < o.r || (r == o.r && (g < o.g || (g == o.g && b < o.b))); }
};
}
#include <map>
extern "C" void* __fastcall fn_004f0a20(void* self, int unusedEdx, void* out, Color3Args tint); // getSurfacesTexture
// (fn_00551730 declaration removed 2026-12-12: no call sites in this TU.)
extern "C" void __fastcall fn_00598fa0(void* ptr, int unusedEdx, void* p);                // setPointer

extern void* g_materialCache; // INFERRED: 0x972880 map object, mutex at +0x40

extern "C" void** __fastcall fn_004f1c60(void* self, int unusedEdx, void** out, float r, float g, float b)
{
    void* cache = g_materialCache;
    void* mutex = (char*)cache + 0x40;
    reinterpret_cast<RBX::GuidRegistryMutex*>(mutex)->lock(); // 00563090 GuidRegistryMutex::lock
    *out = 0;
    // INFERRED: find(key); on miss build a new material for the tint and cache it via map[key] = ptr.
    Color3Args tint = { r, g, b };
    void* mat = fn_004f0a20(self, 0, 0, tint);
    fn_00598fa0(out, 0, mat);
    reinterpret_cast<std::map<PlayerNativeMaterial::Attributes, G3D::WeakReferenceCountedPointer<PlayerNativeMaterial::MaterialBase>>*>(cache)->operator[](*reinterpret_cast<const PlayerNativeMaterial::Attributes*>(&tint)) =
        *reinterpret_cast<G3D::ReferenceCountedPointer<PlayerNativeMaterial::MaterialBase>*>(out); // 004f1710 map::operator[] + 004f0c40 weak = strong
    reinterpret_cast<RBX::GuidRegistryMutex*>(mutex)->unlock(); // 005630e0 GuidRegistryMutex::unlock
    return out;
}

// INFERRED: this is std::vector<ConvexClipper<float>::Vertex>::_Ufill(dest, count, val),
// returning dest + count. Vertex is 4 bytes (the return uses a *4 scale).
// The allocator lives at this+8; the debug-iterator proxy is not modelled.
struct Vertex
{
    int v;
};

struct VertexAllocator
{
    char dummy;
};

struct VertexVector
{
    int pad0;
    int pad1;
    VertexAllocator alloc; // at +8
};

// std::_Uninit / unchecked_uninitialized_fill_n<Vertex*, unsigned, Vertex, allocator<Vertex>>
#include <memory>
// 00545f50: stdext::unchecked_uninitialized_fill_n for ConvexClipper<float>::Vertex (registry mangled name).
namespace Wml { template <class Real> class ConvexClipper { public: class Vertex { public: int v; }; class Face { public: int v; }; }; }
struct FaceVec552ec0 : std::vector<Wml::ConvexClipper<float>::Face> {
    void destroyRange(Wml::ConvexClipper<float>::Face* f, Wml::ConvexClipper<float>::Face* l) { _Destroy(f, l); }
};

extern "C" Vertex* __fastcall fn_00541540(VertexVector* self, int unusedEdx, Vertex* first, unsigned int count, const Vertex* val)
{
    stdext::unchecked_uninitialized_fill_n(reinterpret_cast<Wml::ConvexClipper<float>::Vertex*>(first), count, *reinterpret_cast<const Wml::ConvexClipper<float>::Vertex*>(val), *reinterpret_cast<std::allocator<Wml::ConvexClipper<float>::Vertex>*>(&self->alloc)); // 00545f50
    return first + count;
}

// INFERRED: this is std::set<int>::_Tidy() (erase(begin(), end()), destroy the
// head node's pointer fields, deallocate the head, zero the head and size).

struct Iter8 { int a; int b; };

#include <OgreQuaternion.h>
// 005409b0: Quaternion construction from AxisAngleHolder {Vector3 axis(+0), Radian* angle(+0x18)}
// (body AutoRecover_005409b0.cpp).
extern "C" Iter8* __fastcall fn_005409b0(void* self, int unusedEdx, Iter8* out)
{
    new (out) Ogre::Quaternion(*reinterpret_cast<Ogre::Radian*>(*(void**)((char*)self + 0x18)), *reinterpret_cast<Ogre::Vector3*>(self));
    return out;
}
// 0054f140: std::_Tree<_Tset_traits<int,...>>::begin() (registry ?begin@?$_Tree@V?$_Tset_traits@HU?$less@H@std@@V?$allocator@H@2@$0A@@std@@@std@@QAE?AViterator@12@XZ).
extern "C" int __fastcall fn_00542fe0(void* self, int unusedEdx, Iter8* ret, int a2, int a3, int a4, int a5);
// INFERRED: the disassembly shows "add esp,4" after these two, so they are cdecl.
// _Tree node accessors: _Left field address (+0, body AutoRecover_0054c630.cpp),
// _Parent (+4, Coll3_0054c640.cpp), _Right (+8, AutoRecover_00541da0.cpp).
extern "C" inline int fn_0054c630(int node) { return node; }
extern "C" inline int fn_0054c640(int node) { return node + 4; }
extern "C" inline int fn_00541da0(int node) { return node + 8; }
// 0054f900: std::allocator<_Node*>::destroy in _Tidy (xtree: _Alptr.destroy(&_Left/_Parent/_Right(_Myhead))).
// 00543610: std::allocator<_Node*>::deallocate for std::set<int> nodes (R2_BucketAlloc_00543610.cpp pattern).
#include <set>
typedef std::_Tree_nod<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> > SetIntNode;

extern "C" void __fastcall fn_00541ca0(void* self, int unusedEdx)
{
    char* p = (char*)self;
    Iter8 tmpEnd;
    Iter8 tmpBegin;
    Iter8 tmpRet;

    Iter8 endIt = *fn_005409b0(self, 0, &tmpEnd);
    reinterpret_cast<Iter8&>(tmpBegin) = reinterpret_cast<Iter8&>(reinterpret_cast<std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> >*>(self)->begin());
    Iter8 beginIt = tmpBegin; // 0054f140

    fn_00542fe0(self, 0, &tmpRet, beginIt.a, beginIt.b, endIt.a, endIt.b);

    reinterpret_cast<std::allocator<SetIntNode*>*>(p + 0x10)->destroy(reinterpret_cast<SetIntNode**>(fn_0054c630(*(int*)(p + 0x18)))); // 0054f900
    reinterpret_cast<std::allocator<SetIntNode*>*>(p + 0x10)->destroy(reinterpret_cast<SetIntNode**>(fn_0054c640(*(int*)(p + 0x18)))); // 0054f900
    reinterpret_cast<std::allocator<SetIntNode*>*>(p + 0x10)->destroy(reinterpret_cast<SetIntNode**>(fn_00541da0(*(int*)(p + 0x18)))); // 0054f900
    reinterpret_cast<std::allocator<SetIntNode>*>(p + 0xc)->deallocate(reinterpret_cast<SetIntNode*>(*(int*)(p + 0x18)), 1); // 00543610

    *(int*)(p + 0x18) = 0;
    *(int*)(p + 0x1c) = 0;
}

// INFERRED: std::set<int> node pool-like container; fields +0xc begin, +0x10 size, +0x14 end, node size 0x28
struct Holder {
    int pad0;
    int pad4;
    int pad8;
    int* first;
    int* last;
    int* end;
    void clear();
};

extern "C" int __fastcall fn_005442f0(void* self, int unusedEdx, int a1, int a2);
// 00543610: std::allocator<_Node*>::deallocate for std::set<int> nodes (registry mangled name).

extern "C" void __fastcall fn_00542500(Holder* self, int unusedEdx)
{
    if (self->first) {
        fn_005442f0(self, 0, (int)self->first, (int)self->last);
        reinterpret_cast<std::allocator<SetIntNode>*>((char*)self + 8)->deallocate(reinterpret_cast<SetIntNode*>(self->first), ((int)self->end - (int)self->first) / 0x28); // 00543610
    }
    self->first = 0;
    self->last = 0;
    self->end = 0;
}

// INFERRED: object holds a std::set<int> at offset 8; the target is its (non-inlined) destructor wrapper.
// 00540dc0: std::_Tree<_Tset_traits<int,...>> destructor (registry ??1?$_Tree@V?$_Tset_traits@HU?$less@H@std@@V?$allocator@H@2@$0A@@std@@@std@@QAE@XZ).
extern "C" void __fastcall fn_005404d0(char* self, int unusedEdx)
{
    reinterpret_cast<std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> >*>(self + 8)->std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> >::~_Tree(); // 00540dc0
}

// INFERRED: no class header was available. The layout is a guess from the disassembly:
// two bytes, a float at +4, and a G3D::ReferenceCountedPointer<Texture> at +8.
struct TexturePtrOpaque {
    void* ptr;
};

struct TextureSlot {
    char  b0;
    char  b1;
    float f;
    TexturePtrOpaque tex;
};

// 004f0820: G3D::ReferenceCountedPointer<G3D::Texture> copy constructor (registry mangled name).

// INFERRED: this is a copy constructor of an unnamed class, so it takes the
// source object by pointer and returns the destination.
extern "C" TextureSlot* __fastcall fn_005429e0(TextureSlot* self, int unusedEdx, const TextureSlot* other)
{
    self->b0 = other->b0;
    self->b1 = other->b1;
    self->f  = other->f;
    new (&self->tex) G3D::ReferenceCountedPointer<G3D::Texture>(*reinterpret_cast<const G3D::ReferenceCountedPointer<G3D::Texture>*>(&other->tex)); // 004f0820
    return self;
}

// INFERRED: this is the std::_Tree iterator increment (_Inc) with a checked-iterator
// validity test in front. The node accessors are helpers (_Isnil, _Right, _Min, _Parent).

// The call goes through an import-table slot, so declare it dllimport.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

struct TreeIter {
    int _unused0;
    int _Ptr; // node pointer at +4
};

// INFERRED: no stack argument is pushed at the call site, so the a1 parameter is dropped.
// INFERRED: validity test - first dword member non-null (body AutoRecover_00402410.cpp).
extern "C" inline char __fastcall fn_00402410(void* self, int unusedEdx) { return *(void**)self != 0; }
// _Isnil(node): field-address accessor at +0x15 (bodies AutoRecover_00541d90.cpp, Coll3_00541d90.cpp).
extern "C" inline int fn_00541d90(int node) { return node + 0x15; }
extern "C" int fn_00541da0(int a1);
// INFERRED: walks _Left links until _Isnil(left) is set; returns the node (body
// AutoRecover_00545510.cpp, adapted to the recovered inline accessors).
extern "C" int fn_00545510(int node)
{
    for (;;) {
        int left = *(int*)fn_0054c630(node);
        if (*(char*)fn_00541d90(left) != 0)
            return node;
        node = left;
    }
}
// INFERRED: the call site pushes one arg and the caller cleans up (cdecl), despite the
// thiscall guess in the hint.
extern "C" int fn_0054c640(int a1);

extern "C" void __fastcall fn_005445d0(TreeIter* self, int unusedEdx)
{
    if (!fn_00402410(self, 0))
        _invalid_parameter_noinfo();

    if (*(char*)fn_00541d90(self->_Ptr) != 0) {
        _invalid_parameter_noinfo();
        return;
    }

    int right = *(int*)fn_00541da0(self->_Ptr);
    if (*(char*)fn_00541d90(right) == 0) {
        self->_Ptr = fn_00545510(*(int*)fn_00541da0(self->_Ptr));
        return;
    }

    int node;
    for (;;) {
        node = *(int*)fn_0054c640(self->_Ptr);
        if (*(char*)fn_00541d90(node) != 0)
            break;
        if (self->_Ptr != *(int*)fn_00541da0(node))
            break;
        self->_Ptr = node;
    }
    self->_Ptr = node;
}

// INFERRED: std::set<int> _Buyheadnode-style init; only the code up to the jmp at 0x54562a is shown.
// INFERRED: allocators sit at this+0xc (node alloc) and this+0x10 (pointer alloc).
// 00550e10: std::allocator<_Node>::allocate for std::set<int> nodes (cf. deallocate 00543610).
// 00550e30: std::allocator<_Node*>::construct in _Buynode (xtree: _Alptr.construct(&_Left/_Parent/_Right(_Wherenode), 0)).
// disasm shows "add esp, 4" after each call, so these are cdecl; the inferred __thiscall convention does not match.
extern "C" int fn_0054c630(int node);
extern "C" int fn_0054c640(int node);
extern "C" int fn_00541da0(int node);

struct SetImpl {
    char pad[0xc];
    char nodeAlloc;   // +0xc
    char pad2[3];
    char ptrAlloc;    // +0x10
};

extern "C" void __fastcall fn_00545550(SetImpl* self, int unusedEdx)
{
    int node = (int)reinterpret_cast<std::allocator<SetIntNode>*>(&self->nodeAlloc)->allocate(1); // 00550e10
    int count = 0;
    int nullPtr = 0;

    int left = fn_0054c630(node);
    reinterpret_cast<std::allocator<SetIntNode*>*>(&self->ptrAlloc)->construct(reinterpret_cast<SetIntNode**>(left), reinterpret_cast<SetIntNode*>(nullPtr)); // 00550e30
    ++count;

    int nullPtr2 = 0;
    int parent = fn_0054c640(node);
    reinterpret_cast<std::allocator<SetIntNode*>*>(&self->ptrAlloc)->construct(reinterpret_cast<SetIntNode**>(parent), reinterpret_cast<SetIntNode*>(nullPtr2)); // 00550e30
    ++count;

    int nullPtr3 = 0;
    int right = fn_00541da0(node);
    reinterpret_cast<std::allocator<SetIntNode*>*>(&self->ptrAlloc)->construct(reinterpret_cast<SetIntNode**>(right), reinterpret_cast<SetIntNode*>(nullPtr3)); // 00550e30
}

// INFERRED: std::vector<Vertex>::operator[] with checked-iterator debug-less assert (_invalid_parameter_noinfo); element size 0x28, begin pointer at +0xc.
struct ClipVertex { char data[0x28]; };

struct ClipVertexVector {
    int pad0;
    int pad1;
    int pad2;
    ClipVertex* first;
    ClipVertex* last;
    ClipVertex* end;
    unsigned size() const;
    ClipVertex& operator[](unsigned i) const;
};

#include <vector>
// 00546400: std::vector<Wml::ConvexClipper<double>::Vertex>::size() (registry mangled name).
extern "C" void __stdcall _invalid_parameter_noinfo_stub(void);
extern "C" void (__cdecl *__imp__invalid_parameter_noinfo)(void);

extern "C" ClipVertex* __fastcall fn_00546290(ClipVertexVector* self, int unusedEdx, unsigned index)
{
    if (!(index < reinterpret_cast<std::vector<Wml::ConvexClipper<double>::Vertex>*>(self)->size()))
        __imp__invalid_parameter_noinfo();
    while (0) {}
    return &self->first[index];
}

// INFERRED: iterator type is an 8-byte POD; element type is a node holding a deque-like
// container at +0xc and an index at +0x24.
struct Fn552a60Iter {
    int a;
    int b;
};

// 00540630/00540660: Ogre::Quaternion(Radian, Vector3) construction wrappers
// (bodies AutoRecover_00540630.cpp / AutoRecover_00540660.cpp via fn_005426f0).
#include <OgreQuaternion.h>
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);
extern "C" char __fastcall fn_00402410(void* self, int unusedEdx);
// INFERRED: container getter - returns first dword of pointee or 0 (body AutoRecover_00402400.cpp).
extern "C" int __fastcall fn_00402400(int** self, int unusedEdx)
{
    int* p = *self;
    if (p)
        return *p;
    return 0;
}

// INFERRED: checked-iterator operator++ (element size 0x28), body AutoRecover_00542930.cpp.
struct FnCont542930 { int pad[4]; char* endPtr; };
struct FnIter542930 { void* cont; char* ptr; };
extern "C" FnIter542930* __fastcall fn_00542930(FnIter542930* self, int unusedEdx)
{
    if (!fn_00402410(self, 0)) {
        _invalid_parameter_noinfo();
    }
    if (!(self->ptr < ((FnCont542930*)fn_00402400((int**)self, 0))->endPtr)) {
        _invalid_parameter_noinfo();
    }
    self->ptr += 0x28;
    return self;
}
#include <OgreConvexBody.h> // ConvexBody::getPolygonCount (00546320)

// INFERRED: checked vector<T>::operator[] (body AutoRecover_00552e60.cpp): bounds-check via
// fn_00546320 (size), then return &first[index] for a 4-byte element (first at +0xc).
extern "C" int __fastcall fn_00552e60(void* self, int unusedEdx, unsigned index)
{
    struct ElemContainer { int pad0; int pad1; int pad2; unsigned* first; };
    ElemContainer* cont = (ElemContainer*)self;
    if (!(index < reinterpret_cast<Ogre::ConvexBody*>(self)->getPolygonCount()))
        _invalid_parameter_noinfo();
    return (int)(cont->first + index);
}
class Provider;
class Vector { // 00552e00: float Vector::distance(Provider*) const (registry ?distance@Vector@@QBEMPAVProvider@@@Z, server-matched)
public:
    float distance(Provider* p) const;
};
namespace G3D { const double& inf(); }

extern "C" void __fastcall fn_00541160(void* self, int unusedEdx);
extern "C" int __fastcall fn_00540f20(void* self, int unusedEdx, int a1);
// INFERRED: checked-iterator deref - returns the current pointer at +4 (VecIter layout {proxy, ptr}).
extern "C" char* __fastcall fn_00541180(void* self, int unusedEdx) { return *(char**)((char*)self + 4); }

// INFERRED: nearest-node search over the container at self+8 (body AutoRecover_005529b0.cpp,
// adapted to the recovered Quaternion-construction and iterator forms above).
extern "C" int __fastcall fn_005529b0(void* self, int unusedEdx, int arg)
{
    void* result = 0;
    float best = (float)G3D::inf();
    Fn552a60Iter tmp;
    Fn552a60Iter end;
    Fn552a60Iter it;
    Ogre::Vector3* axisPtr = (Ogre::Vector3*)*reinterpret_cast<void**>((char*)self + 8 + 0x10);
    Ogre::Quaternion* q0 = new (&tmp) Ogre::Quaternion(*reinterpret_cast<Ogre::Radian*>((char*)self + 8), *axisPtr);
    (void)q0;
    end = tmp;
    Ogre::Quaternion* q1 = new (&it) Ogre::Quaternion(*reinterpret_cast<Ogre::Radian*>(*(void**)((char*)self + 8 + 0xc)), *reinterpret_cast<Ogre::Vector3*>((char*)self + 8));
    (void)q1;
    for (;; fn_00541160(&it, 0)) {
        if (!fn_00540f20(&it, 0, (int)&end))
            break;
        float d = reinterpret_cast<Vector*>(fn_00541180(&it, 0))->distance(reinterpret_cast<Provider*>((void*)arg)); // 00552e00
        if (best > d) {
            result = fn_00541180(&it, 0);
            best = d;
        }
    }
    return (int)result;
}
// INFERRED: vector empty() - _Myfirst (+0xc) == _Mylast (+0x10).
extern "C" inline unsigned char __fastcall fn_00552fd0(void* self, int unusedEdx)
{
    return *(void**)((char*)self + 0xc) == *(void**)((char*)self + 0x10);
}
// 005467b0: std::vector<ConvexClipper<float>::Face>::_Destroy (protected; accessed via derived vec).
// INFERRED: std::vector<T>::pop_back with a 4-byte element ([this+0x10] is _Mylast,
// fn_00552fd0 is empty()); body AutoRecover_00552ec0.cpp.
struct PodVec4_552ec0 { int pad0; int pad1; int pad2; int pad3; char* last; };
extern "C" void __fastcall fn_00552ec0(PodVec4_552ec0* self, int unusedEdx)
{
    if (!fn_00552fd0(self, 0)) {
        reinterpret_cast<FaceVec552ec0*>(self)->destroyRange(reinterpret_cast<Wml::ConvexClipper<float>::Face*>(self->last - 4), reinterpret_cast<Wml::ConvexClipper<float>::Face*>(self->last)); // 005467b0
        self->last = self->last - 4;
    }
}
#include <vector>
// 00546210: std::vector<Wml::ConvexClipper<float>::Vertex>::push_back (registry mangled name;
// ConvexClipper declared above at the fn_00541540 region).
struct Node5528e0 { char pad[0xc]; char vec[0x18]; int count; };

// INFERRED: recursive insert walk over a node's vector (body AutoRecover_005528e0.cpp,
// adapted: size via ConvexBody::getPolygonCount).
extern "C" int __fastcall fn_005528e0(void* self, int unusedEdx, int a1, int a2)
{
    Node5528e0* node = (Node5528e0*)a2;
    while (1) {
        if ((int)reinterpret_cast<Ogre::ConvexBody*>(node->vec)->getPolygonCount() == node->count) {
            reinterpret_cast<std::vector<Wml::ConvexClipper<float>::Vertex>*>(node->vec)->push_back(*reinterpret_cast<Wml::ConvexClipper<float>::Vertex*>(&a1)); // 00546210
            node->count++;
            return 1;
        }
        int v = *(int*)fn_00552e60(node->vec, 0, node->count);
        Node5528e0* r = (Node5528e0*)fn_005529b0(self, 0, v);
        if (r == node) {
            node->count++;
            continue;
        }
        *(int*)fn_00552e60(node->vec, 0, node->count) = a1;
        return fn_005528e0(self, 0, v, (int)r) + 1;
    }
}

// INFERRED: iterator helpers (compare, increment, dereference), container size/back
// 004d71d0: std::_Iterator_base_aux::_Same_container (registry ?_Same_container@_Iterator_base_aux@std@@QBE_NABV12@@Z).

// INFERRED: checked-iterator operator== (body AutoRecover_00540ed0.cpp): iterator base at +0, pointer at +4.
struct CheckedIter540F20 { void* _Container; void* _Ptr; };
extern "C" bool __fastcall fn_00540ed0(CheckedIter540F20* self, int unusedEdx, const CheckedIter540F20* right)
{
    if (!((const std::_Iterator_base_aux*)self)->_Has_container() || !reinterpret_cast<const std::_Iterator_base_aux*>(self)->_Same_container(*reinterpret_cast<const std::_Iterator_base_aux*>(right))) {
        _invalid_parameter_noinfo();
    }
    return self->_Ptr == right->_Ptr;
}

// 00540f20: operator!= is !(operator==) (AutoRecover_00540f20.cpp form).
extern "C" int __fastcall fn_00540f20(void* self, int unusedEdx, int a1)
{
    return !(fn_00540ed0((CheckedIter540F20*)self, 0, (const CheckedIter540F20*)a1) & 0xFF);
}
// 00541160: ConvexHull2<float>::SortedVertex::SortedVertex() forwards to fn_00542930 (AutoRecover_00541160.cpp).
extern "C" void __fastcall fn_00541160(void* self, int unusedEdx)
{
    fn_00542930((FnIter542930*)self, 0);
}
// 005462c0: Wml::ConvexHull3<float>::Triangle destructor (registry ??1Triangle@?$ConvexHull3@M@Wml@@UAE@XZ, server MATCH).
extern "C" char* __fastcall fn_00541180(void* self, int unusedEdx);
#include <OgreConvexBody.h> // ConvexBody::getPolygonCount (00546320)
#include <deque>
// 00552e90: std::deque<Wml::EMesh::Edge>::back (registry mangled name; Edge layout INFERRED 4-byte).
namespace Wml { class EMesh { public: class Edge { public: int v; }; }; }

extern "C" int __fastcall fn_00552a60(char* self, int unusedEdx)
{
    int total = 0;
    Fn552a60Iter it;
    Fn552a60Iter endIt;

    Ogre::Quaternion* q1 = new (&it) Ogre::Quaternion(*reinterpret_cast<Ogre::Radian*>(*(void**)(self + 8 + 0xc)), *reinterpret_cast<Ogre::Vector3*>(self + 8)); // 00540630
    (void)q1;
    for (;;) {
        Ogre::Vector3* axisPtr = (Ogre::Vector3*)*reinterpret_cast<void**>((char*)(self + 8) + 0x10);
        Ogre::Quaternion* q2 = new (&endIt) Ogre::Quaternion(*reinterpret_cast<Ogre::Radian*>(self + 8), *axisPtr); // 00540660
        (void)q2;
        int e = (int)&endIt;
        if (!(unsigned char)fn_00540f20(&it, 0, e))
            break;
        reinterpret_cast<Wml::ConvexHull3<float>::Triangle*>(&it)->Wml::ConvexHull3<float>::Triangle::~Triangle(); // 005462c0 ??1Triangle@?$ConvexHull3@M@Wml@@UAE@XZ
        *(int*)((char*)fn_00541180(&it, 0) + 0x24) = 0;
        fn_00541160(&it, 0);
    }

    Fn552a60Iter it2;
    Fn552a60Iter endIt2;
    Ogre::Quaternion* q3 = new (&it2) Ogre::Quaternion(*reinterpret_cast<Ogre::Radian*>(*(void**)(self + 8 + 0xc)), *reinterpret_cast<Ogre::Vector3*>(self + 8)); // 00540630
    (void)q3;
    for (;;) {
        Ogre::Vector3* axisPtr2 = (Ogre::Vector3*)*reinterpret_cast<void**>((char*)(self + 8) + 0x10);
        Ogre::Quaternion* q4 = new (&endIt2) Ogre::Quaternion(*reinterpret_cast<Ogre::Radian*>(self + 8), *axisPtr2); // 00540660
        (void)q4;
        int e = (int)&endIt2;
        if (!(unsigned char)fn_00540f20(&it2, 0, e))
            break;
        char* node = fn_00541180(&it2, 0);
        while (*(unsigned*)(node + 0x24) < reinterpret_cast<Ogre::ConvexBody*>(node + 0xc)->getPolygonCount()) {
            int* slot = (int*)fn_00552e60(node + 0xc, 0, *(int*)(node + 0x24));
            int other = *slot;
            char* found = (char*)fn_005529b0(self, 0, other);
            if (found != node) {
                int* last = (int*)&reinterpret_cast<std::deque<Wml::EMesh::Edge>*>(node + 0xc)->back(); // 00552e90
                int* dst = (int*)fn_00552e60(node + 0xc, 0, *(int*)(node + 0x24));
                *dst = *last;
                fn_00552ec0((PodVec4_552ec0*)(node + 0xc), 0);
                total += fn_005528e0(self, 0, other, (int)found);
            } else {
                *(int*)(node + 0x24) += 1;
            }
        }
        fn_00541160(&it2, 0);
    }
    return total;
}

// INFERRED: Recovery blocked: the supplied analog has no source statements,
// and the native headers lack the target template's class definition.

// INFERRED: no headers were available, so the layout is reconstructed from the
// disassembly. Each reference-counted object has a vtable at +0 and its atomic
// refcount at +4. The slot-0 virtual is the deleting destructor, called with 1.
struct RCObjectLocal {
    virtual int deletingDtor(int flags);
    int refCount; // G3D::AtomicInt32 at +4
};

struct RCPointerLocal {
    RCObjectLocal* m_p;
};

#include <G3D/AtomicInt32.h>
#include <G3D/ReferenceCount.h>
// 0045ad80: G3D::AtomicInt32::decrement (registry ?decrement@AtomicInt32@G3D@@QAEIXZ).
// 0045ad90: G3D::ReferenceCountedObject::ReferenceCountedObject_zeroWeakPointers (registry name).

extern "C" void __fastcall fn_00542580(RCPointerLocal* self, int unusedEdx)
{
    if (self->m_p != 0) {
        if (reinterpret_cast<G3D::AtomicInt32*>(&self->m_p->refCount)->decrement() == 0) { // 0045ad80
            reinterpret_cast<G3D::ReferenceCountedObject*>(self->m_p)->ReferenceCountedObject_zeroWeakPointers(); // 0045ad90
            RCObjectLocal* obj = self->m_p;
            if (obj != 0) {
                obj->deletingDtor(1);
            }
        }
        self->m_p = 0;
    }
}

// INFERRED: the target is a free cdecl function that takes two checked vector
// iterators and a third value by value, and returns an iterator by value
// (hidden return pointer at [ebp+8]). It looks like an STL algorithm wrapper
// of the form "first = _Checked_assign_from_base(first, f(_Checked_base(first),
// _Checked_base(last), val))".
// The mangled callee names are truncated in the disassembly, so they use the
// fn_<address> convention.
// The disassembly's "add esp, 4" after each _Checked_base call suggests a
// calling convention this declaration does not reproduce exactly.

struct VecIter {
    int proxy;
    int ptr;
};

// INFERRED: _Checked_base(it) returns the iterator's base pointer (it->ptr);
// cf. 1-arg use in AutoRecover_00553380.cpp.
extern "C" inline int fn_005534c0(VecIter* it, int extra) { return it->ptr; }
#include <vector>
// 005468c0: stdext::_Checked_assign_from_base for _Vector_iterator<ConvexHull2<float>::SortedVertex>
// (registry mangled name).
// INFERRED: find-if loop over 4-byte elements; returns first element for which the
// callee returns true, or `last` (body AutoRecover_00546880.cpp, server-matched).
extern "C" int* fn_00546880(int* first, int* last, int val)
{
    while (first != last)
    {
        if (reinterpret_cast<const std::_Iterator_base_aux*>(first)->_Same_container(*reinterpret_cast<const std::_Iterator_base_aux*>((const void*)val)))
            break;
        ++first;
    }
    return first;
}

extern "C" VecIter fn_00545d40(VecIter first, VecIter last, int val)
{
    int base = fn_005534c0(&last, val);
    int base2 = fn_005534c0(&first, base);
    int res = (int)fn_00546880((int*)base2, (int*)base, val);
    Wml::ConvexHull2<float>::SortedVertex* resPtr = (Wml::ConvexHull2<float>::SortedVertex*)res;
    std::_Checked_assign_from_base(reinterpret_cast<std::_Vector_iterator<Wml::ConvexHull2<float>::SortedVertex, std::allocator<Wml::ConvexHull2<float>::SortedVertex> >&>(first), resPtr); // 005468c0

    VecIter out;
    out.proxy = first.proxy;
    out.ptr = first.ptr;
    return out;
}
