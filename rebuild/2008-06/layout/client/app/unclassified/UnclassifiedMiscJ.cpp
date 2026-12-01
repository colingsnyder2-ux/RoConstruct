// No class header was provided, so this file uses a minimal local stand-in class.
// INFERRED: BallBlockContact is the root of its own vtable chain. The
// disassembly stores only its own vtable (0x8436e8) and calls no base
// destructor before the conditional operator delete.
// INFERRED: the original body has the scalar-deleting shape: it tests only
// bit 0 and has no vector-delete branch. The ??_E name probably comes from
// identical-COMDAT folding of ??_G and ??_E in the original link.
namespace RBX {

class BallBlockContact {
public:
    virtual ~BallBlockContact();
};

// INFERRED: an empty out-of-line virtual destructor acts as the key function.
// It forces the vtable and its deleting destructor to be emitted in this TU,
// and /Ob2 inlines it so only the vtable-pointer reset remains.
BallBlockContact::~BallBlockContact()
{
}

} // namespace RBX

#include <new>
#include "reflection/signal.h"

namespace RBX {
    class Instance;
    namespace Reflection {
        class PropertyDescriptor;
    }
}

// INFERRED: The target is a scalar deleting destructor for this signal instance.
struct Local_006347a0 : RBX::Reflection::TSignalDesc<
    void(boost::shared_ptr<RBX::Instance>, const RBX::Reflection::PropertyDescriptor*)>
{
    typedef TSignalInstance SignalInstance;
};

typedef Local_006347a0::SignalInstance Local_006347a0_Signal;

#pragma inline_depth(0)
extern "C" Local_006347a0_Signal* __fastcall fn_006347a0(
    Local_006347a0_Signal* self, int unusedEdx, unsigned int flags)
{
    self->Local_006347a0_Signal::~Local_006347a0_Signal();
    if (flags & 1)
        ::operator delete(self);
    return self;
}

namespace Ogre {
// INFERRED: no class header was provided, so this is a minimal stand-in.
// The destructor is imported from rgmain, matching the call through [0x804c20].
class FileStreamDataStream {
public:
    __declspec(dllimport) virtual ~FileStreamDataStream();
};
}

// INFERRED: the compiler-generated deleting destructor can't be written as a
// class member, so it is defined here as an extern "C" __fastcall helper using
// the fn_<address> convention. Only the delete flag (bit 0) is handled, as in
// the disassembly.
extern "C" void* __fastcall fn_006700c0(Ogre::FileStreamDataStream* self, int unusedEdx, unsigned int flags)
{
    self->Ogre::FileStreamDataStream::~FileStreamDataStream();
    if (flags & 1)
        ::operator delete(self);
    return self;
}

// INFERRED: the Ogre headers pulled in by OgreRbx/VisualEngine2008.h are not on
// the include path (OgrePrerequisites.h is missing), so the real header cannot
// be included. The VisualEngine destructor at 0x0067a130 is declared as an
// extern "C" __thiscall helper instead.
// INFERRED: the target is the compiler-generated scalar deleting destructor of
// VisualEngine (or a subclass with an empty destructor). It calls
// ~VisualEngine, then the global operator delete when bit 0 of the flags is set.

extern "C" void __fastcall fn_0067a130(void* self, int unusedEdx);

extern "C" void* __fastcall fn_0067c4b0(void* self, int unusedEdx, unsigned int flags)
{
    fn_0067a130(self, unusedEdx);
    if (flags & 1)
    {
        ::operator delete(self);
    }
    return self;
}

// INFERRED: no Ogre header path is known to exist in the native-headers tree,
// so Ogre::MaterialPtr is declared minimally here. That is just enough for the
// imported member operator= to link under its mangled name
// ?4MaterialPtr@Ogre@@QAEAAV01@ABV01@@Z. The class is only used by reference,
// so its layout is not needed.
namespace Ogre {
    class MaterialPtr {
    public:
        __declspec(dllimport) MaterialPtr& operator=(const MaterialPtr& r);
    };
}

// INFERRED: the original adds 0x48 to the incoming object pointer and
// tail-jumps into Ogre::MaterialPtr::operator=. Because it is a tail jump, the
// function has no ret of its own, so the ABI is classified as __cdecl. The
// enclosing object type is unknown, so it is taken as an opaque byte pointer.
extern "C" Ogre::MaterialPtr& __cdecl fn_006850a0(char* self, const Ogre::MaterialPtr& other)
{
    // INFERRED: the member at offset 0x48 is an Ogre::MaterialPtr.
    Ogre::MaterialPtr* dst = reinterpret_cast<Ogre::MaterialPtr*>(self + 0x48);
    return *dst = other;
}

// INFERRED: no Ogre header excerpt was provided, so this is a minimal RenderQueue.
// Its real destructor is imported from rgmain, which matches the
// `call dword ptr [0x8047a0]` (??1RenderQueue@Ogre@@UAE@XZ) in the disassembly.
namespace Ogre {

class RenderQueue {
public:
    __declspec(dllimport) virtual ~RenderQueue();
};

} // namespace Ogre

// The vector deleting destructor is compiler-generated and cannot be written in
// source. Instead I write its body by hand under the fn_<addr> convention, as the
// task instructions require for this function. It runs the non-virtual destructor,
// calls operator delete if (flags & 1), and returns this.
extern "C" void* __fastcall fn_0068b780(Ogre::RenderQueue* self, int unusedEdx, unsigned int flags)
{
    self->Ogre::RenderQueue::~RenderQueue();
    if (flags & 1)
        ::operator delete(self);
    return self;
}

namespace Ogre {
class __declspec(dllimport) DefaultAxisAlignedBoxSceneQuery {
public:
    // INFERRED: imported from rgmain.dll (call [0x804848]); virtual dtor
    virtual ~DefaultAxisAlignedBoxSceneQuery();
};
}

void __cdecl operator delete(void*);

// Hand-written equivalent of the compiler's vector deleting destructor:
// qualified (non-virtual) dtor call through the import, then optional delete.
extern "C" Ogre::DefaultAxisAlignedBoxSceneQuery* __fastcall fn_0068cb60(
    Ogre::DefaultAxisAlignedBoxSceneQuery* self, int unusedEdx, unsigned int flags)
{
    self->Ogre::DefaultAxisAlignedBoxSceneQuery::~DefaultAxisAlignedBoxSceneQuery();
    if (flags & 1)
        operator delete(self);
    return self;
}

// INFERRED: class body unknown; only the vector deleting destructor is defined.
namespace Ogre {
class __declspec(dllimport) DefaultSphereSceneQuery {
public:
    virtual ~DefaultSphereSceneQuery();
};
}

void operator delete(void*);

extern "C" void* __fastcall fn_0068cc10(Ogre::DefaultSphereSceneQuery* self, int unusedEdx, unsigned int flags)
{
    // Qualified call is non-virtual: matches the direct import call in the original.
    self->Ogre::DefaultSphereSceneQuery::~DefaultSphereSceneQuery();
    if (flags & 1)
        operator delete(self);
    return self;
}

// INFERRED: no native header supplied; class declared locally. Dtor imported from rgmain.
// INFERRED: the compiler-generated vector deleting dtor is written out by hand with the __thiscall ABI.

namespace Ogre {
    class __declspec(dllimport) DefaultPlaneBoundedVolumeListSceneQuery {
    public:
        virtual ~DefaultPlaneBoundedVolumeListSceneQuery();
    };
}

extern "C" Ogre::DefaultPlaneBoundedVolumeListSceneQuery* __fastcall fn_0068ccc0(
    Ogre::DefaultPlaneBoundedVolumeListSceneQuery* self, int unusedEdx, unsigned int flags) {
    self->Ogre::DefaultPlaneBoundedVolumeListSceneQuery::~DefaultPlaneBoundedVolumeListSceneQuery();
    if (flags & 1)
        operator delete(self);
    return self;
}
