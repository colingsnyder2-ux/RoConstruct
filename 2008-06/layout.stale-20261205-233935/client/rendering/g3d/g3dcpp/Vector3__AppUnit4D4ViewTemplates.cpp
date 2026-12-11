// =============================================================================
// Vector3__AppUnit4D4ViewTemplates.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__AppUnit4D4ViewTemplates.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "RenderLib/ViewNew2008.h"
#include "v8tree/Instance.h"
#include <boost/any.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <memory>

template std::auto_ptr<RBX::RenderBase::SceneManager>::~auto_ptr();
template std::auto_ptr<RBX::ViewNew::MaterialFactory>::~auto_ptr();

typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::ViewNew::ViewRbxGfx, bool>,
	boost::_bi::list2<boost::_bi::value<RBX::ViewNew::ViewRbxGfx*>, boost::arg<1> > > InvalidateLightingBind;
typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::ViewNew::ViewRbxGfx, boost::shared_ptr<RBX::Instance> >,
	boost::_bi::list2<boost::_bi::value<RBX::ViewNew::ViewRbxGfx*>, boost::arg<1> > > DescendantAddedBind;

template struct boost::detail::function::functor_manager<InvalidateLightingBind, std::allocator<boost::function_base> >;
template struct boost::detail::function::functor_manager<DescendantAddedBind, std::allocator<boost::function_base> >;

template void RBX::Instance::visitDescendents<DescendantAddedBind>(DescendantAddedBind) const;

template class boost::any::holder<boost::function<void(bool)> >;
template boost::any::any(const boost::function<void(bool)>&);
