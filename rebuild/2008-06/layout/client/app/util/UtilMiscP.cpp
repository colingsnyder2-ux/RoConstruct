// 005bb110: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/OgreAuto_RBX_Soundscape_SoundService.cpp"

// INFERRED: 005bb110 is a 5-byte jump to std::_Tree<class std::_Tmap_traits<class RBX::Soundscape::SoundId,class boost::shared_ptr<class RBX::Soundscape::Sound>,struct std::less<class RBX::Soundscape::SoundId>,class std::allocator<struct std::pair<class RBX::Soundscape::SoundId const ,class boost::shared_ptr<class RBX::Soundscape::Sound> > >,0> >::~_Tree<class std::_Tmap_traits<class RBX::Soundscape::SoundId,class boost::shared_ptr<class RBX::Soundscape::Sound>,struct std::less<class RBX::Soundscape::SoundId>,class std::allocator<struct std::pair<class RBX::Soundscape::SoundId const ,class boost::shared_ptr<class RBX::Soundscape::Sound> > >,0> >: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_005bb110 : std::_Tree<class std::_Tmap_traits<class RBX::Soundscape::SoundId,class boost::shared_ptr<class RBX::Soundscape::Sound>,struct std::less<class RBX::Soundscape::SoundId>,class std::allocator<struct std::pair<class RBX::Soundscape::SoundId const ,class boost::shared_ptr<class RBX::Soundscape::Sound> > >,0> > { ~Thunk_005bb110(); };
Thunk_005bb110::~Thunk_005bb110() {}

// INFERRED: Name.h was found at util/Name.h (the earlier error was only about Stats.h).
// INFERRED: the Stats.h path below is a guess; no header excerpt was provided.
#include "util/Name.h"
#include "v8datamodel/Stats.h"

extern "C" void fn_00455dc0();

namespace RBX {

// INFERRED: assumes Name declares
//   template<char** P> static void callDoDeclare();
// and Stats declares
//   static char* sStats;
// Calling the void helper fn_00455dc0 as the last statement should compile to the single `jmp` in the target.
template<>
void Name::callDoDeclare<&Stats::sStats>()
{
    fn_00455dc0();
}

}

// 005ed690: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "reflection/Metadata.h"

template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sFunctions>();

namespace RBX {

// INFERRED: the mangled type PADA with a $1 template argument matches an unsized char array (MSVC encodes arrays as PAD), so the template argument is the array decaying to a pointer.
extern char sControllerService[];

// INFERRED: callDoDeclare tail-jumps to the shared declare routine at 0x45b160, so an explicit instantiation reproduces it.
template void Name::callDoDeclare<sControllerService>();

}

// INFERRED: sub_0045d950 (placeholder name for 0045d950 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/ForceField.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0045d950()
{
	return Creatable<Instance>::create<ForceField>();
}

}

#include "util/UserInputBase.h"

namespace RBX {

void UserInputBase::init(Adorn* adorn)
{
	// INFERRED: the ContentId temp is copied into a TextureId temp, which is then
	// passed by const reference to the virtual setCursorId (vtable slot 7).
	setCursorId(adorn, ContentId::fromAssets("Textures\\ArrowCursor.png"));
}

}

// INFERRED: sub_0063a340 (placeholder name for 0063a340 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Team.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0063a340()
{
	return Creatable<Instance>::create<Team>();
}

}

// INFERRED: sub_0063a3f0 (placeholder name for 0063a3f0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/Clothing.h"
#include "v8tree/Instance.h"
#include "util/Object.h"
#include "boost/shared_ptr.hpp"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0063a3f0()
{
	return Creatable<Instance>::create<Skin>();
}

}
