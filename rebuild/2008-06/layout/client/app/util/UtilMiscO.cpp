// 005b7940: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "SoundChannel/SoundChannel.h"

typedef std::_Tree<std::_Tmap_traits<RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound>, std::less<RBX::Soundscape::SoundId>, std::allocator<std::pair<const RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound> > >, 0> >::iterator SoundIter;
typedef void (__cdecl *SoundFn)(const std::pair<RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound> >&);

template SoundFn __cdecl std::for_each<SoundIter, SoundFn>(SoundIter, SoundIter, SoundFn);

// INFERRED: sub_005bda60 (placeholder name for 005bda60 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/BodyMovers.h"
#include "v8tree/Instance.h"
#include "util/Object.h"
#include "boost/shared_ptr.hpp"
#include "util/Name.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005bda60()
{
	return Creatable<Instance>::create<BodyPosition>();
}

}

// 005bc090 ??0?$BoundFuncDesc@VRunService@RBX@@$$A6AXXZ$0A@@Reflection@RBX@@QAE@P8RunService@2@AEXXZPBDW4Security@Functio: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "reflection/reflection.h"
#include "util/RunStateOwner.h"
#include "reflection/function.h"

template class RBX::Reflection::BoundFuncDesc<RBX::RunService,void __cdecl(void),0>;

// INFERRED: Name.h was found at util/Name.h (the earlier error was only about Stats.h).
// INFERRED: the Stats.h path below is a guess; no header excerpt was provided.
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
