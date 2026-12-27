// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/NetworkSettings.h"
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "CContent.h"
#include "Network/IdSerializer.h"
#include "stats/Stats.h"
#include "Network/Client2008.h"
#include "reflection/BoundFuncDesc.h"
#include "v8datamodel/HistoryRecord.h"
#include "reflection/reflection.inl"
#include "util/Name.h"
#include <afxwin.h>
#include <boost/thread/condition.hpp>
#include <boost/thread/xtime.hpp>

char sDHTMLWindowService[] = "HtmlService"; // 0092c1f8

static std::map<DWORD, Marshaller*> marshallers; // 0096cec4 (initializer 007eef40, atexit 007fa640)
static boost::recursive_mutex marshallersLock;   // 0096cee4 (initializer 007eef70, atexit 007fa610)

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

Marshaller::~Marshaller() {}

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

namespace RBX
{
	namespace Stats
	{
		template class TypedStatsItem<bool>;                                       // vtable 00824e9c, update 004b51d0
		template Item* Item::createBoundChildItem<bool>(const char*, const bool&); // 004b60c0
	}

	template boost::shared_ptr<Stats::TypedStatsItem<bool> > Creatable<Instance>::create<Stats::TypedStatsItem<bool>,
	    const bool*>(const bool*); // 004b5ca0
}

template boost::detail::shared_count::shared_count(RBX::Network::SharedStringDictionary*); // 004b5d20

// Explicit class instantiation (an explicit member instantiation trips C2248 on the protected WaitItem, see
// AppUnit4B8IdSerializerTemplates.cpp).
template class std::_Tree<
    std::_Tmap_traits<RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem>, std::less<RBX::Guid::Data>,
        std::allocator<std::pair<const RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem> > >,
        false> >; // _Erase 004b7e10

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
	frame->Create(
	    windowClass.lpszClassName, "ROBLOX", WS_OVERLAPPEDWINDOW, CFrameWnd::rectDefault, NULL, NULL, 0, NULL);
}

// 2008-06 Reflection::BoundFuncDesc<Class, void(int), 1> ctor #2 bodies at 004a06b0
// (RBX::Network::Client) and 004a4760 (DHTMLWindow). Byte-identical disassembly; same body,
// different class/reloc targets. Ctor body is the // INFERRED: definition in reflection/BoundFuncDesc.h.
// Explicit class instantiation emits the constructor; no hand-written bodies here.
// MFC/ATL must be included before anything that pulls in windows.h.

// 00499050 ??$_Construct@U?$pair@QAVInstance@RBX@@UHistoryItem@2@@std@@U12@@std@@YAXPAU?$pair@QAVInstance@RBX@@UHistoryIt: explicit template instantiation

// 0041a1d0: boost machinery instantiated for the functor whose typeid the binary names here
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('manager', '', 'void')]

typedef boost::_bi::bind_t<void,
    boost::_mfi::mf1<void, DHTMLWindow, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
    boost::_bi::list2<boost::_bi::value<boost::shared_ptr<DHTMLWindow> >,
        boost::_bi::value<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >
    F;

// Content COM object map entry, pending provider and ABI proof.

OBJECT_ENTRY_AUTO(CLSID_Content, CContent)
