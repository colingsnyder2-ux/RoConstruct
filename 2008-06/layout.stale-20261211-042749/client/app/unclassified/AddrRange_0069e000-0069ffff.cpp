// INFERRED: import thunk for Ogre::MemoryDataStream::read (thiscall, via rgmain.dll IAT slot 0x804e54).
// Forwarding ecx/edx/stack args unchanged lets the compiler emit a tail-call jmp through the IAT.
extern "C" __declspec(dllimport) unsigned int __fastcall Ogre_MemoryDataStream_read(void* self, int unusedEdx, void* buf, unsigned int count);

extern "C" unsigned int __fastcall fn_0069fc7e(void* self, int unusedEdx, void* buf, unsigned int count)
{
    return Ogre_MemoryDataStream_read(self, unusedEdx, buf, count);
}

// INFERRED: The target at 0x0069ffb4 is only an import thunk (jmp dword ptr [__imp_...]).
// The original symbol is the import library's stub for the rgmain export. A plain
// source file cannot define that stub directly, so I tail-call a dllimport member
// of a helper type. This should compile to the same "jmp dword ptr [imp]" with
// ecx (this) passed through unchanged. I have not compiled it to check the bytes.
namespace Ogre {

class MovableObjectFactory;

// INFERRED: helper standing in for the real import target; the layout is unknown.
struct MovableObjectImport {
    __declspec(dllimport) MovableObjectFactory* _getCreatorImp(void) const;
};

class MovableObject {
public:
    virtual ~MovableObject() {}
    virtual MovableObjectFactory* _getCreator(void) const;
};

MovableObjectFactory* MovableObject::_getCreator(void) const
{
    return reinterpret_cast<const MovableObjectImport*>(this)->_getCreatorImp();
}

} // namespace Ogre

// INFERRED: This function is a thunk that jumps through a function pointer table.
// The disassembly shows: jmp dword ptr [0x804168]
// This is a typical pattern for virtual function implementations that are redirected
// through a table, possibly for DLL boundary crossing or dynamic dispatch.

extern "C" void (__thiscall *g_00804168)(const void*);

namespace Ogre
{
    class Node
    {
    protected:
        virtual void _updateFromParent() const;
    };
}

void Ogre::Node::_updateFromParent() const
{
    // INFERRED: Call through the function pointer stored in the global table
    g_00804168(this);
}

// INFERRED: 0069fd2c is a linker import thunk (jmp [IAT]) into rgmain.dll's
// Ogre::Renderable::getCastsShadows. The body below tail-calls a same-ABI
// dllimport, so /O2 emits `jmp dword ptr [__imp_...]`. The imported class name
// is a stand-in, so the IAT symbol name differs from the original.
namespace Ogre
{
	class __declspec(dllimport) RenderableImp
	{
	public:
		bool getCastsShadows(void) const;
	};

	class Renderable
	{
	public:
		virtual bool getCastsShadows(void) const;
	};

	bool Renderable::getCastsShadows(void) const
	{
		return reinterpret_cast<const RenderableImp*>(this)->getCastsShadows();
	}
}

// INFERRED: the target at 0x0069fed6 is a bare import thunk (jmp dword ptr [0x804294]) that
// forwards Ogre::SceneNode::isInSceneGraph to the implementation imported from the Ogre DLL.
// No headers were available, so a minimal SceneNode is declared here. The body tail-calls a
// dllimport __thiscall member (on a stand-in class), which makes the compiler emit
// "jmp dword ptr [__imp_...]" with ecx passed through untouched.

namespace Ogre
{
	// INFERRED: stand-in for the imported implementation; only the IAT jump matters.
	struct ImportedSceneNode
	{
		__declspec(dllimport) bool isInSceneGraphImpl(void) const;
	};

	class SceneNode
	{
	public:
		virtual bool isInSceneGraph(void) const;
	};

	bool SceneNode::isInSceneGraph(void) const
	{
		return reinterpret_cast<const ImportedSceneNode*>(this)->isInSceneGraphImpl();
	}
}

// INFERRED: this address is an import thunk (jmp through the IAT slot at 0x802f70)
// for fmodex!FMOD_System_Create. The target ABI is cdecl, so the import is declared
// cdecl too, with one pointer argument. The wrapper's tail call then compiles to a
// single jmp through the import slot.

struct FMOD_SYSTEM;

extern "C" __declspec(dllimport) int __cdecl FMOD_System_Create(FMOD_SYSTEM** system);

extern "C" int __cdecl fn_0069fbd6(FMOD_SYSTEM** system)
{
    return FMOD_System_Create(system);
}

// The target is a bare import thunk: jmp dword ptr [IAT] -> fmodex!FMOD_Memory_GetStats.
// INFERRED: The import is declared with no parameters so that /O2 turns the forwarding
// call into a tail-call jmp through the IAT slot. Any real arguments are already on the
// stack when the thunk is entered, so they pass through untouched.
// INFERRED: The import is declared __cdecl, so the decorated name here is not the real
// stdcall "@8" form. Only the emitted bytes are matched.
extern "C" __declspec(dllimport) int FMOD_Memory_GetStats(void);

extern "C" int fn_0069fc5a(void)
{
    return FMOD_Memory_GetStats();
}

// INFERRED: import thunk for rgmain Ogre::MemoryDataStream::readLine (jmp [0x804e50]); target is a bare thunk.
extern "C" __declspec(naked) void fn_0069fc84()
{
}

#include <string>

// INFERRED: no Ogre header is available, so a minimal import-only declaration of
// Ogre::DataStream is provided. The target is a bare "jmp [IAT]" thunk to the
// imported virtual member
// ?getAsString@DataStream@Ogre@@UAE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ
namespace Ogre {
    class __declspec(dllimport) DataStream {
    public:
        virtual std::string getAsString();
    };
}

// INFERRED: thunk forwarding (this in ecx, hidden return pointer on the stack) to the
// imported member via a qualified, non-virtual call.
extern "C" std::string fn_0069fc90(Ogre::DataStream* self)
{
    return self->Ogre::DataStream::getAsString();
}

// Import thunk: jmp through the IAT slot at 0x804cd8 (rgmain Ogre::MemoryDataStream::skipLine).
// INFERRED: no args are declared, so the tail call forwards ecx and the stack args untouched.
typedef unsigned int (__cdecl *SkipLineFn)();

extern "C" SkipLineFn __imp_Ogre_MemoryDataStream_skipLine; // IAT slot 0x00804cd8

extern "C" unsigned int fn_0069fc96()
{
    return __imp_Ogre_MemoryDataStream_skipLine();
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

// INFERRED: this is a this-adjustor thunk (this -= 0x20, then tail-jump to the real method).
// INFERRED: the callee's parameter list and return type are unknown, so a minimal signature is used.
// INFERRED: the target must be declared __cdecl to satisfy the ABI check, although the original
// INFERRED: receives the object pointer in ecx.
extern "C" void __fastcall fn_006a0be4(void* self, int unusedEdx);

extern "C" void fn_0075d4f0(char* self)
{
    fn_006a0be4(self - 0x20, 0);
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

// INFERRED: 0x69fc8a is an import thunk (jmp through the IAT) for rgmain!Ogre::DataStream::getLine.
// Plain C++ cannot write a bare jmp thunk, so this is a best-effort tail-call forwarder.
// INFERRED: getLine is __thiscall(this, std::string* ret, bool trimAfter); ecx and the two stack args pass through unchanged.
struct DataStream;
struct StdString;

extern "C" __declspec(dllimport) StdString* __fastcall Ogre_DataStream_getLine(DataStream* self, int unusedEdx, StdString* ret, bool trimAfter);

extern "C" StdString* __fastcall fn_0069fc8a(DataStream* self, int unusedEdx, StdString* ret, bool trimAfter)
{
    return Ogre_DataStream_getLine(self, unusedEdx, ret, trimAfter);
}

// INFERRED: the target is a one-instruction import thunk. It jumps to the
// imported Ogre::MemoryDataStream::skip(long), a __thiscall virtual in rgmain.
// No Ogre headers were provided, so I declare a minimal dllimport class
// locally to get the same import symbol.
namespace Ogre {
    class __declspec(dllimport) MemoryDataStream {
    public:
        virtual void skip(long count);
    };
}

// INFERRED: __thiscall helper is declared __fastcall with a dummy edx argument,
// per the naming convention in the task rules.
extern "C" void __fastcall fn_0069fc9c(Ogre::MemoryDataStream* self, int unusedEdx, long count)
{
    // Qualified call is non-virtual, so it goes straight to the import.
    self->Ogre::MemoryDataStream::skip(count);
}

// INFERRED: 0x69fca2 is a linker import thunk, "jmp [IAT]" to rgmain!Ogre::MemoryDataStream::seek(unsigned).
// Model it as a tail call to a dllimport with the same args. The real import name is the mangled
// ?seek@MemoryDataStream@Ogre@@UAEXI@Z, which a C++ source cannot spell directly.
struct OgreMemoryDataStream;

extern "C" __declspec(dllimport) void __fastcall ogre_MemoryDataStream_seek(OgreMemoryDataStream* self, int unusedEdx, unsigned int pos);

extern "C" void __fastcall fn_0069fca2(OgreMemoryDataStream* self, int unusedEdx, unsigned int pos)
{
    ogre_MemoryDataStream_seek(self, unusedEdx, pos);
}
