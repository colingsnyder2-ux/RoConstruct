// =============================================================================
// Inferred_005b7940.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/Inferred_005b7940.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "SoundChannel/SoundChannel.h"

typedef std::_Tree<std::_Tmap_traits<RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound>, std::less<RBX::Soundscape::SoundId>, std::allocator<std::pair<const RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound> > >, 0> >::iterator SoundIter;
typedef void (__cdecl *SoundFn)(const std::pair<RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound> >&);

template SoundFn __cdecl std::for_each<SoundIter, SoundFn>(SoundIter, SoundIter, SoundFn);
