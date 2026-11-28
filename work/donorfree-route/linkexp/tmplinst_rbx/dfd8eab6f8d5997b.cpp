#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "SoundChannel/SoundChannel.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class std::map<RBX::Soundscape::SoundId,boost::shared_ptr<RBX::Soundscape::Sound>,std::less<RBX::Soundscape::SoundId>,std::allocator<std::pair<RBX::Soundscape::SoundId const ,boost::shared_ptr<RBX::Soundscape::Sound> > > >;
