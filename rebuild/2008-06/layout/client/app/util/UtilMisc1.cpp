#include "util/Object.h"
#include "v8tree/Instance.h"

namespace RBX {

// INFERRED: the target is the compiler-generated thunk
// FactoryProduct<ControllerService,Instance,&sControllerService>::
// `vector deleting destructor'`adjustor{20}'.
// It does `sub ecx,14h` and jumps to the primary vector deleting destructor.
// INFERRED: the include paths and the forward declaration below are guesses,
// because the real ControllerService header was not shown.
// INFERRED: the compiler reported that the template's name parameter is a
// plain `const char*`, so the argument is passed as a char array that decays
// to a pointer, not as the address of a char* variable.

class ControllerService;
extern char sControllerService[];

// Explicit instantiation emits the vftable and the adjustor{20} thunk.
template class FactoryProduct<ControllerService, Instance, sControllerService>;

}

// 0058b1c0 is boost::any::holder<RBX::Reflection::Tuple>::clone, not holder<std::vector<Value>> as the identity
// registry names it: its vtable 0083193c holds type() 0058b1b0, which returns the type descriptor 00946340
// .?AUTuple@Reflection@RBX@@ (the holder<vector<Value>> twin 005acd10 sits in vtable 008345c8 whose type() 005acd00
// returns 0092bf60 .?AV?$vector@VValue@...). Its holder constructor 0058b160 copies the Tuple through the
// vector<Value> copy constructor 0055fed0. Explicit instantiation of the Tuple holder.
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
#include "reflection/type.h"
#include "reflection/reflection.h"

template class boost::any::holder<RBX::Reflection::Tuple>;

// 007716b0 ??$callDoDeclare@$1?sMarker@Network@RBX@@3PADA@Name@RBX@@CAXXZ: explicit template instantiation (generic_templates.py, function form, byte-proved standalone)
#include "util/Name.h"
#include "Replicator.h"

template void RBX::Name::callDoDeclare<RBX::Network::sMarker>();
