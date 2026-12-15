// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /DNDEBUG /D_MBCS /I{headers}/../../../tools/openrbx/Client/fmod/api/inc /I{headers}/../../../tools/openrbx/Client/fmod/api/inc
// 0066ff20 public: void __thiscall std::_Tree<class std::_Tmap_traits<class RBX::Soundscape::SoundId,class boost::shared_ptr<class RBX::Soundscape::Sound>,struct std::less<class RBX::Soundscape::SoundId>,class std::allocator<struct std::pair<class RBX::Soundscape::SoundId const ,class boost::shared_ptr<class RBX::Soundscape::Sound> > >,0> >::const_iterator::_Dec(void) as its own unit (template mode, extract_fn.py; includes from SoundServiceFmod.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "util/Sound.h"

template void std::_Tree<std::_Tmap_traits<RBX::Soundscape::SoundId,boost::shared_ptr<RBX::Soundscape::Sound>,std::less<RBX::Soundscape::SoundId>,std::allocator<std::pair<RBX::Soundscape::SoundId const ,boost::shared_ptr<RBX::Soundscape::Sound> > >,0> >::const_iterator::_Dec(void);
