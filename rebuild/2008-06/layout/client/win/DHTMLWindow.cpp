// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
int nativeDHTMLWindowMemberPointerSize() { return sizeof(&DHTMLWindow::show); }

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

template HRESULT WINAPI ATL::CComCreator2<ATL::CComCreator<ATL::CComObject<CContent> >,
                                          ATL::CComCreator<ATL::CComAggObject<CContent> > >::CreateInstance(void*, REFIID,
                                                                                                          LPVOID*);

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

// 00499050 ??$_Construct@U?$pair@QAVInstance@RBX@@UHistoryItem@2@@std@@U12@@std@@YAXPAU?$pair@QAVInstance@RBX@@UHistoryIt: explicit template instantiation

// 0041a1d0: boost machinery instantiated for the functor whose typeid the binary names here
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

// Content COM object map entry, pending provider and ABI proof.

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

namespace RBX
{
	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::className() { return Name::declare<N>(); }

	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::getClassName() const { return className(); }

	template const Name& NonFactoryProduct<Instance, sDHTMLWindow>::getClassName() const;
}
