// =============================================================================
// UtilMiscDE.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/UtilMiscDE.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// 005b7940: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "SoundChannel/SoundChannel.h"

typedef std::_Tree<std::_Tmap_traits<RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound>, std::less<RBX::Soundscape::SoundId>, std::allocator<std::pair<const RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound> > >, 0> >::iterator SoundIter;
typedef void (__cdecl *SoundFn)(const std::pair<RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound> >&);

template SoundFn __cdecl std::for_each<SoundIter, SoundFn>(SoundIter, SoundIter, SoundFn);

#include <stdlib.h>

// INFERRED: func_0045eef0 is the RBX::Script ctor (object size 0x178), one stack arg.
extern "C" void* __fastcall fn_0045eef0(void* self, int unusedEdx, void* arg);
// INFERRED: func_0045c300 is boost::shared_ptr<Script>::shared_ptr<Script, Creatable<Instance>::Deleter>(p, d); the Deleter is an empty 4-byte value.
extern "C" void* __fastcall fn_0045c300(void* self, int unusedEdx, void* p, int deleter);

extern "C" void* fn_0045f0a0(void* out, void* arg)
{
    int deleter = 0;
    void* p = malloc(0x178);
    void* obj = 0;
    if (p)
        obj = fn_0045eef0(p, 0, arg);
    fn_0045c300(out, 0, obj, deleter);
    return out;
}
