// Material-cache key ordering; identity inferred from 2008 call sites and donor. /D_AFXDLL: the runner force-includes
// afx.h for /EH sources, which requires it with /MD (the client is an MFC-DLL application).
#include "ViewNew/MaterialFactory2008.h"

bool RBX::ViewNew::MaterialFactory::Attributes::operator<(const Attributes& other) const
{
    if (color < other.color) return true;
    if (color > other.color) return false;
    if (transparency < other.transparency) return true;
    if (transparency > other.transparency) return false;
    return reflectance < other.reflectance;
}

// The material caches (2007 openrbx RbxView/MaterialFactory.cpp database / megaDatabase, keyed by Attributes and
// holding weak material pointers): map<Attributes, WeakReferenceCountedPointer<MaterialBase> > members 004f08c0 _Lbound,
// 004f0c90 _Buynode, 004f1040 / 004f1500 insert, 004f1180 erase, 004f1470 _Erase, 004f1710 operator[] (called by
// getMegaMaterial 004f1a60 / getMaterial 004f1c60), the pair dtor 004f0b10 and the weak pointer copy ctor 004f0bc0 /
// operator=(const ReferenceCountedPointer&) 004f0c40. Explicit instantiations until those lookups are built here.
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include "RenderLib/Material2008.h"
#include <map>

template class std::map<RBX::ViewNew::MaterialFactory::Attributes, G3D::WeakReferenceCountedPointer<RBX::RenderBase::MaterialBase> >;
// Members only: a class-wide instantiation reaches the donor G3D ReferenceCount.h ordering operators, which do not compile.
template G3D::WeakReferenceCountedPointer<RBX::RenderBase::MaterialBase>::WeakReferenceCountedPointer(const G3D::WeakReferenceCountedPointer<RBX::RenderBase::MaterialBase>&);
template G3D::WeakReferenceCountedPointer<RBX::RenderBase::MaterialBase>& G3D::WeakReferenceCountedPointer<RBX::RenderBase::MaterialBase>::operator=(const G3D::ReferenceCountedPointer<RBX::RenderBase::MaterialBase>&);

// INFERRED: no class headers were available. This is the scalar body of a
// SceneManager-derived destructor. It sets the vtable, destroys three members
// in reverse order (offsets 0x48, 0x28, 0x08), then runs the base destructor.
// The disassembly shows the SEH unwind-state writes (2, 1, 0, -1), but plain
// C helpers cannot generate those, so they are not reproduced here.

struct SceneManagerDerived {
    void** vtable;   // +0x00
    // members live at +0x08, +0x28 and +0x48; accessed by offset below
};

// INFERRED: the derived class's vtable, referenced as an unknown global symbol.
extern "C" void* g_0082ced0[];

extern "C" void __fastcall fn_00540350(void* self, int unusedEdx); // Triangle dtor (ConvexHull3<float>)
extern "C" void __fastcall fn_00540330(void* self, int unusedEdx); // Triangle dtor (ConvexHull3<float>)
extern "C" void __fastcall fn_004d6f50(void* self, int unusedEdx); // RBX::RenderBase::SceneManager::~SceneManager

extern "C" void __fastcall fn_0053f160(SceneManagerDerived* self, int unusedEdx)
{
    self->vtable = g_0082ced0;
    fn_00540350(reinterpret_cast<char*>(self) + 0x48, 0);
    fn_00540350(reinterpret_cast<char*>(self) + 0x28, 0);
    fn_00540330(reinterpret_cast<char*>(self) + 0x08, 0);
    fn_004d6f50(self, 0);
}
