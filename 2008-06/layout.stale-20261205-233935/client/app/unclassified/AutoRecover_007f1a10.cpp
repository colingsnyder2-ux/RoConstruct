// =============================================================================
// AutoRecover_007f1a10.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f1a10.cpp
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

#include <stdlib.h>

// INFERRED: minimal local stand-ins for the reflection types; real headers not shown.
namespace RBX
{
    class RunService;
    namespace Reflection
    {
        template<class T, class Sig>
        class SignalDesc {
        public:
            SignalDesc(const char* name, const char* category);
            ~SignalDesc();
            char storage[64];
        };
    }
}

// INFERRED: the event is a static of type SignalDesc<RunService, void(float)>
typedef RBX::Reflection::SignalDesc<RBX::RunService, void(float)> PlayerAddedDesc;

namespace RBX { namespace Reflection {
    template<> SignalDesc<RBX::RunService, void(float)>::SignalDesc(const char*, const char*);
    template<> SignalDesc<RBX::RunService, void(float)>::~SignalDesc();
}}

PlayerAddedDesc event_PlayerAdded("PlayerAdded", "player");
