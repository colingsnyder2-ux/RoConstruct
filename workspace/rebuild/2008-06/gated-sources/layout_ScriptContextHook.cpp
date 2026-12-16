// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// =============================================================================
// AppUnit5ACScriptContext.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AppUnit5ACScriptContext.cpp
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

#include <boost/thread/once.hpp>
#include "script/ScriptContext.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <stdexcept>
#include "security/SecurityContext.h"

namespace RBX
{
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() {}

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable() {}

	template<class C, class D, const char* N>
	const RBX::Name& FactoryProduct<C, D, N>::className() { return RBX::Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }
}

namespace R = RBX::Reflection;

template R::ClassDescriptor& R::Described<RBX::ScriptContext, RBX::sScriptContext,
	RBX::FactoryProduct<RBX::ScriptContext, RBX::Instance, RBX::sScriptContext> >::classDescriptor();

template R::BoundFuncDesc<RBX::ScriptContext, void(double), 1>::BoundFuncDesc(
	R::BoundFuncDesc<RBX::ScriptContext, void(double), 1>::FunctionSig, const char*, const char*,
	R::FunctionDescriptor::Security);

typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, RBX::ScriptContext>,
	boost::_bi::list1<boost::_bi::value<boost::shared_ptr<RBX::ScriptContext> > > > ScriptContextSharedBind;

#ifdef SCRIPTCONTEXT_HEADER_DECLARES_ONHOOK
// 008346a8 (runtime_error(const string&) 00409d50, _CxxThrowException with 008d1bc8). INFERRED: the name onHook.
namespace RBX
{
	// dedup: RBX::ScriptContext::onHook defined in client_app_util_UtilMiscG.cpp.obj

}
#endif

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template RBX::DescribedCreatable<RBX::ScriptContext, RBX::Instance,
    RBX::sScriptContext>::DescribedCreatable();
template const RBX::Name& RBX::FactoryProduct<RBX::ScriptContext, RBX::Instance,
    RBX::sScriptContext>::getClassName() const;
template boost::scoped_ptr<RBX::Lua::YieldingThreads>::~scoped_ptr();
template struct boost::detail::function::void_function_obj_invoker0<ScriptContextSharedBind, void>;
template struct boost::detail::function::functor_manager<ScriptContextSharedBind,
    std::allocator<boost::function_base> >;

// 005adbf0: count hook body; raises on a game script that ran past its time (string 008346a8).
#include <stdexcept>
#include "security/SecurityContext.h"
namespace RBX
{
    void ScriptContext::onHook(lua_State* L, lua_Debug* ar)
    {
        if (exeState)
        {
            if (Security::Context::current().identity == Security::GameScript)
                throw std::runtime_error("Game script timout");
        }
    }
}
