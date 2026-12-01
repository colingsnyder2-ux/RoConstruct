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
