// =============================================================================
// DHTMLWindow__AppUnit428BinderTemplates.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/DHTMLWindow__AppUnit428BinderTemplates.cpp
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

#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"
#include <algorithm>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>

namespace {
typedef CLuaHtmlView::Binder Binder;
typedef CLuaHtmlView::Binder::PropBinding PropBinding;
typedef RBX::Reflection::PropertyDescriptor PropertyDescriptor;

typedef boost::_bi::bind_t<bool, boost::_mfi::mf0<bool, Binder>, boost::_bi::list1<boost::_bi::value<Binder*> > >
    OnChangeCall;
typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, Binder>,
                           boost::_bi::list1<boost::_bi::value<boost::shared_ptr<Binder> > > > UpdateCall;
typedef boost::_bi::bind_t<void, void (*)(const PropertyDescriptor*, const PropertyDescriptor&, Binder*),
                           boost::_bi::list3<boost::arg<1>, boost::reference_wrapper<const PropertyDescriptor>,
                                             boost::_bi::value<Binder*> > > PropertyChangedCall;
typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, PropBinding, const std::string*>,
                           boost::_bi::list2<boost::arg<1>, boost::_bi::value<std::string*> > > SetValueCall;
typedef std::list<boost::shared_ptr<PropBinding> > Bindings;
}

// STOPGAP: explicit instantiation of boost::function0<bool, std::allocator<boost::function_base>  ctor removed (VC9 C2770/C3190); see helper at end of unit.
// STOPGAP: explicit instantiation of boost::function0<void, std::allocator<boost::function_base>  ctor removed (VC9 C2770/C3190); see helper at end of unit.
template boost::slot<boost::function<void(const PropertyDescriptor*)> >::slot(const PropertyChangedCall&);
template SetValueCall std::for_each(Bindings::iterator, Bindings::iterator, SetValueCall);
template boost::detail::shared_count::shared_count(PropBinding*);
template boost::shared_ptr<Binder>::shared_ptr(Binder*);

// STOPGAP (not in the 2008 binary): implicit instantiation of the function ctor(s) above (VC9 C2770/C3190).
void Func_WinMiscE_instantiateCtors(const void* p0, const void* p1)
{
    boost::function0<bool, std::allocator<boost::function_base> > a0(*static_cast<const OnChangeCall*>(p0));
    boost::function0<void, std::allocator<boost::function_base> > a1(*static_cast<const UpdateCall*>(p1));
}
