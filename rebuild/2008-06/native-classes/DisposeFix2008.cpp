// DisposeFix2008: server-exact sp_counted_impl_pd<ArrowButton*, Creatable<Instance>::Deleter>::dispose
// (2008-06 0048ee50, 100% masked). Minimal TU: Deleter::operator() defined in-unit (Instance::predelete +
// delete, FamA form) under the dispose-shadow Instance.h, then explicit dispose instantiation, so the
// deleter inlines as in the original. Winner copies in CreatableSharedCount/ArrowPanel TUs (which only
// declare the deleter) are renamed away in the n50 swap copies.
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/dispose-shadow
#include "gui/ArrowPanel.h"
#include "util/Object.h"
#include <boost/shared_ptr.hpp>

namespace RBX {
template<> void Creatable<Instance>::Deleter::operator()(Instance* instance)
{
    Instance::predelete(instance);
    delete instance;
}
}

namespace G3D { class Color3; }
namespace RBX { extern char sColor3Value[]; template<class T, char* N> class Value : public Instance {}; }
template void boost::detail::sp_counted_impl_pd<RBX::Value<G3D::Color3,RBX::sColor3Value> *,RBX::Creatable<RBX::Instance>::Deleter>::dispose(void);
template void boost::detail::sp_counted_impl_pd<RBX::ArrowButton *,RBX::Creatable<RBX::Instance>::Deleter>::dispose(void);
