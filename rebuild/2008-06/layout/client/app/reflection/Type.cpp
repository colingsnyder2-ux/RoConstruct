// =============================================================================
// Type.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/reflection/Type.cpp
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

#include "reflection/type.h"
#include "CPropGrid.h"
#include "reflection/object.h"
#include <algorithm>
#include <boost/bind.hpp>

namespace RBX
{
	namespace Reflection
	{
		Value::Value()
			: _type(&Type::singleton<void>())
		{
		}

		SignatureDescriptor::SignatureDescriptor()
			: resultType(&Type::singleton<void>())
		{
		}
	}
}

// INFERRED: operator-new-like allocator, called with one dword (size 4).
// INFERRED: std::list<boost::signals::connection>::_Buynode, thiscall on the object.
extern "C" void* __fastcall fn_0041a800(void* self, int unusedEdx);

struct Node4 {
	void* owner;
};

struct Fn594ae0Obj {
	Node4* node;     // +0x00
	int pad[4];      // INFERRED: untouched by this ctor
	void* listNode;  // +0x14
	int field18;     // +0x18
};

struct Fn594ae0Holder {
	Fn594ae0Obj* ctor();
};

extern "C" Fn594ae0Obj* __fastcall fn_00594ae0(Fn594ae0Obj* self, int unusedEdx)
{
	Node4* n = (Node4*)::operator new(4);
	if (n)
		n->owner = self;
	self->node = n;
	self->listNode = fn_0041a800(self, 0);
	self->field18 = 0;
	return self;
}

inline CPropGrid::Item::Item(const RBX::Reflection::PropertyDescriptor* descriptor, CPropGrid* owner)
	: grid(owner)
{
	addClass(&descriptor->owner);
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Vector_const_iterator<RBX::Reflection::ClassDescriptor const *,
	std::allocator<RBX::Reflection::ClassDescriptor const *> >;
template class std::_Vector_iterator<RBX::Reflection::ClassDescriptor const *,
	std::allocator<RBX::Reflection::ClassDescriptor const *> >;
template class std::vector<RBX::Reflection::ClassDescriptor const *,
	std::allocator<RBX::Reflection::ClassDescriptor const *> >;

template class boost::_bi::value<CPropGrid::Item *>;
template class boost::_mfi::mf1<void,CPropGrid::Item,RBX::Reflection::ClassDescriptor const *>;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Reflection::ClassDescriptor const *> >;
