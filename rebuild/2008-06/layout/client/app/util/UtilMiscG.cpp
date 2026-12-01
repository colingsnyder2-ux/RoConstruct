// INFERRED: sub_005dd820 (placeholder name for 005dd820 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"
#include "../../../../../../tools/rbxgs/Client/App/include/util/Math.h"

namespace RBX {

inline bool sub_isDenormal(float value)
{
	unsigned int bits = *reinterpret_cast<unsigned int*>(&value);
	return (bits & 0x7f800000u) == 0 &&
	       (bits & 0x007fffffu) != 0;
}

#pragma float_control(precise, off, push)

int __cdecl sub_005dd820(float value)
{
	if (Math::isNanInfDenorm(value) || sub_isDenormal(value))
		return 1;
	return 0;
}

#pragma float_control(pop)

}

// 005df140: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "G3D/Matrix3.h"
#include "AppUnit49C_2008/Streaming2008.h"

struct Matrix3;

void __cdecl rotate(::Matrix3& matrix, float angle)
{
	G3D::Matrix3& m = reinterpret_cast<G3D::Matrix3&>(matrix);
	G3D::Matrix3 r = G3D::Matrix3::fromAxisAngle(G3D::Vector3::unitY(), angle);
	m = r * m;
}

// 0076baf0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "LocalBackpack2008/LocalBackpack2008.h"

template void RBX::Name::callDoDeclare<RBX::sLocalBackpackItem>();

// 0040d210 ??$create@VClasses@Metadata@Reflection@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VClasses@Metadata@Reflec: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "reflection/Metadata.h"
#include "util/Object.h"

template boost::shared_ptr<RBX::Reflection::Metadata::Classes> RBX::Creatable<RBX::Instance>::create<RBX::Reflection::Metadata::Classes>();

// 2008-06 native Creatable / FactoryProduct template instances of the application range 00400000..0040c000
// (inactive). Verified by tests/record_native_app_unit400_2008.py. All headers are read-only here.
//
// The rows lie in the COMDAT run of the unit whose static initializers 007ee760..007eebe0 declare the class names
// (Name::doDeclare rows, AppUnit400_2008Names.cpp). Each class has up to four bodies, in link order:
//   * boost::detail::shared_count(C*, Creatable<Instance>::Deleter) (131 B);
//   * boost::shared_ptr<C>(C*, Creatable<Instance>::Deleter) (171 B, the enable_shared_from_this hook-up);
//   * Creatable<Instance>::create<C>() (120 B: malloc(sizeof(C)), C(), shared_ptr<C>(p, Deleter()));
//   * FactoryProduct<C, D, N>::Creator::create() const (175 B, slot 0 of the Creator vtable): calls
//     Creatable<Instance>::create<C>() and returns it as shared_ptr<Object>.
// Classes in link order: RunService (00405e60..), DebugSettings (00406ed0, 00407450, 00407820, 00408ce0),
// CRenderSettings (00408d90..00408f50), Team (00409000..), Network::Player (00409270..), Selection (004094e0..).
// sizeof(C) comes from the native headers and is checked by the malloc size each create<C> passes.
#include "util/RunStateOwner.h"
#include "v8datamodel/DebugSettings.h"
#include "CRenderSettings.h"
#include "v8datamodel/Team.h"
#include "Network/Player.h"
#include "v8datamodel/Selection.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only; this is the definition every Creator vtable slot 0 reaches.
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

template boost::shared_ptr<RBX::RunService> RBX::Creatable<RBX::Instance>::create<RBX::RunService>();
template boost::shared_ptr<RBX::DebugSettings> RBX::Creatable<RBX::Instance>::create<RBX::DebugSettings>();
template boost::shared_ptr<CRenderSettings> RBX::Creatable<RBX::Instance>::create<CRenderSettings>();
template boost::shared_ptr<RBX::Team> RBX::Creatable<RBX::Instance>::create<RBX::Team>();
template boost::shared_ptr<RBX::Network::Player> RBX::Creatable<RBX::Instance>::create<RBX::Network::Player>();
// Selection: create<Selection> 00409620 (malloc 0x174, Selection() 00568180; with shared_ptr<Selection>(Selection*,
// Deleter) 00409570) and its Creator 004096a0. This unit is the one owner of the create<Selection> instance.
template boost::shared_ptr<RBX::Selection> RBX::Creatable<RBX::Instance>::create<RBX::Selection>();

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::RunService, RBX::Instance, RBX::sRunService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::DebugSettings, RBX::GlobalSettings::Item, RBX::sDebugSettings>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<CRenderSettings, RBX::GlobalSettings::Item, sRenderSettings>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Team, RBX::Instance, RBX::sTeam>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Network::Player, RBX::Instance, RBX::Network::sPlayer>::Creator::create() const;
// 004096a0
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Selection, RBX::Instance, RBX::sSelection>::Creator::create() const;

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<CRenderSettings>;
template class boost::shared_ptr<RBX::DebugSettings>;
template class boost::shared_ptr<RBX::Network::Player>;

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

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004096a0()
{
	return Creatable<Instance>::create<Selection>();
}

}

// 0040d210: real name from the identity registry; body byte-proved against the native headers (named lane)

namespace RBX {

template boost::shared_ptr<Reflection::Metadata::Classes> __cdecl Creatable<Instance>::create<Reflection::Metadata::Classes>();

}
