// CrashReporter.h
// Declares CrashReportControls, CrashReporter.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <windows.h>
#include <dbghelp.h>

struct CrashReportControls
{
	int actionToTake;
	char appName[128];
	char appVersion[128];
	char pathToMinidump[260];
	char SMTPServer[128];
	char SMTPAccountName[64];
	char emailSender[64];
	char emailSubjectPrefix[128];
	char emailBody[1024];
	char emailRecipient[64];
	MINIDUMP_TYPE minidumpType;
};

class CrashReporter
{
public:
	CrashReportControls controls;
	static CrashReporter* singleton;

	CrashReporter();
	void Start();
	virtual LONG ProcessException(EXCEPTION_POINTERS* ExceptionInfo);
};

// Registry value "SilentCrashReport" (string 00816bc0) != 0, stored to 0096d0f4 by CRobloxApp::initializeSettings
// 0044c760 and read once by RobloxCrashReporter::ProcessException 00427b00. Name provisional (from the value name).
extern bool silentCrashReport;

class RobloxCrashReporter : public CrashReporter
{
public:
    // 00427a20: CrashReporter base is inline (stores CrashReporter::singleton 009706c0); actionToTake = 0xc,
    // pathToMinidump/appName copied, appVersion = CVersionInfo(_AtlBaseModule.m_hInst).GetFileVersionAsString().
    RobloxCrashReporter(const char* pathToMinidump, const char* appName, MINIDUMP_TYPE minidumpType);
    // slot 0 (00427b00)
    virtual LONG ProcessException(EXCEPTION_POINTERS* ExceptionInfo);
};
