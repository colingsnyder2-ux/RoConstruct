// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/g3d-6.09/source/include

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
