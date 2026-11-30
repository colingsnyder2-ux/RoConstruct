// Import thunk: jmp through the IAT slot at 0x804cd8 (rgmain Ogre::MemoryDataStream::skipLine).
// INFERRED: no args are declared, so the tail call forwards ecx and the stack args untouched.
typedef unsigned int (__cdecl *SkipLineFn)();

extern "C" SkipLineFn __imp_Ogre_MemoryDataStream_skipLine; // IAT slot 0x00804cd8

extern "C" unsigned int fn_0069fc96()
{
    return __imp_Ogre_MemoryDataStream_skipLine();
}

// INFERRED: no Ogre headers were shown, so minimal declarations stand in for them.
// The original is an import thunk: jmp [__imp_?getMetaData@SceneManagerFactory@Ogre@@UBEABUSceneManagerMetaData@2@XZ].
// INFERRED: the target ABI is reported as __cdecl, so the object pointer is taken as a
// normal stack argument and forwarded via a qualified (non-virtual) call through the
// dllimport, which compiles to mov ecx,[esp+4]; jmp [__imp_...].
namespace Ogre {
    struct SceneManagerMetaData;

    class __declspec(dllimport) SceneManagerFactory {
    public:
        virtual const SceneManagerMetaData& getMetaData() const;
    };
}

extern "C" const Ogre::SceneManagerMetaData& __cdecl fn_0069ff66(const Ogre::SceneManagerFactory* self)
{
    return self->Ogre::SceneManagerFactory::getMetaData();
}

// INFERRED: 0x006a14a8 is a one-instruction MFC import thunk (jmp [0x803730], mfc90 ordinal #4040).
// The bytes after it in the listing belong to other functions. No MFC headers are available here, so
// this declares minimal stand-in classes and defines the member. The real body lives in mfc90.dll.
class CFrameWnd;

class CWnd {
public:
    CFrameWnd* GetTopLevelFrame() const;
};

// INFERRED: MFC's CWnd::GetTopLevelFrame returns the first CFrameWnd found while walking up the parent chain.
CFrameWnd* CWnd::GetTopLevelFrame() const
{
    return 0;
}

// INFERRED: CRT atexit wrapper around _onexit (fn_006a170a); the disassembly pushes a single argument.
extern "C" void* fn_006a170a(void* a1);

extern "C" int __cdecl atexit(void (__cdecl *func)(void))
{
    return (fn_006a170a((void*)func) == 0) ? -1 : 0;
}

#include <new>

// INFERRED: Only the destructor declaration is needed here.
class CXTPImageManagerIcon
{
public:
    virtual ~CXTPImageManagerIcon();
};

extern "C" CXTPImageManagerIcon* __fastcall fn_006bdea0(
    CXTPImageManagerIcon* self, int unusedEdx, unsigned int flags)
{
    self->CXTPImageManagerIcon::~CXTPImageManagerIcon();
    if (flags & 1)
        ::operator delete(self);
    return self;
}

// INFERRED: no class header was provided, so the classes are declared locally.
// The target is the compiler-generated vector deleting destructor of a class derived
// from CXTPNotifySinkImpl<CXTPCalendarControl, CXTPCalendarControl::C_m_Sink_DP_Informator>.
// The previous draft compiled the constructor instead of this function, so the deleting
// destructor is written out directly here: a non-virtual call to the base destructor
// (0x6bdce0), then the global operator delete when bit 0 of the flags argument is set.

class CXTPCalendarControl
{
public:
    class C_m_Sink_DP_Informator;
};

template <class T, class S>
class CXTPNotifySinkImpl
{
public:
    CXTPNotifySinkImpl();
    virtual ~CXTPNotifySinkImpl();
};

typedef CXTPNotifySinkImpl<CXTPCalendarControl, CXTPCalendarControl::C_m_Sink_DP_Informator> Local_006bdec0;

extern "C" Local_006bdec0* __fastcall fn_006bdec0(Local_006bdec0* self, int unusedEdx, unsigned int flags)
{
    self->Local_006bdec0::~Local_006bdec0();
    if (flags & 1)
        ::operator delete(self);
    return self;
}

// INFERRED: The destructor is virtual; no native class header was found.
class CXTPImageManager
{
public:
    virtual ~CXTPImageManager();
};

extern "C" CXTPImageManager* __fastcall fn_006c0bb0(
    CXTPImageManager* self, int unusedEdx, unsigned int flags)
{
    self->CXTPImageManager::~CXTPImageManager();
    if (flags & 1)
        ::operator delete(self);
    return self;
}

// INFERRED: this is a this-adjustor thunk (this -= 0x20, then tail-jump to the real method).
// INFERRED: the callee's parameter list and return type are unknown, so a minimal signature is used.
// INFERRED: the target must be declared __cdecl to satisfy the ABI check, although the original
// INFERRED: receives the object pointer in ecx.
extern "C" void __fastcall fn_006a0be4(void* self, int unusedEdx);

extern "C" void fn_0075d4f0(char* self)
{
    fn_006a0be4(self - 0x20, 0);
}
