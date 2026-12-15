// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 005a4750 hand-written: BoundFuncDesc<Workspace, void(shared_ptr<const vector<shared_ptr<Instance>>>), 1>::execute (MakeJoints / BreakJoints descriptors)
// roc-sym: ?execute@?$BoundFuncDesc@VWorkspace@RBX@@$$A6AXV?$shared_ptr@$$CBV?$vector@V?$shared_ptr@VInstance@RBX@@@boost@@V?$allocator@V?$shared_ptr@VInstance@RBX@@@boost@@@std@@@std@@@boost@@@Z$00@Reflection@RBX@@UBEXPAVDescribedBase@23@AAVArguments@FunctionDescriptor@23@@Z
// PARKED: 81.55; original inlines call<void> (virtual-inheritance member-pointer call), header compiles it out of line; prior variants all fail (record_native_app_unit5a4.py REJECTED)
#undef _RELEASEASSERT
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"

namespace RBX { namespace Reflection {
template void BoundFuncDesc<Workspace, void(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >), 1>::execute(DescribedBase*, Arguments&) const;
}}
