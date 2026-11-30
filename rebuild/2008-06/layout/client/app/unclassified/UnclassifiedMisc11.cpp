#include <new>

namespace Ogre {
    // INFERRED: minimal stand-in for the real class; the destructor is imported from rgmain.
    class __declspec(dllimport) DefaultIntersectionSceneQuery {
    public:
        virtual ~DefaultIntersectionSceneQuery();
    };
}

// INFERRED: the compiler-generated deleting destructor cannot be written by name in C++,
// so it is emitted as an extern "C" __fastcall function (ecx = this, edx unused).
extern "C" void* __fastcall fn_0068ce10(Ogre::DefaultIntersectionSceneQuery* self, int unusedEdx, unsigned int flags)
{
    self->Ogre::DefaultIntersectionSceneQuery::~DefaultIntersectionSceneQuery();
    if (flags & 1)
        ::operator delete(self);
    return self;
}

namespace Ogre { class Light; }

namespace std {
// INFERRED: VS2008 <algorithm> random-access _Rotate, defined here so the symbol is emitted
template<class _RanIt, class _Diff, class _Ty>
void _Rotate(_RanIt _First, _RanIt _Mid, _RanIt _Last, _Diff *, _Ty *)
{
    _Diff _Shift = _Mid - _First;
    _Diff _Count = _Last - _First;
    for (_Diff _Factor = _Shift; _Factor != 0; )
    {
        _Diff _Tmp = _Count % _Factor;
        _Count = _Factor;
        _Factor = _Tmp;
    }

    if (_Count < _Last - _First)
        for (; 0 < _Count; --_Count)
        {
            _RanIt _Hole = _First + _Count;
            _RanIt _Next = _Hole;
            _Ty _Holeval = *_Hole;
            _RanIt _Next1 = _Next + _Shift == _Last ? _First : _Next + _Shift;
            while (_Next1 != _Hole)
            {
                *_Next = *_Next1;
                _Next = _Next1;
                _Diff _Left = _Last - _Next1;
                _Next1 = _Shift < _Left ? _Next1 + _Shift : _First + (_Shift - _Left);
            }
            *_Next = _Holeval;
        }
}

template void _Rotate<Ogre::Light **, int, Ogre::Light *>(Ogre::Light **, Ogre::Light **, Ogre::Light **, int *, Ogre::Light **);
}

// INFERRED: no native Rectangle2D header; the class is declared locally with only its virtual destructor.
namespace Ogre {
class __declspec(dllimport) Rectangle2D {
public:
    virtual ~Rectangle2D();
};
}

extern "C" void* __fastcall fn_006918c0(Ogre::Rectangle2D* self, int unusedEdx, unsigned int flags)
{
    // Qualified call is non-virtual: direct call through the rgmain import.
    self->Ogre::Rectangle2D::~Rectangle2D();
    if (flags & 1)
        operator delete(self);
    return self;
}

// INFERRED: no Ogre header is available, so SceneNode is declared locally with an imported dtor (rgmain!??1SceneNode@Ogre@@UAE@XZ).
namespace Ogre {
class __declspec(dllimport) SceneNode {
public:
    virtual ~SceneNode();
};
}

// INFERRED: the vector deleting destructor is compiler-generated, so it is written out as a plain function.
extern "C" Ogre::SceneNode* __fastcall fn_0069a2e0(Ogre::SceneNode* self, int unusedEdx, unsigned int flags)
{
    self->Ogre::SceneNode::~SceneNode();
    if (flags & 1)
        operator delete(self);
    return self;
}

namespace Ogre {
// INFERRED: no class header was provided, so this is a minimal local declaration.
// The destructor is imported from rgmain, matching the `call dword ptr [0x80499c]` in the disassembly.
class __declspec(dllimport) InstancedGeometry {
public:
    virtual ~InstancedGeometry();
};
}

// INFERRED: the compiler-generated deleting destructor cannot be written directly,
// so it is emulated as a C-linkage function following the fn_<addr> convention.
// Only bit 0 of the flags is tested, so this is the scalar-delete path.
extern "C" void* __fastcall fn_0069af30(Ogre::InstancedGeometry* self, int unusedEdx, unsigned int flags)
{
    // Qualified call so the destructor is invoked non-virtually, as the disassembly does.
    self->Ogre::InstancedGeometry::~InstancedGeometry();
    if (flags & 1) {
        ::operator delete(static_cast<void*>(self));
    }
    return self;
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
