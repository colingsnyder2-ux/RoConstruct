// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// STOPGAP: Value::convert<SurfaceType> / convert<Controller::InputType> as plain any_cast refs. The exe calls boost::any_cast<Enum&>(any&)
// directly (005edaf0 SurfaceType / 005ed770 InputType, cdecl on the any*), so the toy Value::convert<Enum> thiscall externs of the
// native get<Enum> (SurfacePropDescriptor.cpp) never had an exe address; these definitions make them real.
#undef _RELEASEASSERT
#include <stdexcept>
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Surfaces.h"
#include "reflection/reflection.h"
#include "util/SurfaceTypeType.h"
namespace RBX { namespace Reflection {
template<> SurfaceType& Value::convert<SurfaceType>() { return boost::any_cast<SurfaceType&>(value); }
template<> Controller::InputType& Value::convert<Controller::InputType>() { return boost::any_cast<Controller::InputType&>(value); }
} }
