// =============================================================================
// Deleter_call.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Deleter_call.cpp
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
