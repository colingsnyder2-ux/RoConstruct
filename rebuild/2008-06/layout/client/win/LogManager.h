// =============================================================================
// LogManager.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/LogManager.h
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

#pragma once

#include "util/Log.h"
#include <shlwapi.h>
#include <atlpath.h>
#include <boost/scoped_ptr.hpp>
#include <exception>
#include <string>
#include <vector>

class RobloxCrashReporter;
class MainLogManager;

class LogManager
{
protected:
    RBX::Log* log;
    const DWORD threadId;
    std::string name;

public:
    explicit LogManager(const char* label);
    virtual ~LogManager();
    ATL::CPath GetLogPath() const;
    RBX::Log* getLog();
    virtual std::string getLogPath() = 0;
    static MainLogManager* getMainLogManger();
    static void ReportEvent(WORD type, const char* message);
    static void ReportEvent(WORD, HRESULT, const char*, int);
    static HRESULT ReportCOMError(const GUID&, const char*, HRESULT);
    static HRESULT ReportExceptionAsCOMError(const GUID&, const std::exception&);
    static void ReportException(const std::exception& error);
};

class MainLogManager : public RBX::ILogProvider, public LogManager
{
    boost::scoped_ptr<RobloxCrashReporter> crashReporter;
    std::string logIdentity;

public:
    explicit MainLogManager(const char* productName);
    virtual ~MainLogManager();
    virtual RBX::Log* provideLog();
    virtual std::string getLogPath();
    void startCrashReporter();
    std::string MakeLogFileName(const char* prefix);
    bool hasCrashLogs() const;
    std::vector<std::string> archiveCrashLogs();

private:
    static bool handleDebugAssert(const char*, const std::string&, const char*, int, bool&, bool);
    static bool handleG3DFailure(const char*, const std::string&, const char*, int, bool&, bool);
};

class ThreadLogManager : public LogManager
{
public:
    ThreadLogManager();
    virtual ~ThreadLogManager() {}
    virtual std::string getLogPath();
};
