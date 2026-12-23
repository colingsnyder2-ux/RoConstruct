// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "gui/ArrowPanel.h"
#include "util/Object.h"
#include <boost/shared_ptr.hpp>

namespace RBX
{
	template<> void Creatable<Instance>::Deleter::operator()(Instance* instance)
	{
		Instance::predelete(instance);
		delete instance;
	}
}

namespace G3D { class Color3; }
namespace RBX { extern char sColor3Value[]; template<class T, char* N> class Value : public Instance {}; }

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void boost::detail::sp_counted_impl_pd<RBX::Value<G3D::Color3,RBX::sColor3Value> *,
    RBX::Creatable<RBX::Instance>::Deleter>::dispose(void);
template void boost::detail::sp_counted_impl_pd<RBX::ArrowButton *,
    RBX::Creatable<RBX::Instance>::Deleter>::dispose(void);
