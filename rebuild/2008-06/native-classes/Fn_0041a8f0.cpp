// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// hand-written: 0041a8f0 boost::any::holder<boost::function1<void,shared_ptr<Instance>,allocator<function_base>>>::~holder (ICF-folded with 3 other holder<function> dtors; registry label placeholder)
// roc-sym: ??1?$holder@V?$function1@XV?$shared_ptr@VInstance@RBX@@@boost@@V?$allocator@Vfunction_base@boost@@@std@@@boost@@@any@boost@@UAE@XZ
// PARKED: bytes exact, but explicit instantiation drags extra COMDATs (function1::args etc., 6 defs) -> thr5 fails; best exact bytes
#include <string>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/function.hpp>
#include <boost/any.hpp>
namespace RBX { class Instance; }

template boost::any::holder<boost::function1<void, boost::shared_ptr<RBX::Instance>, std::allocator<boost::function_base> > >::~holder();
