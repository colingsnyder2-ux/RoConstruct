#include "Network/NetworkSettings.h"
#include <stddef.h>
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "AppLeaves2008/Marshaller2008.h"
#include "util/standardout.h"
#include <afxwin.h>
#include "CContent.h"
#include "Network/IdSerializer.h"
#include "stats/Stats.h"
#include <boost/shared_ptr.hpp>
#include <string>
#include "util/RunStateOwner.h"
#include "Network/Client2008.h"
#include "reflection/reflection.h"
#include "reflection/BoundFuncDesc.h"
#include <map>
#include <set>
#include <list>
#include <vector>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "v8tree/Instance.h"
#include "v8datamodel/HistoryRecord.h"
#include "util/Object.h"
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include <new>
#include <afx.h>
#include "util/Name.h"

// Layout probes (mov eax, imm32; ret) read by tests/record_native_app_leaves2008_dhtml.py.

// DHTMLWindow: members right after Instance (sizeof 0x130). Every worker (00417a10..004185c0) locks the
// recursive_mutex at this + 0x130 and reads the CLuaHtmlView* at this + 0x13c.
struct DHTMLWindowLayout
{
    static int instanceSize() { return sizeof(RBX::Instance); }
    static int viewLock() { return offsetof(DHTMLWindow, viewLock); }
    static int view() { return offsetof(DHTMLWindow, view); }
    static int lockSize() { return sizeof(boost::recursive_mutex); }
};
int nativeDHTMLWindowInstanceSize() { return DHTMLWindowLayout::instanceSize(); }
int nativeDHTMLWindowViewLockOffset() { return DHTMLWindowLayout::viewLock(); }
int nativeDHTMLWindowViewOffset() { return DHTMLWindowLayout::view(); }
int nativeDHTMLWindowLockSize() { return DHTMLWindowLayout::lockSize(); }
// Member pointers to DHTMLWindow are 8 bytes (function + this adjustment): every BoundFuncDesc initializer pushes
// the function address and a 0 adjustment, and execute 0041c450 calls [desc + 0x38] with this + [desc + 0x3c].
int nativeDHTMLWindowMemberPointerSize() { return sizeof(&DHTMLWindow::show); }

// Inactive native 2008-06 DHTMLWindowService and the Marshaller registry
// original unit (Navigate / SetBody / SetCallback / Resize / Show / Close / Bind / Unbind, DocumentComplete) are not
// recovered: they need the DHTMLWindow class of the unit around 00416e60.

char sDHTMLWindowService[] = "HtmlService";   // 0092c1f8

namespace RBX
{
	// Template members the shared headers only declare (same definitions as Hopper.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}
}

static std::map<DWORD, Marshaller*> marshallers;   // 0096cec4 (initializer 007eef40, atexit 007fa640)
static boost::recursive_mutex marshallersLock;     // 0096cee4 (initializer 007eef70, atexit 007fa610)

// 0041b6f0 (locks 0096cee4, GetCurrentThreadId, marshallers.find 00451600 on 0096cec4)
Marshaller* acquireMarshaller()
{
	boost::recursive_mutex::scoped_lock lock(marshallersLock);
	DWORD threadId = ::GetCurrentThreadId();
	std::map<DWORD, Marshaller*>::iterator iter = marshallers.find(threadId);
	if (iter != marshallers.end())
	{
		iter->second->useCount++;
		return iter->second;
	}
	Marshaller* marshaller = new Marshaller(threadId);
	marshallers[threadId] = marshaller;
	marshaller->useCount++;
	return marshaller;
}

void initializeHtmlMarshaller()
{
	htmlMarshaller = acquireMarshaller();
}

DHTMLWindowService::DHTMLWindowService()
{
	setName("WindowService");
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).

Marshaller::Marshaller(DWORD threadId) : useCount(0)
{
    this->threadId = threadId;
    Create(NULL, NULL, NULL, WS_POPUP);
}

Marshaller::~Marshaller()
{
}

LRESULT Marshaller::onExecute(UINT, WPARAM, LPARAM, BOOL&)
{
    try
    {
        boost::function0<void> function;
        {
            boost::mutex::scoped_lock lock(mutex);
            function = queue.front();
            queue.pop_front();
        }
        function();
    }
    catch (std::exception& e)
    {
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e);
    }
    return 0;
}

void Marshaller::post(boost::function0<void> function)
{
    {
        boost::mutex::scoped_lock lock(mutex);
        queue.push_back(function);
    }
    ::PostMessage(m_hWnd, 0x465, 0, 0);
}

void Marshaller::OnFinalMessage(HWND)
{
    delete this;
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).

// Inactive native 2008-06 recovery: the ATL template instances of the CContent COM unit inside the application range
// 00414000..00418000 (tests/record_native_app_unit414.py, receipt app-unit414-working.json).
//
// Only ATL templates whose arguments name CContent (or its IID_IContent / LIBID_RobloxLib interface map) are
// instantiated here, so no other translation unit can emit them. The class comes from the committed
// operator new at 00416b05), the stringstream is at +0xc, and the vtables are 0080eabc / 0080ea98
// (CComObject<CContent>), 0080eb4c (CComAggObject<CContent>) and 0080eb38 / 0080eb14 (CComContainedObject<CContent>),
// each named by its RTTI complete-object locator. CContent::Upload 004166a0 is recovered by CContentUpload.cpp.
// Profile: document-swap flags, VS2008 RTM 21022 (as tests/record_native_content_factory.py).

// Vtables and members: QueryInterface 00416900 (+ adjustor 00416920), Release 004168d0 (+ adjustor 00416930), the
// AddRef adjustor 00416940, the scalar deleting destructor 00416950, and the IDispatchImpl<IContent> members
// GetTypeInfo 004169d0, GetIDsOfNames 00416a30, Invoke 00416a60 with ISupportErrorInfoImpl::InterfaceSupportsErrorInfo
// 00416880 (all through vtable 0080ea98 / 0080eabc).
// Constructor 00416bb0, QueryInterface 00416c30, destructor 00416ca0, scalar deleting destructor 00416d00.
// The IDispatch adjustor thunks 004169a0 / 004169b0 / 004169c0 of vtable 0080eb14.
// CComCreator<CComObject<CContent>>::CreateInstance 00416ac0 (+ catch funclet 00416b89),
// CComCreator<CComAggObject<CContent>>::CreateInstance 00416d20 (+ catch funclet 00416dbe) and the
// CComCreator2 dispatcher 00416df0 (DECLARE_AGGREGATABLE of CComCoClass<CContent, &CLSID_Content>).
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

// 004495a0: register the application window class and create its MFC frame.
void nativeInitializeCom()
{
    WNDCLASS windowClass;
    windowClass.style = CS_HREDRAW | CS_VREDRAW;
    windowClass.lpfnWndProc = DefWindowProc;
    windowClass.cbClsExtra = 0;
    windowClass.cbWndExtra = 0;
    windowClass.hInstance = AfxGetModuleState()->m_hCurrentInstanceHandle;
    windowClass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    windowClass.hCursor = LoadCursor(NULL, IDC_ARROW);
    windowClass.hbrBackground = NULL;
    windowClass.lpszMenuName = "Menu";
    windowClass.lpszClassName = "ROBLOX-ATOM";
    RegisterClass(&windowClass);
    CFrameWnd* frame = static_cast<CFrameWnd*>(RUNTIME_CLASS(CFrameWnd)->CreateObject());
    frame->Create(windowClass.lpszClassName, "ROBLOX", WS_OVERLAPPEDWINDOW,
                  CFrameWnd::rectDefault, NULL, NULL, 0, NULL);
}

extern std::string g_00970b88; // INFERRED: global version string at 0x970b88 (std::string, assigned via MSVCP90 operator=(const char*))

extern "C" void fn_0049eb30();
extern "C" void fn_0049eba0();
extern "C" void fn_00491360();
extern "C" void fn_0049a8a0();
extern "C" void fn_0049ec10();
extern "C" void fn_0049ec80();

void __cdecl nativeSetVersion(const char* version)
{
    g_00970b88 = version;
    fn_0049eb30();
    fn_0049eba0();
    fn_00491360();
    fn_0049a8a0();
    fn_0049ec10();
    fn_0049ec80();
    RBX::GlobalSettingsItem<RBX::NetworkSettings, RBX::sNetworkSettings>::singleton();
}

// 2008-06 Reflection::BoundFuncDesc<Class, void(int), 1> ctor #2 bodies at 004a06b0
// (RBX::Network::Client) and 004a4760 (DHTMLWindow). Byte-identical disassembly; same body,
// different class/reloc targets. Ctor body is the // INFERRED: definition in reflection/BoundFuncDesc.h.
// Explicit class instantiation emits the constructor; no hand-written bodies here.
// MFC/ATL must be included before anything that pulls in windows.h.

namespace RBX
{
	namespace Reflection
	{

	}
}

// 00499050 ??$_Construct@U?$pair@QAVInstance@RBX@@UHistoryItem@2@@std@@U12@@std@@YAXPAU?$pair@QAVInstance@RBX@@UHistoryIt: explicit template instantiation (generic_templates.py, function form, byte-proved standalone)

// 0041a1d0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('manager', '', 'void')]

typedef boost::_bi::bind_t<void,boost::_mfi::mf1<void,DHTMLWindow,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,boost::_bi::list2<boost::_bi::value<boost::shared_ptr<DHTMLWindow> >,boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > > F;

// INFERRED: the allocator is called with the size only (cdecl, one pushed arg).
// INFERRED: fn_0042b010 is the holder copy-constructor (this = new object, a1 = &source.held).
// It returns "this" in eax, like any MSVC constructor.
extern "C" int __fastcall fn_0042b010(void* self, int unusedEdx, int a1);

// INFERRED: layout is vptr (4 bytes), padding to 8, then the boost::function 'held' member; 0x28 bytes total.
struct HolderClone
{
    char data[0x28];

    static void* operator new(size_t n)
    {
        return ::operator new((int)n);
    }
    static void operator delete(void* p)
    {
        ::operator delete(p);
    }

    // INFERRED: the constructor is not defined here. Its symbol is aliased to
    // fn_0042b010, so the compiler sees a real, non-inlined constructor call
    // whose return value (this) is used as the result of the new-expression.
    explicit HolderClone(const void* heldSrc);
};

// INFERRED: linker alias from the constructor's mangled name to the extern "C" fastcall helper.
#pragma comment(linker, "/alternatename:??0HolderClone@@QAE@PBX@Z=@fn_0042b010@12")

// boost::any::holder<boost::function<void(shared_ptr<Instance>)>>::clone() const
extern "C" void* __fastcall fn_0042b080(void* self, int unusedEdx)
{
    // return new holder(held);
    return new HolderClone((char*)self + 8);
}

// INFERRED: the callee at 0x5875e0 takes one stack argument (the instance) and
// returns the signal object. The other four pushed dwords are consumed by
// fn_0042b400, which has ret 0x10.
extern "C" char* __stdcall fn_005875e0(int instance);
extern "C" int __fastcall fn_0042b400(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

// INFERRED: ecx is unused by the target; arg1 is an output/result block that is also returned.
extern "C" int* __fastcall fn_0042b680(void* self, int unusedEdx, int* out, int instance, int a3, int a4)
{
    if (instance != 0)
    {
        char* sig = fn_005875e0(instance);
        fn_0042b400(sig + 0x10, 0, (int)out, (int)&a4, a3, 0);
        return out;
    }
    out[1] = 0;
    out[2] = 0;
    *((char*)out + 0xc) = 0;
    return out;
}

extern "C" char g_00810618[];

// INFERRED: the mangled target name (?attach@EventHandler@@QAEPAU1@UTriple@@I@Z) names a struct EventHandler
// and a struct Triple, and the real EventHandler header has no attach() member. So both types are declared
// locally, mirroring the verified analog, to produce the exact __thiscall member symbol.
struct Triple {
    unsigned int a, b, c;
};

// 0060a2f0: RBX::StringConverter<G3D::CoordinateFrame>::convertToValue
// INFERRED: takes one stack pointer argument and returns bool.
extern "C" bool __cdecl fn_0060a2f0(Triple* value);

struct EventHandler {
    void* state;
    unsigned int reserved;
    Triple payload;

    EventHandler* attach(Triple value, unsigned int unused);
};

EventHandler* EventHandler::attach(Triple value, unsigned int unused)
{
    Triple local = value;
    state = 0;

    if (!fn_0060a2f0(&local)) {
        Triple* destination = &payload;
        if (destination)
            *destination = local;
        state = reinterpret_cast<void*>(g_00810618);
        return this;
    }

    state = 0;
    return this;
}

// Content COM object map entry, inactive pending provider and ABI proof.

OBJECT_ENTRY_AUTO(CLSID_Content, CContent)

template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<unsigned long const ,Marshaller *> > >;
template class std::_Tmap_traits<unsigned long,Marshaller *,std::less<unsigned long>,std::allocator<std::pair<unsigned long const ,Marshaller *> >,0>;
template class std::_Tree<std::_Tmap_traits<unsigned long,Marshaller *,std::less<unsigned long>,std::allocator<std::pair<unsigned long const ,Marshaller *> >,0> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<unsigned long,Marshaller *,std::less<unsigned long>,std::allocator<std::pair<unsigned long const ,Marshaller *> >,0> >::_Node *>;
template class std::allocator<std::pair<unsigned long const ,Marshaller *> >;
template class std::deque<boost::function0<void,std::allocator<boost::function_base> >,std::allocator<boost::function0<void,std::allocator<boost::function_base> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<boost::function0<void,std::allocator<boost::function_base> > > >;
template class std::_Deque_const_iterator<boost::function0<void,std::allocator<boost::function_base> >,std::allocator<boost::function0<void,std::allocator<boost::function_base> > >,1>;
template class std::_Deque_iterator<boost::function0<void,std::allocator<boost::function_base> >,std::allocator<boost::function0<void,std::allocator<boost::function_base> > >,1>;
template class ATL::CComObject<CContent>;
template class ATL::CComAggObject<CContent>;
template class ATL::CComContainedObject<CContent>;
template HRESULT WINAPI ATL::CComCreator<ATL::CComObject<CContent> >::CreateInstance(void*, REFIID, LPVOID*);
template HRESULT WINAPI ATL::CComCreator<ATL::CComAggObject<CContent> >::CreateInstance(void*, REFIID, LPVOID*);
template void std::_Construct<std::pair<RBX::Instance * const,RBX::HistoryItem>,std::pair<RBX::Instance * const,RBX::HistoryItem> >(std::pair<RBX::Instance * const,RBX::HistoryItem> *,std::pair<RBX::Instance * const,RBX::HistoryItem> const &);
template struct boost::detail::function::functor_manager<F, std::allocator<boost::function_base> >;
namespace RBX {
namespace Reflection {
template class BoundFuncDesc<RBX::Network::Client, void(int), 1>;
template class BoundFuncDesc<::DHTMLWindow, void(int), 1>;
}
}

// ---- merged from DHTMLWindow_className.cpp ----
namespace RBX
{
	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::className() { return Name::declare<N>(); }

	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::getClassName() const { return className(); }

	template const Name& NonFactoryProduct<Instance, sDHTMLWindow>::getClassName() const;
}
