// RobloxCrashReporter.h
// Declares RobloxCrashReporter.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "Network/CrashReporter.h"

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
