// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/logfix /I{headers}/variants/mfc-import-length /I{headers}/variants/std-noinline-string /I{headers}
#include <afxwin.h>
namespace RBX { const char* get_thread_name(); }
#include "MainLogManager.h"
#include "util/FileSystem.h"
#include <G3D/Log.h>
std::string MoveRelative(const char*, std::string);
extern MainLogManager* mainLogManager;

// INFERRED: ILogProvider is novtable in the original (0042a1c0 has no base vptr store); scratch header variants/logfix/util/Log.h; logDirectory has external linkage (00427ba0)
CString __stdcall logDirectory()
{
    std::string directory = RBX::FileSystem::getUserAppDataDirectory(true, "logs");
    return directory.c_str();
}

std::string MainLogManager::getLogFileName()
{
    CString directory = logDirectory();
    std::string filename("log_");
    filename += guid;
    filename.erase(12, std::string::npos);
    filename.erase(4, 3);
    filename += ".txt";
    const char* text = filename.c_str();
    char* buffer = directory.GetBuffer(CString::StringLength(text) + directory.GetLength() + 1);
    PathAppendA(buffer, text);
    directory.ReleaseBuffer();
    return std::string(static_cast<const char*>(directory));
}

MainLogManager::~MainLogManager()
{
    if (G3D::Log::common()) {
        std::string path = G3D::Log::getCommonLogFilename();
        delete G3D::Log::common();
        if (RBX::Log::aggregateWorstSeverity == RBX::Log::Error)
            MoveRelative(path.c_str(), "error\\");
        else
            MoveRelative(path.c_str(), "archive\\");
    }
    ::mainLogManager = 0;
}

#include "util/Guid.h"
#include <G3D/debugAssert.h>
#include "PropertyGridItems2008.h"
#include <afxdlgs.h>
#include <fstream>
#include "v8datamodel/DataModel.h"
#include "util/ContentProvider.h"
#include "util/ImageContent.h"
#include <boost/any.hpp>
void __cdecl purecallHandler();

MainLogManager::MainLogManager(const char* productName) : LogManager(productName)
{
    RBX::Guid::generateGUID(guid);
    CullLogs("\\", 32);
    CullLogs("error\\", 32);
    CullLogs("archive\\", 32);

    std::string path = getLogFileName();
    path.erase(path.size() - 4);
    path += "_G3D.txt";
    new G3D::Log(path);

    ::mainLogManager = this;
    RBX::Log::setLogProvider(this);
    G3D::setAssertionHook(handleDebugAssert);
    G3D::setFailureHook(handleG3DFailure);
    _set_purecall_handler(purecallHandler);
}

void MainLogManager::startCrashReporter()
{
    std::string appName("log_");
    appName += guid;
    appName.erase(12, std::string::npos);
    appName.erase(4, 3);
    crashReporter.reset(new RobloxCrashReporter(GetLogPath(), appName.c_str(), MiniDumpWithDataSegs));
    crashReporter->Start();
}

BOOL PreventSetUnhandledExceptionFilter();

LONG WINAPI CrashExceptionFilter(_EXCEPTION_POINTERS* ExceptionInfo)
{
    return CrashReporter::singleton->ProcessException(ExceptionInfo);
}

#pragma auto_inline(off)
void CrashReporter::Start()
{
    SetUnhandledExceptionFilter(CrashExceptionFilter);
    PreventSetUnhandledExceptionFilter();
}
#pragma auto_inline(on)

void SoundItem::browse()
{
    CString filter;
    filter.LoadString(0x86);
    CFileDialog dialog(TRUE, NULL, NULL, 0, filter, NULL, 0, TRUE);
    if (dialog.DoModal() == IDOK) {
        if (grid->dataModel)
            RBX::ServiceProvider::create<RBX::ContentProvider>(static_cast<const RBX::ServiceProvider*>(grid->dataModel));
        RBX::Soundscape::SoundId id = RBX::registerImageContent(
            std::ifstream(dialog.GetPathName(), std::ios::in | std::ios::binary),
            RBX::Name::declare("audio/x-wav", -1));
        applyValue(id);
    }
}

void TextureItem::browse()
{
    CString filter;
    filter.LoadString(0x84);
    CFileDialog dialog(TRUE, NULL, NULL, 0, filter, NULL, 0, TRUE);
    if (dialog.DoModal() == IDOK) {
        std::ifstream stream(dialog.GetPathName(), std::ios::in | std::ios::binary);
        if (grid->dataModel)
            RBX::ServiceProvider::create<RBX::ContentProvider>(static_cast<const RBX::ServiceProvider*>(grid->dataModel));
        RBX::TextureId id = RBX::registerImageContent(stream, RBX::getMimeType(dialog.GetPathName()));
        applyValue(id);
    }
}

template RBX::ContentId boost::any_cast<RBX::ContentId>(boost::any&);

template std::string RBX::Reflection::Value::cast<std::string>();
template RBX::ContentId RBX::Reflection::Value::cast<RBX::ContentId>();
