// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CRobloxView.h"
#include <atlsync.h>
#include "CRenderSettings.h"
#include "util/Profiling.h"
#include "util/DxUserInput.h"
#include "GLG3D/GWindow.h"
#include "GLG3D/RenderDevice.h"
#include "RenderLib/ViewBase2008.h"
#include "RbxGraphics/Adorn2008.h"
#include "v8datamodel/DataModel.h"
#include <afxwin.h>
#include <windows.h>
#include <new>
#include <GLG3D/GWindow.h>
#include "v8datamodel/GlobalSettings.h"
#include <stdexcept>
#include <string>

ATL::CCriticalSection throttleCriticalSection;

void CRobloxWnd::AdjustThrottle(double value)
{
	throttleCriticalSection.Enter();
	pendingThrottle = value;
	throttleCriticalSection.Leave();
}

void CRobloxWnd::InvalidateRunView()
{
	::InvalidateRgn(m_hWnd, NULL, FALSE);
}

extern int nativeStartupMode; // 0096d358

CRobloxWnd::~CRobloxWnd()
{
	setDataModel(0);
}

// INFERRED: 0x006a0c68 is a thiscall helper (probably a base-class/MFC function) that is
extern "C" void __fastcall fn_006a0c68(CRobloxWnd* self);

extern "C" void __fastcall fn_0045bf80(CRobloxWnd* self, int unusedEdx)
{
	self->swapBuffers();
	fn_006a0c68(self);
}

// INFERRED: CRobloxWnd layout not available; fields accessed by raw offset.
extern "C" int __fastcall fn_00575820(void* self, int unusedEdx);
extern "C" int fn_00548cb0(void);
extern "C" void __fastcall fn_0045ad50(void* self, int unusedEdx);                         // GWindow::makeCurrent
extern "C" void __fastcall fn_0045beb0(void* self, int unusedEdx);                         // CRobloxWnd::swapBuffers
extern "C" void __fastcall fn_0045e6c0(void* self, int unusedEdx, void* arg);              // CRobloxWnd::draw
extern "C" void __fastcall fn_005c3f80(void* mark, int unusedEdx, void* profiler, bool b); // Profiling::Mark ctor
extern "C" void __fastcall fn_005c42d0(void* mark, int unusedEdx);                         // Profiling::Mark dtor

// INFERRED: unknown global object with a vtable; slot 2 takes one pointer and returns bool.
struct UnkIface
{
	virtual void slot0();
	virtual void slot1();
	virtual char slot2(void* arg);
};

extern "C" UnkIface* g_0096d510;
extern "C" char g_009738a1;

extern "C" bool __fastcall fn_0045e910(char* self, int unusedEdx)
{
	bool drawn = false;
	char mark[16];
	CPaintDC dc((CWnd*)self);

	if (*(void**)(self + 0xa4) && dc.m_hDC && *(void**)(self + 0x70) && !::IsRectEmpty(&dc.m_ps.rcPaint))
	{
		fn_0045ad50(*(void**)(self + 0xa4), 0);
		if (*(void**)(self + 0xac) == 0)
		{
			RECT rc;
			::GetClientRect(*(HWND*)(self + 0x20), &rc);
			::DrawTextA(dc.m_hDC, "Roblox can't run with your graphics driver", -1, &rc, 0x8000);
		}
		else
		{
			fn_005c3f80(mark, 0, *(void**)(self + 0x98), true);
			fn_0045beb0(self, 0);
			(*(G3D::RenderDevice**)(self + 0xac))->beginFrame();
			fn_0045e6c0(self, 0, (void*)1);
			drawn = true;
			(*(G3D::RenderDevice**)(self + 0xac))->endFrame();
			self[0x8a] = 1;
			if (self[0x8b] == 0)
			{
				char* s = (char*)&CRenderSettings::singleton();
				void* arg = s ? s + 0x14 : 0;
				if (!g_0096d510->slot2(arg) || !fn_00575820(*(void**)(self + 0x70), 0))
				{
					fn_0045beb0(self, 0);
					self[0x8b] = 0;
				}
			}
			else
			{
				fn_0045beb0(self, 0);
				self[0x8b] = 0;
			}
			if (self[0x80])
			{
				self[0x80] = 0;
				fn_00548cb0();
				g_009738a1 = 1;
			}
			fn_005c42d0(mark, 0);
		}
	}
	return drawn;
}

// INFERRED: AFX_MODULE_STATE is private to MFC sources, so it is forward-declared
// here and accessed by raw offsets to match the disassembly.
class AFX_MODULE_STATE;
AFX_MODULE_STATE* __stdcall AfxGetModuleState();

// INFERRED: layout from the disassembly:
// state+4    = m_pCurrentWinApp
// app+0x20   = m_pMainWnd (CWinThread)
// wnd+0x20   = m_hWnd (CWnd)
// wnd+0xf8   = a byte flag in the derived main window class
extern "C" void fn_0045b0d0()
{
	char* state = reinterpret_cast<char*>(AfxGetModuleState());
	char* app = *reinterpret_cast<char**>(state + 4);
	char* wnd = *reinterpret_cast<char**>(app + 0x20);

	if (*reinterpret_cast<unsigned char*>(wnd + 0xf8) != 0)
	{
		HWND hWnd = *reinterpret_cast<HWND*>(wnd + 0x20);
		PostMessageA(hWnd, WM_COMMAND, 0x80f4, 0);
	}
}

// 0045d280 CRobloxWnd::initG3DRenderer (INFERRED name); member form of the fn_0045d280 draft. INFERRED: callee signatures follow the disassembly. Header types for G3D, RBX and CRenderSettings are not available here, so opaque pointers are used.
struct SettingsBlob
{
	int f[0x17];
};

extern "C" void* fn_00482b30(SettingsBlob* s, HWND h);
extern "C" int __fastcall fn_0045ba90(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00449440(void* self, int unusedEdx);
extern "C" void* fn_00569620(void* out);
extern "C" void fn_005693a0(void* so, int type, const char* fmt, ...);
extern "C" void* fn_005690f0(void* out);
extern "C" void __fastcall fn_00600660(void* sp, int unusedEdx);

void CRobloxWnd::initG3DRenderer(int width, int height)
{
	SettingsBlob settings;
	::new (&settings) G3D::GWindow::Settings;
	settings.f[0] = width;
	settings.f[1] = height;
	settings.f[5] = 8;
	settings.f[6] = f88 ? 8 : 0;
	settings.f[7] = 0x18;
	settings.f[8] = 8;
	settings.f[9] = (int)CRenderSettings::aaSamples;

	CClientDC dc(this);
	RECT rc;
	::GetClientRect(m_hWnd, &rc);
	try
	{
		void* win = fn_00482b30(&settings, (HWND)dc.m_hDC);
		fn_0045ba90(this, 0, (int)win);
	}
	catch (std::exception& e)
	{
		if (retries_60 == 0 && fn_00449440((void*)&CRenderSettings::singleton(), 0) == 1)
		{
			++retries_60;
			char sp[8];
			void* so = *(void**)fn_00569620(sp);
			fn_005693a0(so, 2, "OpenGL-G3D failed: \"%s\". Trying RbxGfx.", e.what());
			fn_00600660(sp, 0);
			mode_5c = 3;
			try
			{
				initRbxGfxRenderer(width, height);
			}
			catch (...)
			{
				if (fn_00449440((void*)&CRenderSettings::singleton(), 0) == 1)
				{
					CRenderSettings::singleton().setGraphicsMode((CRenderSettings::GraphicsMode)3);
					char gs[8];
					void* g = *(void**)fn_005690f0(gs);
					((RBX::GlobalSettings*)g)->saveState();
					fn_00600660(gs, 0);
					AfxMessageBox(
					    "There has been an error in graphics initialization. ROBLOX has made changes to your settings.",
					    MB_ICONEXCLAMATION, 0);
					AfxPostQuitMessage(0);
					fn_0045b0d0();
					throw;
				}
				fn_0045b0d0();
				throw std::runtime_error(std::string("Graphics failed to initialize"));
			}
		}
		else
		{
			fn_0045b0d0();
			throw std::runtime_error(std::string("Graphics failed to initialize"));
		}
	}
}
