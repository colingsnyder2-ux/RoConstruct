// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include <typeinfo>
#include <boost/bind.hpp>
#include <boost/shared_ptr.hpp>
namespace RBX { class Instance; namespace ViewNew { class ViewG3D { public: virtual void onWorkspaceDescendentAdded(boost::shared_ptr<RBX::Instance>); }; } }

struct fn_004db760_Buffer {
	union {
		const std::type_info* type;
		void* obj_ptr;
		int words[2];
	};
};

extern "C" void fn_004db760(const fn_004db760_Buffer* in, fn_004db760_Buffer* out, int op)
{
	if (op == 3) {
		// get_functor_type_tag
		out->type = &typeid(boost::bind(&RBX::ViewNew::ViewG3D::onWorkspaceDescendentAdded, (RBX::ViewNew::ViewG3D*)0, _1));
		return;
	}
	if (op == 0) {
		// clone
		if (out) {
			out->words[0] = in->words[0];
			out->words[1] = in->words[1];
		}
		return;
	}
	if (op == 1) {
		// destroy: trivial
		return;
	}
	// check_functor_type
	if (*out->type == typeid(boost::bind(&RBX::ViewNew::ViewG3D::onWorkspaceDescendentAdded, (RBX::ViewNew::ViewG3D*)0, _1)))
		out->obj_ptr = (void*)in;
	else
		out->obj_ptr = 0;
}
