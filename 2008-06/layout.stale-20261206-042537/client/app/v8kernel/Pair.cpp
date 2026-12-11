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

// INFERRED: the object is a std::vector<int>-like container (size()/capacity() helpers
// are mis-named in the symbol comments); the field at +0x10 is the "last" iterator used
// by the in-place fill path.
struct IntVecLike {
    int pad0[4];
    int last;   // +0x10
};

extern "C" unsigned __fastcall fn_00546320(void* self, int unusedEdx);   // size()
extern "C" unsigned __fastcall fn_005462e0(void* self, int unusedEdx);   // capacity()
extern "C" int __fastcall fn_00541540(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_00540660(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00541380(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

extern "C" void __fastcall fn_00540690(IntVecLike* self, int unusedEdx, int value)
{
    if (fn_00546320(self, 0) < fn_005462e0(self, 0)) {
        self->last = fn_00541540(self, 0, self->last, 1, value);
    } else {
        int tmp[2];
        int out[2];
        int* p = (int*)fn_00540660(self, 0, (int)tmp);
        int pair[2];
        pair[0] = p[0];
        pair[1] = p[1];
        fn_00541380(self, 0, (int)out, pair[0], pair[1], value);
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

// INFERRED: this is std::_Tree<...>::equal_range(const key_type&), the MSVC 2008 form,
// returning pair<iterator, iterator> through a hidden return pointer (arg 1).
// The names of the callees are guesses from how they are used.

// _Root(): ecx = tree, returns pointer to the node pointer (head->_Parent)
extern "C" int* __fastcall fn_005423f0(void* self, int unusedEdx);
// _Isnil(node), _Key(node), _Right(node), _Left(node): plain cdecl, one argument
extern "C" char* __cdecl fn_00541d90(int node);
extern "C" int   __cdecl fn_0054c610(int node);
extern "C" int*  __cdecl fn_00541da0(int node);
extern "C" int*  __cdecl fn_0054c630(int node);
// comparator at this+8: bool compare(a, b), thiscall with two stack args
extern "C" unsigned char __fastcall fn_005424e0(void* self, int unusedEdx, int a, int b);
// iterator(node, container)
extern "C" void __fastcall fn_0054e320(void* self, int unusedEdx, int node, int container);
// pair(const iterator&, const iterator&)
extern "C" void __fastcall fn_005459d0(void* self, int unusedEdx, void* first, void* second);

extern "C" void* __fastcall fn_00543e50(void* self, int unusedEdx, void* retPair, int keyval)
{
    char* tree = (char*)self;
    int pnode = *fn_005423f0(self, 0);
    int lbound = *(int*)(tree + 0x18);
    int ubound = *(int*)(tree + 0x18);

    while (*fn_00541d90(pnode) == 0)
    {
        if (fn_005424e0(tree + 8, 0, fn_0054c610(pnode), keyval))
        {
            pnode = *fn_00541da0(pnode);
        }
        else
        {
            if (*fn_00541d90(ubound) != 0)
            {
                if (fn_005424e0(tree + 8, 0, keyval, fn_0054c610(pnode)))
                    ubound = pnode;
            }
            lbound = pnode;
            pnode = *fn_0054c630(pnode);
        }
    }

    if (*fn_00541d90(ubound) != 0)
        pnode = *fn_005423f0(self, 0);
    else
        pnode = *fn_0054c630(ubound);

    while (*fn_00541d90(pnode) == 0)
    {
        if (fn_005424e0(tree + 8, 0, keyval, fn_0054c610(pnode)))
        {
            ubound = pnode;
            pnode = *fn_0054c630(pnode);
        }
        else
        {
            pnode = *fn_00541da0(pnode);
        }
    }

    int itLower[2];
    int itUpper[2];
    fn_0054e320(itLower, 0, lbound, (int)self);
    fn_0054e320(itUpper, 0, ubound, (int)self);
    fn_005459d0(retPair, 0, itLower, itUpper);
    return retPair;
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

// INFERRED: object at +8 is a G3D::ReferenceCountedPointer<VertexAndPixelShader>; the callee is its private zeroPointer(), called directly on this+8.
struct fn_00540370_Object {
    char pad[8];
};

extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);

extern "C" void __fastcall fn_00540370(fn_00540370_Object* self, int unusedEdx)
{
    fn_00502a70((char*)self + 8, 0);
}

// INFERRED: object holds a std::set<int> at offset 8; the target is its (non-inlined) destructor wrapper.
extern "C" void __fastcall fn_00540dc0(void* tree, int unusedEdx);
extern "C" void __fastcall fn_005404d0(char* self, int unusedEdx)
{
    fn_00540dc0(self + 8, 0);
}

// INFERRED: unknown class; self+4 holds a G3D::Texture*, result is a ReferenceCountedPointer<Texture> built in the caller-supplied slot (ret 4).
// Disassembly shows a frame-local flag [ebp-4] set to 0 then |= 1 (unwind/temp-construct flag), no other use.
struct Texture;
struct RcpTexture { Texture* p; };
struct Holder { int pad; Texture* tex; };

extern "C" RcpTexture* __fastcall fn_004e6030(RcpTexture* self, int unusedEdx, Texture* t);

extern "C" RcpTexture* __fastcall fn_00540f70(Holder* self, int unusedEdx, RcpTexture* out)
{
    int flags = 0;
    fn_004e6030(out, 0, self->tex);
    flags |= 1;
    (void)flags;
    return out;
}

// INFERRED: std::set<int>::erase(first, last) with 8-byte iterators; begin/end/clear/==/!=/++/erase/_Make_iter are extern helpers.
struct It8 { int a, b; };

extern "C" It8* __fastcall fn_0054f140(void* self, int unusedEdx, It8* ret);
extern "C" int __fastcall fn_00540ed0(void* self, int unusedEdx, It8* a1);
extern "C" int __fastcall fn_005409b0(void* self, int unusedEdx, It8* a1);
extern "C" int __fastcall fn_00540d60(void* self, int unusedEdx);
extern "C" bool __fastcall fn_00540f20(void* self, int unusedEdx, It8* a1);
extern "C" It8* __fastcall fn_00544570(void* self, int unusedEdx, It8* ret, int a2);
extern "C" int __fastcall fn_00543670(void* self, int unusedEdx, It8* ret, int a, int b);
extern "C" It8* __fastcall fn_00544730(void* self, int unusedEdx, It8* ret, int a, int b);

extern "C" It8* __fastcall fn_00541e20(void* self, int unusedEdx, It8* ret, It8 first, It8 last)
{
    It8 t8, t10, t18, t20;
    if ((unsigned char)fn_00540ed0(&first, 0, fn_0054f140(self, 0, &t8))
        && (unsigned char)fn_00540ed0(&last, 0, (It8*)fn_005409b0(self, 0, &t10)))
    {
        fn_00540d60(self, 0);
        fn_0054f140(self, 0, ret);
        return ret;
    }
    while ((unsigned char)fn_00540f20(&first, 0, &last)) {
        It8* p = fn_00544570(&first, 0, &t18, 0);
        fn_00543670(self, 0, &t20, p->a, p->b);
    }
    fn_00544730(self, 0, ret, first.a, first.b);
    return ret;
}

// INFERRED: this looks like std::set<int>::_Erase(_Nodeptr). Disassembly shows the
// helpers 541d90/541da0/54c630 are called cdecl with one stack arg (no ecx setup),
// so they are declared cdecl here rather than with the suggested __fastcall form.
extern "C" char* fn_00541d90(int node);   // _Isnil(node) field address
extern "C" int*  fn_00541da0(int node);   // _Right(node) field address
extern "C" int*  fn_0054c630(int node);   // _Left(node) field address
extern "C" int __fastcall fn_005442d0(void* self, int unusedEdx, int a1);   // destroy (this+0xc)
extern "C" int __fastcall fn_00543610(void* self, int unusedEdx, int a1, int a2); // deallocate (this+0xc)
extern "C" int __fastcall fn_00541ef0(void* self, int unusedEdx, int a1);

extern "C" int __fastcall fn_00541ef0(void* self, int unusedEdx, int a1)
{
    int node = a1;
    while (*fn_00541d90(node) == 0) {
        fn_00541ef0(self, 0, *fn_00541da0(node));
        int cur = node;
        node = *fn_0054c630(node);
        fn_005442d0((char*)self + 0xc, 0, cur);
        fn_00543610((char*)self + 0xc, 0, cur, 1);
    }
    return 0;
}

// INFERRED: local minimal class declaration; real Wml header not available.
namespace Wml {
template <class Real> class ConvexHull2 {
public:
    class SortedVertex {
    public:
        SortedVertex();
    };
};
}

extern "C" void __fastcall fn_005445b0(void* self, int unusedEdx);

template <>
Wml::ConvexHull2<float>::SortedVertex::SortedVertex()
{
    fn_005445b0(this, 0);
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

// 2008-06 native RBX::Kernel (inactive); evidence in native-headers/v8kernel/Kernel2008.h.
// Verified by tests/record_native_kernel_stages.py. Rows: the scalar deleting destructor 005fb0c0 (vtable 0084105c is
// emitted here), numBodies 005faa20, numPoints 005faa30, numConnectors 005faa40. The constructor 005fb650 and the
// destructor 005faca0 are built but not exact: the donor KernelData (0x30, inline destructor) and CodeProfiler
// (0x20040) differ from the 2008 ones (0x3c with an out-of-line destructor 005fa970; 0xc048), see PROPOSALS.
// stepWorld 005fb3f0 and the insert / remove rows are not built (Body / Point / Connector).
#include "v8kernel/Kernel2008.h"
#include "v8kernel/KernelData.h"
#include "util/Profiling.h"

namespace RBX
{
	int Kernel::numKernels;

	// 005fb650 (not exact: KernelData / CodeProfiler sizes)
	Kernel::Kernel(IStage* upstream)
		: IStage(upstream, NULL),
		  inStepCode(false),
		  kernelData(new KernelData()),
		  profilingKernel(new Profiling::CodeProfiler("Kernel"))
	{
		++numKernels;
	}

	// 005faca0 (not exact: the donor ~KernelData is inline)
	Kernel::~Kernel()
	{
		--numKernels;
		delete kernelData;
	}

	// 0077d800 (folded `mov eax, 7`): KERNEL_STAGE of the 2008 StageType (opt-in native-headers/kernel-stages v8kernel/IStage.h
	// through the native-flags line).
	IStage::StageType Kernel::getStageType()
	{
		return KERNEL_STAGE;
	}

	// 005faa20
	int Kernel::numBodies() const
	{
		return kernelData->bodies.size();
	}

	// 005faa30
	int Kernel::numPoints() const
	{
		return kernelData->points.size();
	}

	// 005faa40
	int Kernel::numConnectors() const
	{
		return kernelData->connectors.size();
	}
}
