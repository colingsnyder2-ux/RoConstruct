// =============================================================================
// CXTPSoundManager.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CXTPSoundManager.cpp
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

// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/CommandBars
#include "stdafx.h"
#include "XTPSoundManager.h"
#pragma warning (disable : 4201)
#include <mmsystem.h>
#pragma warning (default : 4201)
#pragma message("   Automatically linking with WinMM library")
#pragma message("      (Windows Multimedia System)")
#pragma comment(lib, "winmm.lib")

CXTPSoundManager::CXTPSoundManager()
{
	m_hThread = 0;
	m_bSystemSounds = TRUE;
	m_bTerminate = FALSE;
	m_soundState = xtpSoundNone;
}

CXTPSoundManager* AFX_CDECL XTPSoundManager()
{
	static CXTPSoundManager s_managerInstance;
	return &s_managerInstance;
}

CXTPSoundManager::~CXTPSoundManager()
{
	StopThread();
}

DWORD WINAPI CXTPSoundManager::SoundThreadProc(LPVOID)
{
	XTPSoundManagerState& soundState = XTPSoundManager()->m_soundState;

	while (!XTPSoundManager()->m_bTerminate)
	{
		switch (soundState)
		{
		case xtpSoundMenuCommand:
			::PlaySound (_T("MenuCommand"), NULL, (SND_SYNC | SND_NODEFAULT | SND_ALIAS | SND_NOWAIT));
			soundState = xtpSoundNone;
			break;

		case xtpSoundMenuPopup:
			::PlaySound (_T("MenuPopup"), NULL, (SND_SYNC | SND_NODEFAULT | SND_ALIAS | SND_NOWAIT));
			soundState = xtpSoundNone;
			break;
		}

		::Sleep (5);
	}

	::PlaySound(NULL, NULL, SND_PURGE);

	return 0;
}

void CXTPSoundManager::StartThread()
{
	ASSERT (m_hThread == NULL);

	m_soundState = xtpSoundNone;
	m_bTerminate = FALSE;

	DWORD dwThreadID;

	m_hThread = ::CreateThread(NULL, 0, SoundThreadProc, NULL, CREATE_SUSPENDED, &dwThreadID);
	if (m_hThread != NULL)
	{
		::SetThreadPriority(m_hThread, THREAD_PRIORITY_BELOW_NORMAL);
		::ResumeThread(m_hThread);
	}

}

void CXTPSoundManager::StopThread()
{
	if (m_hThread)
	{
		m_bTerminate = TRUE;

		DWORD dwCount = 0, dwExitCode = 0;

		while (GetExitCodeThread(m_hThread, &dwExitCode) && dwExitCode == STILL_ACTIVE)
		{
			dwCount++;

			if (dwCount > 10)
			{
				TerminateThread(m_hThread, 0);
				break;
			}

			::WaitForSingleObject(m_hThread, 100);
		}

		::CloseHandle(m_hThread);
		m_hThread = 0;
	}
}

void CXTPSoundManager::PlaySystemSound(XTPSoundManagerState state)
{
	if (m_bSystemSounds)
	{
		if (m_hThread == 0)
			StartThread();

		m_soundState = state;
	}
}

void CXTPSoundManager::EnableSystemSounds(BOOL bEnable)
{
	m_bSystemSounds = bEnable;
}

