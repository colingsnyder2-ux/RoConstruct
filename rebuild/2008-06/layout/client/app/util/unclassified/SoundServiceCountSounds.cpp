// =============================================================================
// SoundServiceCountSounds.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/unclassified/SoundServiceCountSounds.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/Sound.h"
#include <map>
#include <boost/shared_ptr.hpp>

void countSounds(const std::map<RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound> >& sounds,
                 size_t& numSounds, size_t& numUnusedSounds)
{
	for (std::map<RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound> >::const_iterator iter = sounds.begin();
	     iter != sounds.end(); ++iter)
	{
		++numSounds;
		if (iter->second->refCount == 0)
			++numUnusedSounds;
	}
}
