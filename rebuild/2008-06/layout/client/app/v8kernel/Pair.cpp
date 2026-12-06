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

extern "C" bool __fastcall fn_00544500(void* self, int unusedEdx, int a1);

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
    return fn_00544500(const_cast<SortedVertex*>(this), 0, (int)&rkV);
}

} // namespace Wml

// INFERRED: this looks like a destructor body. It destroys a Wml ConvexHull3<float>::Triangle
// member at offset 0xc, then runs the base/cleanup helper fn_00540370 on the object.
// The original SEH frame (try level 0 then -1) comes from the member's unwind registration.
// This file does not reproduce that frame.

extern "C" void __fastcall fn_00540e20(void* self, int unusedEdx); // ??1Triangle@?$ConvexHull3@M@Wml@@UAE@XZ
extern "C" int __fastcall fn_00540370(void* self, int unusedEdx);

extern "C" void __fastcall fn_005411e0(void* self, int unusedEdx)
{
    fn_00540e20(static_cast<char*>(self) + 0xc, 0);
    fn_00540370(self, 0);
}

// INFERRED: cache lookup of a material by tint, with a weak-pointer map under GuidRegistryMutex.
// Signature guessed from the disassembly (ret 16: out pointer plus Color3 passed by value in 3 dwords).
// Every callee is declared as an opaque fn_ extern. The body is only a best-effort sketch. It has not been compiled or diffed.

struct Color3Args { float r, g, b; };

extern "C" void fn_00557330(void (*fn)(), long* flag);                                    // boost::call_once
extern "C" void fn_00563090(void* mutex);                                                 // GuidRegistryMutex::lock
extern "C" void fn_005630e0(void* mutex);                                                 // GuidRegistryMutex::unlock
extern "C" void* __fastcall fn_004f1710(void* map, int unusedEdx, void* key, void* outPtr); // map::operator[]
extern "C" void __fastcall fn_004f0c40(void* weakPtr, int unusedEdx, void* strongPtr);    // weak = strong
extern "C" void* __fastcall fn_004f0a20(void* self, int unusedEdx, void* out, Color3Args tint); // getSurfacesTexture
extern "C" void* fn_00551730();                                                           // Part::getMaterial
extern "C" void __fastcall fn_00598fa0(void* ptr, int unusedEdx, void* p);                // setPointer

extern void* g_materialCache; // INFERRED: 0x972880 map object, mutex at +0x40

extern "C" void** __fastcall fn_004f1c60(void* self, int unusedEdx, void** out, float r, float g, float b)
{
    void* cache = g_materialCache;
    void* mutex = (char*)cache + 0x40;
    fn_00563090(mutex);
    *out = 0;
    // INFERRED: find(key); on miss build a new material for the tint and cache it via map[key] = ptr.
    Color3Args tint = { r, g, b };
    void* mat = fn_004f0a20(self, 0, 0, tint);
    fn_00598fa0(out, 0, mat);
    fn_004f0c40(fn_004f1710(cache, 0, &tint, out), 0, out);
    fn_005630e0(mutex);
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
extern "C" void fn_00545f50(Vertex* first, unsigned int count, const Vertex* val, VertexAllocator* al);

extern "C" Vertex* __fastcall fn_00541540(VertexVector* self, int unusedEdx, Vertex* first, unsigned int count, const Vertex* val)
{
    fn_00545f50(first, count, val, &self->alloc);
    return first + count;
}

// INFERRED: this is std::set<int>::_Tidy() (erase(begin(), end()), destroy the
// head node's pointer fields, deallocate the head, zero the head and size).

struct Iter8 { int a; int b; };

extern "C" Iter8* __fastcall fn_005409b0(void* self, int unusedEdx, Iter8* out);
extern "C" Iter8* __fastcall fn_0054f140(void* self, int unusedEdx, Iter8* out);
extern "C" int __fastcall fn_00542fe0(void* self, int unusedEdx, Iter8* ret, int a2, int a3, int a4, int a5);
// INFERRED: the disassembly shows "add esp,4" after these two, so they are cdecl.
extern "C" int fn_0054c630(int a1);
extern "C" int fn_0054c640(int a1);
extern "C" int fn_00541da0(int a1);
extern "C" void __fastcall fn_0054f900(void* self, int unusedEdx, int ptr);
extern "C" void __fastcall fn_00543610(void* self, int unusedEdx, int ptr, int count);

extern "C" void __fastcall fn_00541ca0(void* self, int unusedEdx)
{
    char* p = (char*)self;
    Iter8 tmpEnd;
    Iter8 tmpBegin;
    Iter8 tmpRet;

    Iter8 endIt = *fn_005409b0(self, 0, &tmpEnd);
    Iter8 beginIt = *fn_0054f140(self, 0, &tmpBegin);

    fn_00542fe0(self, 0, &tmpRet, beginIt.a, beginIt.b, endIt.a, endIt.b);

    fn_0054f900(p + 0x10, 0, fn_0054c630(*(int*)(p + 0x18)));
    fn_0054f900(p + 0x10, 0, fn_0054c640(*(int*)(p + 0x18)));
    fn_0054f900(p + 0x10, 0, fn_00541da0(*(int*)(p + 0x18)));
    fn_00543610(p + 0xc, 0, *(int*)(p + 0x18), 1);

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
extern "C" void __fastcall fn_00543610(void* self, int unusedEdx, int ptr, int count);

extern "C" void __fastcall fn_00542500(Holder* self, int unusedEdx)
{
    if (self->first) {
        fn_005442f0(self, 0, (int)self->first, (int)self->last);
        fn_00543610((char*)self + 8, 0, (int)self->first, ((int)self->end - (int)self->first) / 0x28);
    }
    self->first = 0;
    self->last = 0;
    self->end = 0;
}

// INFERRED: object holds a std::set<int> at offset 8; the target is its (non-inlined) destructor wrapper.
extern "C" void __fastcall fn_00540dc0(void* tree, int unusedEdx);
extern "C" void __fastcall fn_005404d0(char* self, int unusedEdx)
{
    fn_00540dc0(self + 8, 0);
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

// ??0?$ReferenceCountedPointer@VTexture@G3D@@@G3D@@QAE@ABV01@@Z
extern "C" void __fastcall fn_004f0820(TexturePtrOpaque* self, int unusedEdx, const TexturePtrOpaque* other);

// INFERRED: this is a copy constructor of an unnamed class, so it takes the
// source object by pointer and returns the destination.
extern "C" TextureSlot* __fastcall fn_005429e0(TextureSlot* self, int unusedEdx, const TextureSlot* other)
{
    self->b0 = other->b0;
    self->b1 = other->b1;
    self->f  = other->f;
    fn_004f0820(&self->tex, 0, &other->tex);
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
extern "C" char __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" int fn_00541d90(int a1);
extern "C" int fn_00541da0(int a1);
extern "C" int fn_00545510(int a1);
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
extern "C" int __fastcall fn_00550e10(void* alloc, int unusedEdx, int count);
extern "C" void __fastcall fn_00550e30(void* alloc, int unusedEdx, int* where, int* value);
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
    int node = fn_00550e10(&self->nodeAlloc, 0, 1);
    int count = 0;
    int nullPtr = 0;

    int left = fn_0054c630(node);
    fn_00550e30(&self->ptrAlloc, 0, (int*)left, &nullPtr);
    ++count;

    int nullPtr2 = 0;
    int parent = fn_0054c640(node);
    fn_00550e30(&self->ptrAlloc, 0, (int*)parent, &nullPtr2);
    ++count;

    int nullPtr3 = 0;
    int right = fn_00541da0(node);
    fn_00550e30(&self->ptrAlloc, 0, (int*)right, &nullPtr3);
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

extern "C" unsigned __fastcall fn_00546400(ClipVertexVector* self, int unusedEdx);
extern "C" void __stdcall _invalid_parameter_noinfo_stub(void);
extern "C" void (__cdecl *__imp__invalid_parameter_noinfo)(void);

extern "C" ClipVertex* __fastcall fn_00546290(ClipVertexVector* self, int unusedEdx, unsigned index)
{
    if (!(index < fn_00546400(self, 0)))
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

extern "C" int __fastcall fn_00540630(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00540660(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00552e60(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_005529b0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00552ec0(void* self, int unusedEdx);
extern "C" int __fastcall fn_005528e0(void* self, int unusedEdx, int a1, int a2);

// INFERRED: iterator helpers (compare, increment, dereference), container size/back
extern "C" int __fastcall fn_00540f20(void* self, int unusedEdx, int a1);
extern "C" void __fastcall fn_00541160(void* self, int unusedEdx);
extern "C" int* __fastcall fn_005462c0(void* self, int unusedEdx);
extern "C" char* __fastcall fn_00541180(void* self, int unusedEdx);
extern "C" unsigned __fastcall fn_00546320(void* self, int unusedEdx);
extern "C" int* __fastcall fn_00552e90(void* self, int unusedEdx);

extern "C" int __fastcall fn_00552a60(char* self, int unusedEdx)
{
    int total = 0;
    Fn552a60Iter it;
    Fn552a60Iter endIt;

    fn_00540630(self + 8, 0, (int)&it);
    for (;;) {
        int e = fn_00540660(self + 8, 0, (int)&endIt);
        if (!(unsigned char)fn_00540f20(&it, 0, e))
            break;
        int* p = fn_005462c0(&it, 0);
        p[0x24 / 4] = 0;
        fn_00541160(&it, 0);
    }

    Fn552a60Iter it2;
    Fn552a60Iter endIt2;
    fn_00540630(self + 8, 0, (int)&it2);
    for (;;) {
        int e = fn_00540660(self + 8, 0, (int)&endIt2);
        if (!(unsigned char)fn_00540f20(&it2, 0, e))
            break;
        char* node = fn_00541180(&it2, 0);
        while (*(unsigned*)(node + 0x24) < fn_00546320(node + 0xc, 0)) {
            int* slot = (int*)fn_00552e60(node + 0xc, 0, *(int*)(node + 0x24));
            int other = *slot;
            char* found = (char*)fn_005529b0(self, 0, other);
            if (found != node) {
                int* last = fn_00552e90(node + 0xc, 0);
                int* dst = (int*)fn_00552e60(node + 0xc, 0, *(int*)(node + 0x24));
                *dst = *last;
                fn_00552ec0(node + 0xc, 0);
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

// G3D::AtomicInt32::decrement (thiscall)
extern "C" unsigned int __fastcall fn_0045ad80(int* atomic, int unusedEdx);
// G3D::ReferenceCountedObject::zeroWeakPointers (thiscall)
extern "C" void __fastcall fn_0045ad90(RCObjectLocal* obj, int unusedEdx);

extern "C" void __fastcall fn_00542580(RCPointerLocal* self, int unusedEdx)
{
    if (self->m_p != 0) {
        if (fn_0045ad80(&self->m_p->refCount, 0) == 0) {
            fn_0045ad90(self->m_p, 0);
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

extern "C" int fn_005534c0(VecIter* it, int extra);
extern "C" int fn_005468c0(VecIter* dst, int* src);
extern "C" int fn_00546880(int a1);

extern "C" VecIter fn_00545d40(VecIter first, VecIter last, int val)
{
    int base = fn_005534c0(&last, val);
    int base2 = fn_005534c0(&first, base);
    int res = fn_00546880(base2);
    fn_005468c0(&first, &res);

    VecIter out;
    out.proxy = first.proxy;
    out.ptr = first.ptr;
    return out;
}
