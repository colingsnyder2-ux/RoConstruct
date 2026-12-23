// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "util/Sound.h"

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void std::_Tree<std::_Tmap_traits<RBX::Soundscape::SoundId,boost::shared_ptr<RBX::Soundscape::Sound>,
    std::less<RBX::Soundscape::SoundId>,std::allocator<std::pair<RBX::Soundscape::SoundId const ,
    boost::shared_ptr<RBX::Soundscape::Sound> > >,0> >::const_iterator::_Dec(void);
