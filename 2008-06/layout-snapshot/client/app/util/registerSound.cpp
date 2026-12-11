// =============================================================================
// Exact_registerSound.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Exact_registerSound.cpp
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

#include "util/Sound.h"
#include "reflection/reflection.h"

namespace RBX
{
    // Explicit template instantiations for classDescriptor() - must be in RBX::Reflection namespace
    // Matching AppUnit5B4SoundReflection.cpp lines 116-121
    template Reflection::ClassDescriptor& Reflection::Described<Soundscape::SoundService, Soundscape::sSoundService,
        FactoryProduct<Soundscape::SoundService, Instance, Soundscape::sSoundService> >::classDescriptor();
    template Reflection::ClassDescriptor& Reflection::Described<Soundscape::SoundChannel, Soundscape::sSoundChannel,
        FactoryProduct<Soundscape::SoundChannel, Instance, Soundscape::sSoundChannel> >::classDescriptor();
    template Reflection::ClassDescriptor& Reflection::Described<StockSound, sStockSound,
        FactoryProduct<StockSound, Soundscape::SoundChannel, sStockSound> >::classDescriptor();

    // Server match: 100% ?registerSound@RBX@@YAXXZ
    void registerSound()
    {
        Reflection::Described<Soundscape::SoundChannel, Soundscape::sSoundChannel,
            FactoryProduct<Soundscape::SoundChannel, Instance, Soundscape::sSoundChannel> >::classDescriptor();
        Reflection::Described<StockSound, sStockSound,
            FactoryProduct<StockSound, Soundscape::SoundChannel, sStockSound> >::classDescriptor();
        Reflection::Described<Soundscape::SoundService, Soundscape::sSoundService,
            FactoryProduct<Soundscape::SoundService, Instance, Soundscape::sSoundService> >::classDescriptor();
    }
}
