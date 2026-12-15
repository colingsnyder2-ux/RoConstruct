// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// 005b7940: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "SoundChannel/SoundChannel.h"

typedef std::_Tree<std::_Tmap_traits<RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound>, std::less<RBX::Soundscape::SoundId>, std::allocator<std::pair<const RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound> > >, 0> >::iterator SoundIter;
typedef void (__cdecl *SoundFn)(const std::pair<RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound> >&);

template SoundFn __cdecl std::for_each<SoundIter, SoundFn>(SoundIter, SoundIter, SoundFn);
