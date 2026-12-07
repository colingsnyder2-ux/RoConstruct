// 004096a0 ?create@Creator@?$FactoryProduct@VSelection@RBX@@VInstance@2@$1?sSelection@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Selection.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Selection, RBX::Instance, RBX::sSelection>::Creator::create() const;

// 2008-06 native template instances of the util/ContentProvider.cpp unit in the application range 0055c000..00560000
// (inactive). Verified by tests/record_native_app_unit55c.py (receipt app-unit55c-working.json).
//
// All headers are read-only here. The unit includes the content-cache-inline variant of util/NativeContentProvider.h
// (ContentProvider owner), which declares RBX::operator<(const ContentId&, const ContentId&) inline: the original
// std::less<ContentId>::operator() 0055c000 and the map members that compare keys (_Lbound 0055ca90, find 0055e750,
// insert 0055eed0 / 0055ffc0, operator[] 00560720) call msvcp90 operator<(const string&, const string&) through the
// import directly, so the comparison is inline there; the out-of-line copy 0055bd50 is a one-jmp thunk to that import.
//
// Explicit instantiations only (no helper function that the binary does not contain):
//   * std::map<ContentId, ContentProvider::CachedContent> and its _Tree base (ContentProvider::contentCache, +0x178);
//   * the std::list<ContentRequest> (requestQueue, +0x138) and std::list<FailedUrl> (failedUrls, +0x154) members the
//     unit uses (ctor, push_back / push_front, erase, clear, dtor);
//   * std::vector<RequestCallback> (ContentRequest::callbacks);
//   * boost::shared_ptr<const std::string> from std::string* and its sp_counted_impl_p<std::string>;
//   * Name::declare<sContentProvider>() 0055ddb0 and NonFactoryProduct<Instance, sContentProvider>() 0055c080.
#include "content-cache-inline/util/NativeContentProvider.h"

namespace RBX
{
	template const Name& Name::declare<sContentProvider>();
	// 0055c080: Instance() 0055b7e0, then the ten NonFactoryProduct<Instance, sContentProvider> vtables
	// 0x82dba4 (+0x0) .. 0x82db28 (+0xc4), RTTI .?AV?$NonFactoryProduct@VInstance@RBX@@$1?sContentProvider@...
	template NonFactoryProduct<Instance, sContentProvider>::NonFactoryProduct();
}

template class std::map<RBX::ContentId, RBX::ContentProvider::CachedContent>;
template class std::_Tree<std::_Tmap_traits<RBX::ContentId, RBX::ContentProvider::CachedContent,
	std::less<RBX::ContentId>,
	std::allocator<std::pair<const RBX::ContentId, RBX::ContentProvider::CachedContent> >, false> >;

template std::list<RBX::ContentProvider::FailedUrl>::list();
template void std::list<RBX::ContentProvider::FailedUrl>::push_front(const RBX::ContentProvider::FailedUrl&);
template std::list<RBX::ContentProvider::FailedUrl>::iterator std::list<RBX::ContentProvider::FailedUrl>::erase(
	std::list<RBX::ContentProvider::FailedUrl>::const_iterator, std::list<RBX::ContentProvider::FailedUrl>::const_iterator);
template void std::list<RBX::ContentProvider::FailedUrl>::clear();
template std::list<RBX::ContentProvider::FailedUrl>::~list();

template std::list<RBX::ContentRequest>::list();
template void std::list<RBX::ContentRequest>::push_back(const RBX::ContentRequest&);
template std::list<RBX::ContentRequest>::iterator std::list<RBX::ContentRequest>::erase(
	std::list<RBX::ContentRequest>::const_iterator);
template void std::list<RBX::ContentRequest>::clear();
template std::list<RBX::ContentRequest>::~list();

template class std::vector<RBX::RequestCallback>;

template class boost::detail::sp_counted_impl_p<std::string>;
template boost::shared_ptr<const std::string>::shared_ptr(std::string*);
template void boost::shared_ptr<const std::string>::reset(std::string*);

// 2008-06 native rows of the ScriptContext translation unit (script/ScriptContext.cpp) inside the application range
// 005ac000..005b0000 (inactive). Verified by tests/record_native_app_unit5ac.py; the unit map is in its receipt.
//
// Headers are read-only here: the native script/ScriptContext.h (RTTI .?AV?$DescribedCreatable@VScriptContext@RBX@@
// VInstance@2@$1?sScriptContext@2@3PADA@RBX@@, vtable 0083465c: the class name is a char array, 3PADA, as the header
// declares it) and reflection/reflection.h / v8tree/Instance.h, which declare these template members without bodies.
#include <boost/thread/once.hpp>
#include "script/ScriptContext.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>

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

// DescribedCreatable<ScriptContext>() 005ad930 (base constructor of ScriptContext() 005ae490; it calls
// FactoryProduct<ScriptContext>() 005a8970 and Described<ScriptContext>::classDescriptor() 005ad200)
template RBX::DescribedCreatable<RBX::ScriptContext, RBX::Instance, RBX::sScriptContext>::DescribedCreatable();

// Described<ScriptContext>::classDescriptor() 005ad200 ("ScriptContext", classDescriptor<Instance> 0040ad80)
template R::ClassDescriptor& R::Described<RBX::ScriptContext, RBX::sScriptContext,
	RBX::FactoryProduct<RBX::ScriptContext, RBX::Instance, RBX::sScriptContext> >::classDescriptor();

// FactoryProduct<ScriptContext>::getClassName() const 005ac030 (call_once 00557330 on callDoDeclare<sScriptContext>
// 0042d090, then doDeclare 0042ced0)
template const RBX::Name& RBX::FactoryProduct<RBX::ScriptContext, RBX::Instance, RBX::sScriptContext>::getClassName() const;

// BoundFuncDesc<ScriptContext, void(double), 1>(function, name, arg1Name, security) 005ad9f0 (the header's
// default-argument-free constructor: Value() at +0x40, ret 0x14; its only caller is the static-initializer code at
// 007f4f9a) and its execute 005ada90 (vtable 008346a0,
// RTTI .?AV?$BoundFuncDesc@VScriptContext@RBX@@$$A6AXN@Z$00@Reflection@RBX@@: slot 1).
template R::BoundFuncDesc<RBX::ScriptContext, void(double), 1>::BoundFuncDesc(
	R::BoundFuncDesc<RBX::ScriptContext, void(double), 1>::FunctionSig, const char*, const char*,
	R::FunctionDescriptor::Security);

// scoped_ptr<Lua::YieldingThreads>::~scoped_ptr 005ae210 (ScriptContext::yieldEvent +0x1a8): ~vector<WaitingThread>
// of the waitingThreads member at +4, then operator delete.
template boost::scoped_ptr<RBX::Lua::YieldingThreads>::~scoped_ptr();

// boost::function0<void> holding boost::bind(&ScriptContext::<void() member>, shared_ptr<ScriptContext>) (RTTI type
// descriptor 0094c938 .?AV?$bind_t@XV?$mf0@XVScriptContext@RBX@@@_mfi@boost@@V?$list1@V?$value@V?$shared_ptr@VScriptContext
// @RBX@@@boost@@@_bi@boost@@@_bi@3@@_bi@boost@@), built by the timeout-watchdog setter 005ae8f0 (not recovered: its
// member is not declared in script/ScriptContext.h) through function0<void>::function0 005ad140 / assign_to 005acee0,
// which store the constant stored vtable 008345d4 = { manager 005acc70, invoker 005acaf0 }. The functor (16 B: the
// 8-byte mf0 plus the shared_ptr) is kept in the function buffer.
typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, RBX::ScriptContext>,
	boost::_bi::list1<boost::_bi::value<boost::shared_ptr<RBX::ScriptContext> > > > ScriptContextSharedBind;
// 005acaf0 void_function_obj_invoker0<ScriptContextSharedBind, void>::invoke (registry name is the Network::Player twin).
template struct boost::detail::function::void_function_obj_invoker0<ScriptContextSharedBind, void>;
// 005acc70 manage(in, out, op) (get_functor_type_tag 3 -> typeid 0094c938, else the tag-dispatched manager) and 005ac960
// manager(in, out, op, mpl::true_) (registry placeholder func_005ac960, 155 B: clone copies the four words in place and
// adds a use_count reference, destroy releases the shared_ptr, check_functor_type compares type_info 0094c938). Both
// compile byte-identical here; the target's manage calls 005ac960 directly, while this compile keeps the 33-byte
// function_obj_tag forwarder out of line (same bytes, different call target).
template struct boost::detail::function::functor_manager<ScriptContextSharedBind, std::allocator<boost::function_base> >;
// 005ad140 function0<void>::function0<ScriptContextSharedBind> and assign_to 005acee0 are instantiated by
// FunctorInst_005ad140.cpp / FunctorInst_005acee0.cpp, not here.

#ifdef SCRIPTCONTEXT_HEADER_DECLARES_ONHOOK
// 005adbf0 (registry placeholder func_005adbf0, 112 B, ret 8): the member that the static lua_Hook scriptHook 005ae230
// (count hook set by openState 005aefa0) calls on getContext(L) while timedOutScripts (00976b78) > 0. exeState (+0x1c8)
// set and Security::Context::current() 00493760 identity GameScript (2) -> std::runtime_error("Game script timout")
// 008346a8 (runtime_error(const string&) 00409d50, _CxxThrowException with 008d1bc8). INFERRED: the name onHook.
// Blocked by headers this unit may not edit: script/ScriptContext.h must declare 'void onHook(lua_State* L,
// lua_Debug* ar);' and core security/SecurityContext.h keeps Context::identity private. Measured byte-identical
// (credited by --infer-names, with __ehhandler 007cfeb9) against scratch copies of both headers; the volatile read
// gives the target's mov/test (exeState is shared with the watchdog through InterlockedExchange).
#include <stdexcept>
#include "security/SecurityContext.h"

namespace RBX
{
	void ScriptContext::onHook(lua_State* L, lua_Debug* ar)
	{
		if (*static_cast<volatile int*>(&exeState))
		{
			if (Security::Context::current().identity == Security::GameScript)
				throw std::runtime_error("Game script timout");
		}
	}
}
#endif

// INFERRED: sub_004096a0 (placeholder name for 004096a0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004096a0()
{
	return Creatable<Instance>::create<Selection>();
}

}

// 0040d210: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "reflection/Metadata.h"

namespace RBX {

template boost::shared_ptr<Reflection::Metadata::Classes> __cdecl Creatable<Instance>::create<Reflection::Metadata::Classes>();

}

// INFERRED: sub_005c3370 (placeholder name for 005c3370 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/BodyColors.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c3370()
{
	return Creatable<Instance>::create<BodyColors>();
}

}

// 0048d200: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "util/RunStateOwner.h"
#include "v8datamodel/DataModel.h"

typedef boost::shared_ptr<RBX::RunService> SA;
typedef boost::shared_ptr<RBX::DataModel> SB;
typedef void (*Fn)(SA, SB, int, int);

template boost::_bi::bind_t<void, Fn, boost::_bi::list_av_4<SA, SB, boost::arg<1>, boost::arg<2> >::type>
boost::bind<void, SA, SB, int, int, SA, SB, boost::arg<1>, boost::arg<2> >(Fn, SA, SB, boost::arg<1>, boost::arg<2>);

// 0048c1c0 ??R?$bind_t@XP6AXV?$shared_ptr@X@boost@@0@ZV?$list2@V?$value@V?$shared_ptr@X@boost@@@_bi@boost@@V123@@_bi@2@@_: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/any.hpp>

template class boost::_bi::bind_t<void,void (__cdecl*)(boost::shared_ptr<void>,boost::shared_ptr<void>),boost::_bi::list2<boost::_bi::value<boost::shared_ptr<void> >,boost::_bi::value<boost::shared_ptr<void> > > >;

// 00458590: real name from the identity registry; body byte-proved against the native headers (named lane)

namespace RBX {

template<>
template<>
boost::shared_ptr<Reflection::Metadata::Properties> Creatable<Instance>::create<Reflection::Metadata::Properties>()
{
	return boost::shared_ptr<Reflection::Metadata::Properties>(new Reflection::Metadata::Properties(), Deleter());
}

}
