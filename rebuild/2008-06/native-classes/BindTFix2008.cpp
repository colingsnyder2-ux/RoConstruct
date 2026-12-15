// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs- /MD /I{headers}/bindt-shadow
// BindTFix2008: server-exact boost::function0<void()> converting ctor from
// bind_t<void(void(boost::weak_ptr<RBX::Instance>)), list1<value<shared_ptr<Instance>>>>)
// (2008-06 0063bb70, 100% masked). Minimal TU under bindt-shadow (assign_to by reference).
// Winner copies in DebrisService TUs are renamed away in the n50 swap copies.
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/shared_ptr.hpp>
namespace RBX { class Instance; }
static void cleanupFn(boost::weak_ptr<RBX::Instance> item) { (void)item; }
boost::function<void()> makeFn(boost::shared_ptr<RBX::Instance> item)
{
    return boost::bind(&cleanupFn, item);
}
