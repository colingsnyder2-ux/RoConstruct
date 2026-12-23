// =============================================================================
// ViewG3D_functorManager.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/ViewG3D_functorManager.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
