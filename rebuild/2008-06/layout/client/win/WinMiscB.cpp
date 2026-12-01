// 0041a1d0 ?manager@?$functor_manager@V?$bind_t@XV?$mf1@XVDHTMLWindow@@V?$basic_string@DU?$char_traits@D@std@@V?$allocato: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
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
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "util/Object.h"

template class boost::detail::function::functor_manager<boost::_bi::bind_t<void,boost::_mfi::mf1<void,DHTMLWindow,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,boost::_bi::list2<boost::_bi::value<boost::shared_ptr<DHTMLWindow> >,boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >,std::allocator<boost::function_base> >;

// Inactive native 2008-06 recovery: the ATL template instances of the CContent COM unit inside the application range
// 00414000..00418000 (tests/record_native_app_unit414.py, receipt app-unit414-working.json).
//
// Only ATL templates whose arguments name CContent (or its IID_IContent / LIBID_RobloxLib interface map) are
// instantiated here, so no other translation unit can emit them. The class comes from the committed
// native-headers/CContent.h (included read-only): CComObject<CContent> is 0x94 bytes (CreateInstance pushes 0x94 to
// operator new at 00416b05), the stringstream is at +0xc, and the vtables are 0080eabc / 0080ea98
// (CComObject<CContent>), 0080eb4c (CComAggObject<CContent>) and 0080eb38 / 0080eb14 (CComContainedObject<CContent>),
// each named by its RTTI complete-object locator. CContent::Upload 004166a0 is recovered by CContentUpload.cpp.
// Profile: document-swap flags, VS2008 RTM 21022 (as tests/record_native_content_factory.py).
#include <afxwin.h>
#include "CContent.h"

// Vtables and members: QueryInterface 00416900 (+ adjustor 00416920), Release 004168d0 (+ adjustor 00416930), the
// AddRef adjustor 00416940, the scalar deleting destructor 00416950, and the IDispatchImpl<IContent> members
// GetTypeInfo 004169d0, GetIDsOfNames 00416a30, Invoke 00416a60 with ISupportErrorInfoImpl::InterfaceSupportsErrorInfo
// 00416880 (all through vtable 0080ea98 / 0080eabc).
template class ATL::CComObject<CContent>;
// Constructor 00416bb0, QueryInterface 00416c30, destructor 00416ca0, scalar deleting destructor 00416d00.
template class ATL::CComAggObject<CContent>;
// The IDispatch adjustor thunks 004169a0 / 004169b0 / 004169c0 of vtable 0080eb14.
template class ATL::CComContainedObject<CContent>;
// CComCreator<CComObject<CContent>>::CreateInstance 00416ac0 (+ catch funclet 00416b89),
// CComCreator<CComAggObject<CContent>>::CreateInstance 00416d20 (+ catch funclet 00416dbe) and the
// CComCreator2 dispatcher 00416df0 (DECLARE_AGGREGATABLE of CComCoClass<CContent, &CLSID_Content>).
template HRESULT WINAPI ATL::CComCreator<ATL::CComObject<CContent> >::CreateInstance(void*, REFIID, LPVOID*);
template HRESULT WINAPI ATL::CComCreator<ATL::CComAggObject<CContent> >::CreateInstance(void*, REFIID, LPVOID*);
template HRESULT WINAPI ATL::CComCreator2<ATL::CComCreator<ATL::CComObject<CContent> >,
                                          ATL::CComCreator<ATL::CComAggObject<CContent> > >::CreateInstance(void*, REFIID,
                                                                                                          LPVOID*);

// 2008-06 native template instances of the Network/Replicator.cpp unit inside the application range 004b4000..004b8000
// (inactive). Explicit instantiations only, against the read-only native headers stats/Stats.h and
// Network/IdSerializer.h; the Replicator members that use them in the original (the ReplicatorStatsItem constructor
// 004b62c0 and the signal-instance lookup 004b6730) read Replicator members past +0x2b90 that Network/Replicator2008.h
// leaves pending, so the instances are requested here instead of being implied by those bodies.
//   * Stats::TypedStatsItem<bool> (vtable 00824e9c .?AV?$TypedStatsItem@_N@Stats@RBX@@): update 004b51d0; its
//     Creatable<Instance>::create<TypedStatsItem<bool>, const bool*> 004b5ca0 (malloc 0x178, constructor 004b5100) and
//     Item::createBoundChildItem<bool> 004b60c0 (called from the ReplicatorStatsItem constructor 004b63a9 and from
//     005afe8f). The constructor 004b5100 keeps the known Stats.h gap (the original inlines function0::assign_to down
//     to has_empty_target, 194 bytes; this build 120), as TypedStatsItem<unsigned int> / <int> / <G3D::Stopwatch>.
//   * boost::shared_ptr<SharedStringDictionary>(SharedStringDictionary*): shared_count constructor 004b5d20 (new 0x10,
//     sp_counted_impl_p vtable 00824708 .?AV?$sp_counted_impl_p@VSharedStringDictionary@Network@RBX@@@detail@boost@@),
//     its catch(...) funclet 004b5d8e, boost::checked_delete<SharedStringDictionary> 004b5200 and
//     sp_counted_impl_p<SharedStringDictionary>::dispose 004b5e60 (both call ~SharedStringDictionary 004b3d70);
//     the only caller is the signal-instance lookup 004b6730 (new 0x2a24, SharedStringDictionary() 004b3d10).
//   * std::_Tree<map<Guid::Data, std::vector<IdSerializer::WaitItem> > traits>::_Erase 004b7e10 (IdSerializer::waitItems
//     +0x2b54; ~vector<WaitItem> 004a7fa0), the tree whose erase(first, last) 004b8a80 app-unit4b8 counts.
// Verified by tests/record_native_app_unit4b4.py.
#include "Network/IdSerializer.h"
#include "stats/Stats.h"

namespace RBX
{
	namespace Stats
	{
		template class TypedStatsItem<bool>;                                          // vtable 00824e9c, update 004b51d0
		template Item* Item::createBoundChildItem<bool>(const char*, const bool&);    // 004b60c0
	}
	template boost::shared_ptr<Stats::TypedStatsItem<bool> >
		Creatable<Instance>::create<Stats::TypedStatsItem<bool>, const bool*>(const bool*); // 004b5ca0
}

template boost::detail::shared_count::shared_count(RBX::Network::SharedStringDictionary*); // 004b5d20

// Explicit class instantiation (an explicit member instantiation trips C2248 on the protected WaitItem, see
// AppUnit4B8IdSerializerTemplates.cpp).
template class std::_Tree<std::_Tmap_traits<RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem>,
	std::less<RBX::Guid::Data>, std::allocator<std::pair<const RBX::Guid::Data,
	std::vector<RBX::Network::IdSerializer::WaitItem> > >, false> >;                // _Erase 004b7e10

extern std::string g_00970b88; // INFERRED: global version string at 0x970b88 (std::string, assigned via MSVCP90 operator=(const char*))

extern "C" void fn_0049eb30();
extern "C" void fn_0049eba0();
extern "C" void fn_00491360();
extern "C" void fn_0049a8a0();
extern "C" void fn_0049ec10();
extern "C" void fn_0049ec80();
extern "C" void fn_0049e890();

void __cdecl nativeSetVersion(const char* version)
{
    g_00970b88 = version;
    fn_0049eb30();
    fn_0049eba0();
    fn_00491360();
    fn_0049a8a0();
    fn_0049ec10();
    fn_0049ec80();
    fn_0049e890();
}

// 2008-06 Reflection::BoundFuncDesc<Class, void(int), 1> ctor #2 bodies at 004a06b0
// (RBX::Network::Client) and 004a4760 (DHTMLWindow). Byte-identical disassembly; same body,
// different class/reloc targets. Ctor body is the // INFERRED: definition in reflection/BoundFuncDesc.h.
// Explicit class instantiation emits the constructor; no hand-written bodies here.
// MFC/ATL must be included before anything that pulls in windows.h.
#include "util/RunStateOwner.h"
#include "Network/Client2008.h"
#include "reflection/reflection.h"
#include "reflection/BoundFuncDesc.h"

namespace RBX
{
	namespace Reflection
	{

template class BoundFuncDesc<RBX::Network::Client, void(int), 1>;
template class BoundFuncDesc<::DHTMLWindow, void(int), 1>;

	}
}
