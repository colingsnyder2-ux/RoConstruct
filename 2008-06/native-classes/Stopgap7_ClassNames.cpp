// STOPGAP: functional rewrites of 8 class-name accessors (originals' exact class literals), not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: 0049eba0 NetworkServer / 0049ec10 GlobalSettings / 0059c7f0 Part / 005c3a40 Seat / 005d2760 SpawnLocation are
//   Described<Class,sClass,Base>::classDescriptor(): `static ClassDescriptor d(Base::classDescriptor(), "Class"); return d;`
//   (guard bit, ClassDescriptor ctor 005708f0 with (base&, name), atexit dtor). Bases from the disassembly: NetworkServer ->
//   0049ea10 (Described<Network::Peer>), GlobalSettings -> 0049e9a0, Part -> 00585090 (PVInstance), Seat/SpawnLocation -> Part.
//   Class headers are not instantiated (Seat/Part native headers are blocked on PartInstance size), so these are fn_<addr>.
// 00406770 / 0042ced0 are Name::doDeclare<&Class::sClass>: `static const Name& n = Name::declare("Class", -1); return &n;`.
// 007f4e60 is the namespace-scope static BoundFuncDesc<Workspace,void(),0>("ZoomToExtents", AnyCaller) init (5a0240 = zoomToExtents).
#include "v8datamodel/Workspace.h"
#include "util/Name.h"
#include "reflection/reflection.h"

using namespace RBX;
using RBX::Reflection::ClassDescriptor;

extern "C" {
ClassDescriptor& fn_0049ea10();
ClassDescriptor& fn_0049e9a0();
ClassDescriptor& fn_00585090();

ClassDescriptor& fn_0059c7f0() { static ClassDescriptor d(fn_00585090(), "Part"); return d; }
ClassDescriptor& fn_0049eba0() { static ClassDescriptor d(fn_0049ea10(), "NetworkServer"); return d; }
ClassDescriptor& fn_0049ec10() { static ClassDescriptor d(fn_0049e9a0(), "GlobalSettings"); return d; }
ClassDescriptor& fn_005c3a40() { static ClassDescriptor d(fn_0059c7f0(), "Seat"); return d; }
ClassDescriptor& fn_005d2760() { static ClassDescriptor d(fn_0059c7f0(), "SpawnLocation"); return d; }

const Name* fn_00406770() { static const Name& n = Name::declare("RenderSettings", -1); return &n; }
}
// The toy object spells this one as a C++ function.
void* func_0042ced0() { static const Name& n = Name::declare("ScriptContext", -1); return (void*)&n; }

namespace RBX {
static Reflection::BoundFuncDesc<Workspace, void(), 0> desc_zoomToExtents(&Workspace::zoomToExtents, "ZoomToExtents", Reflection::FunctionDescriptor::AnyCaller);
}
