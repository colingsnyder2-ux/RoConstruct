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

// DHTMLWindow: members right after Instance (sizeof 0x130). Every worker (00417a10..004185c0) locks the
// recursive_mutex at this + 0x130 and reads the CLuaHtmlView* at this + 0x13c.
struct DHTMLWindowLayout
{
	static int instanceSize() { return sizeof(RBX::Instance); }

	static int viewLock() { return offsetof(DHTMLWindow, viewLock); }

	static int view() { return offsetof(DHTMLWindow, view); }

	static int lockSize() { return sizeof(boost::recursive_mutex); }
};

int nativeDHTMLWindowInstanceSize()
{
	return DHTMLWindowLayout::instanceSize();
}

int nativeDHTMLWindowViewLockOffset()
{
	return DHTMLWindowLayout::viewLock();
}

int nativeDHTMLWindowViewOffset()
{
	return DHTMLWindowLayout::view();
}

int nativeDHTMLWindowLockSize()
{
	return DHTMLWindowLayout::lockSize();
}

int nativeDHTMLWindowMemberPointerSize()
{
	return sizeof(&DHTMLWindow::show);
}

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

template HRESULT WINAPI ATL::CComCreator2<ATL::CComCreator<ATL::CComObject<CContent> >,
    ATL::CComCreator<ATL::CComAggObject<CContent> > >::CreateInstance(void*, REFIID, LPVOID*);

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

extern std::string
    g_00970b88; // INFERRED: global version string at 0x970b88 (std::string, assigned via MSVCP90 operator=(const char*))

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

// 00499050 ??$_Construct@U?$pair@QAVInstance@RBX@@UHistoryItem@2@@std@@U12@@std@@YAXPAU?$pair@QAVInstance@RBX@@UHistoryIt: explicit template instantiation

// 0041a1d0: boost machinery instantiated for the functor whose typeid the binary names here
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('manager', '', 'void')]

typedef boost::_bi::bind_t<void,
    boost::_mfi::mf1<void, DHTMLWindow, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
    boost::_bi::list2<boost::_bi::value<boost::shared_ptr<DHTMLWindow> >,
        boost::_bi::value<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >
    F;

// INFERRED: the allocator is called with the size only (cdecl, one pushed arg).
// INFERRED: fn_0042b010 is the holder copy-constructor (this = new object, a1 = &source.held).
// It returns "this" in eax, like any MSVC constructor.
extern "C" int __fastcall fn_0042b010(void* self, int unusedEdx, int a1);

// INFERRED: layout is vptr (4 bytes), padding to 8, then the boost::function 'held' member; 0x28 bytes total.
struct HolderClone
{
	char data[0x28];

	static void* operator new(size_t n) { return ::operator new((int)n); }

	static void operator delete(void* p) { ::operator delete(p); }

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
struct Triple
{
	unsigned int a, b, c;
};

// 0060a2f0: RBX::StringConverter<G3D::CoordinateFrame>::convertToValue
// INFERRED: takes one stack pointer argument and returns bool.
extern "C" bool __cdecl fn_0060a2f0(Triple* value);

struct EventHandler
{
	void* state;
	unsigned int reserved;
	Triple payload;

	EventHandler* attach(Triple value, unsigned int unused);
};

EventHandler* EventHandler::attach(Triple value, unsigned int unused)
{
	Triple local = value;
	state = 0;

	if (!fn_0060a2f0(&local))
	{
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

template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<unsigned long const, Marshaller*> > >;
template class std::_Tmap_traits<unsigned long, Marshaller*, std::less<unsigned long>,
    std::allocator<std::pair<unsigned long const, Marshaller*> >, 0>;
template class std::_Tree<std::_Tmap_traits<unsigned long, Marshaller*, std::less<unsigned long>,
    std::allocator<std::pair<unsigned long const, Marshaller*> >, 0> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<unsigned long, Marshaller*, std::less<unsigned long>,
    std::allocator<std::pair<unsigned long const, Marshaller*> >, 0> >::_Node*>;
template class std::allocator<std::pair<unsigned long const, Marshaller*> >;
template class std::deque<boost::function0<void, std::allocator<boost::function_base> >,
    std::allocator<boost::function0<void, std::allocator<boost::function_base> > > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<boost::function0<void, std::allocator<boost::function_base> > > >;
template class std::_Deque_const_iterator<boost::function0<void, std::allocator<boost::function_base> >,
    std::allocator<boost::function0<void, std::allocator<boost::function_base> > >, 1>;
template class std::_Deque_iterator<boost::function0<void, std::allocator<boost::function_base> >,
    std::allocator<boost::function0<void, std::allocator<boost::function_base> > >, 1>;
template class ATL::CComObject<CContent>;
template class ATL::CComAggObject<CContent>;
template class ATL::CComContainedObject<CContent>;
template HRESULT WINAPI ATL::CComCreator<ATL::CComObject<CContent> >::CreateInstance(void*, REFIID, LPVOID*);
template HRESULT WINAPI ATL::CComCreator<ATL::CComAggObject<CContent> >::CreateInstance(void*, REFIID, LPVOID*);
template void std::_Construct<std::pair<RBX::Instance* const, RBX::HistoryItem>,
    std::pair<RBX::Instance* const, RBX::HistoryItem> >(
    std::pair<RBX::Instance* const, RBX::HistoryItem>*, std::pair<RBX::Instance* const, RBX::HistoryItem> const&);
template struct boost::detail::function::functor_manager<F, std::allocator<boost::function_base> >;

namespace RBX
{
	namespace Reflection
	{
		template class BoundFuncDesc<RBX::Network::Client, void(int), 1>;
		template class BoundFuncDesc< ::DHTMLWindow, void(int), 1>;
	}

	template const Name& NonFactoryProduct<Instance, sDHTMLWindow>::getClassName() const;
}

extern "C" long __cdecl _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long __cdecl _InterlockedIncrement(volatile long*);
#pragma intrinsic(_InterlockedIncrement)
extern "C" long __cdecl _InterlockedDecrement(volatile long*);
#pragma intrinsic(_InterlockedDecrement)

struct TypeInfo
{
	void* table;
};

extern TypeInfo expected_type;
extern bool(__thiscall* type_equal)(const TypeInfo*, const TypeInfo*);

struct Control
{
	virtual void unused();
	virtual void dispose();
	virtual void destroy();
	volatile long strong;
	volatile long weak;
};

struct Value
{
	const TypeInfo* type;
	void* first;
	void* second;
	Control* control;
};

void __cdecl func_00418f10(const Value* source, Value* destination, int operation)
{
	if (operation == 0)
	{
		if (destination)
		{
			destination->type = source->type;
			destination->first = source->first;
			destination->second = source->second;
			Control* control = source->control;
			destination->control = control;
			if (control)
				_InterlockedIncrement(&control->strong);
		}
	}
	else if (operation == 1)
	{
		Control* control = destination->control;
		if (control && _InterlockedDecrement(&control->strong) == 0)
		{
			control->dispose();
			if (_InterlockedDecrement(&control->weak) == 0)
				control->destroy();
		}
	}
	else
	{
		destination->type =
		    type_equal(destination->type, &expected_type) ? reinterpret_cast<const TypeInfo*>(source) : 0;
	}
}

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

extern const RBX::Name* g_00973cd4;

extern "C" void fn_007f2bf0()
{
	g_00973cd4 = &RBX::Name::declare("Parent", 3001);
}

// INFERRED: opaque layouts; only offsets used by the disassembly are modelled.
struct RenderSettingsLike
{
	char pad0[0x144];
	float minA; // 0x144
	float maxA; // 0x148
	float minB; // 0x14c
	float maxB; // 0x150
};

struct ViewIface
{ // object at self+0xb0 (vtable only)
	virtual void v0() = 0;
	virtual void v1() = 0;
	virtual float getA() = 0;                                // +8
	virtual float getB() = 0;                                // +0xc
	virtual void set(float a, float b, bool f, float c) = 0; // +0x10
};

struct CameraHolder
{
	char pad[0x288];
	void* camProvider; // 0x288 (vtable pointer of embedded iface)
};

struct WorkspaceLike
{
	char pad[0x204];
	CameraHolder* holder; // 0x204
};

struct ViewSelf
{
	char pad0[0x5c];
	int mode; // 0x5c
	char pad1[0x70 - 0x60];
	WorkspaceLike* ws; // 0x70
	void* wsCount;     // 0x74
	char pad2[0x90 - 0x78];
	double pending; // 0x90
	char pad3[0xb0 - 0x98];
	ViewIface* view; // 0xb0
};

struct DMLock
{
	char data[8];
};

struct Vec3
{
	float x, y, z;
};

extern CRITICAL_SECTION g_viewCs; // 0x96df6c
extern const double kPendingIdle; // 0x8199d0
extern bool g_flag;               // 0x96de64
extern void* g_ogreRoot;          // 0x97db48

extern "C" void __fastcall fn_00411b40(DMLock* lock, int unusedEdx, void* sp0, void* sp1);
extern "C" RenderSettingsLike& fn_00412d50();
extern "C" void __fastcall fn_005773c0(DMLock* lock, int unusedEdx);

extern "C" void __fastcall fn_0045c890(ViewSelf* self, int unusedEdx)
{
	EnterCriticalSection(&g_viewCs);
	if (self->pending == kPendingIdle)
	{
		LeaveCriticalSection(&g_viewCs);
		return;
	}
	double dt = self->pending;
	self->pending = kPendingIdle;
	LeaveCriticalSection(&g_viewCs);

	if (self->view && self->ws)
	{
		DMLock lock;
		fn_00411b40(&lock, 0, self->ws, self->wsCount);

		float a = self->view->getA();
		float b = self->view->getB();
		// INFERRED: scale a/b by dt-dependent factors (constants at 0x819b38..0x819b50)
		if (dt > 0.0)
		{
			a *= 1.0f;
			b *= 1.0f;
		}

		RenderSettingsLike& rs = fn_00412d50();
		a = rs.maxA < a ? rs.maxA : a;
		a = rs.minA > a ? rs.minA : a;
		b = rs.maxB < b ? rs.maxB : b;
		b = rs.minB > b ? rs.minB : b;

		if (self->ws->holder)
		{
			Vec3 d = {0, 0, 0};
			float len = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
			if ((self->mode == 4 || self->mode == 3) && g_ogreRoot)
			{
				g_flag = false;
			}
			self->view->set(a, b, g_flag, len);
		}
		fn_005773c0(&lock, 0);
	}
}

// INFERRED: CRobloxWnd's real header was not provided; treat it as an opaque CWnd-derived object.
struct CRobloxWnd;

// INFERRED: the object at this+0xb8 holds a pointer (at +0xc) to an object whose
// vtable slots 3 and 4 return the surface width and height.
struct RbxSurfaceInner
{
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual int getWidth();
	virtual int getHeight();
};

struct RbxSurfaceHolder
{
	char pad[0xc];
	RbxSurfaceInner* inner;
};

extern "C" void __fastcall fn_0045e6c0(CRobloxWnd* self, int unusedEdx, void* arg); // CRobloxWnd::draw(void*)

static bool g_skipPaintCheck; // 0x96df64

extern "C" bool __fastcall fn_0045e7a0(CRobloxWnd* self, int unusedEdx)
{
	CWnd* wnd = reinterpret_cast<CWnd*>(self);
	RbxSurfaceHolder* holder = *reinterpret_cast<RbxSurfaceHolder**>(reinterpret_cast<char*>(self) + 0xb8);

	if (!g_skipPaintCheck)
	{
		bool needInvalidate = false;
		{
			CPaintDC dc(wnd);
			int left = dc.m_ps.rcPaint.left;
			int top = dc.m_ps.rcPaint.top;
			int right = dc.m_ps.rcPaint.right;
			int bottom = dc.m_ps.rcPaint.bottom;

			if (right != 0 || left != 0 || top != 0 || bottom != 0)
			{
				RbxSurfaceHolder* h = *reinterpret_cast<RbxSurfaceHolder**>(reinterpret_cast<char*>(self) + 0xb8);
				if ((right - left + 1) < h->inner->getWidth() || (bottom - top + 1) < h->inner->getHeight())
				{
					h = *reinterpret_cast<RbxSurfaceHolder**>(reinterpret_cast<char*>(self) + 0xb8);
					h->inner->getWidth();
					h = *reinterpret_cast<RbxSurfaceHolder**>(reinterpret_cast<char*>(self) + 0xb8);
					h->inner->getHeight();
					needInvalidate = true;
				}
			}
		}

		if (needInvalidate)
		{
			CWnd* top = wnd;
			CWnd* p = CWnd::FromHandle(::GetParent(top->m_hWnd));
			while (p)
			{
				top = p;
				p = CWnd::FromHandle(::GetParent(top->m_hWnd));
			}
			::InvalidateRgn(top->m_hWnd, NULL, FALSE);
			g_skipPaintCheck = true;
			return false;
		}
	}
	else
	{
		g_skipPaintCheck = false;
	}

	fn_0045e6c0(self, 0, (void*)1);
	return true;
}

// INFERRED: the owning class is unknown, so the object is taken as a raw pointer.
// Layout from the disassembly: boost::mutex at +0x240, boost::condition at +0x264.
// INFERRED: the function is a thiscall taking a double timeout, with void return.
extern "C" void __fastcall fn_00554e10(char* self, int unusedEdx, double seconds)
{
	// clamp the timeout to >= 0
	double zero = 0.0;
	const double& t = (zero > seconds) ? zero : seconds;
	seconds = t;

	boost::xtime xt;
	boost::xtime_get(&xt, 1);
	// INFERRED: the scale is 1e9 (nanoseconds); it is added to the nsec field only, as in the disassembly.
	xt.nsec += (int)(seconds * 1000000000.0);

	boost::mutex::scoped_lock lock(*(boost::mutex*)(self + 0x240));
	((boost::condition*)(self + 0x264))->timed_wait(lock, xt);
}

// INFERRED: global holding the declared Name's address at 0x00973ec4
extern const RBX::Name* g_00973ec4;

extern "C" void fn_007f2bd0()
{
	g_00973ec4 = &RBX::Name::declare("Name", 3000);
}

// INFERRED: the target is a bare thunk (single jmp to 0x00455ea0). Its signature is
// unknown, so both functions are declared with no parameters and the call compiles to a tail jump.
extern "C" void fn_00455ea0();

extern "C" void fn_00456400()
{
	fn_00455ea0();
}

// INFERRED: field layout comes from the disassembly offsets; the types are guesses.
// INFERRED: the by-value 8-byte argument has a user-defined copy constructor
// (this forces the sub esp,8 / saved-esp pattern seen in the original).
// INFERRED: the code after the virtual call is a catch(...) funclet, and the listener
// pointer at +0xc is cleared after the try/catch.

struct EightBytes
{
	unsigned int a;
	unsigned int b;

	EightBytes() : a(0), b(0) {}

	EightBytes(const EightBytes& o) : a(o.a), b(o.b) {}
};

struct EventDataLike;

struct ListenerTarget
{
	// INFERRED: virtual slot 2 (vtable + 8) is thiscall, takes (int, EightBytes by value).
	virtual void slot0();
	virtual void slot1();
	virtual void slot2(int arg, EightBytes pair);
};

struct EventDataLike
{
	int field0;
	int field4;
	int field8;
	ListenerTarget* listener; // +0x0c
	EightBytes pair;          // +0x10, +0x14
};

// MarshaledListener<Instance, DescendantAdded, ...>::remove(EventData*)
extern "C" void __fastcall fn_004574b0(ListenerTarget* self, int unusedEdx, EventDataLike* arg);

extern "C" void __fastcall fn_00464c60(EventDataLike* self, int unusedEdx)
{
	if (self->listener)
	{
		try
		{
			fn_004574b0(self->listener, 0, self);
			self->listener->slot2(self->field4, self->pair);
		}
		catch (...)
		{
		}
		self->listener = 0;
	}
}
#pragma float_control(pop)
