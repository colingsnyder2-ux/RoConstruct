#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <deque>
#include <string>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <G3D/ReferenceCount.h>
#include <G3D/Vector3.h>
#include <Ogre.h>
#include <OgreStaticGeometry.h>
template class std::_Iterator_with_base<std::bidirectional_iterator_tag,std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::vector<Ogre::ParticleEmitter *,std::allocator<Ogre::ParticleEmitter *> > >,int,std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::vector<Ogre::ParticleEmitter *,std::allocator<Ogre::ParticleEmitter *> > > const *,std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::vector<Ogre::ParticleEmitter *,std::allocator<Ogre::ParticleEmitter *> > > const &,std::_Iterator_base_aux>;
