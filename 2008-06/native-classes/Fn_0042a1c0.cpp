// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-import-length /I{headers}/std-noinline-string /I{headers}/../../../tools/rbxgs/Client/App/include /I{headers}/../../../tools/rbxgs/Client/Rendering/g3d/include /I{headers}/../../../tools/rbxgs/Client/boost_1_34_1/src /I{headers}
// PARKED: 79.67; donor LogManager.h layout: ours stores an extra early vptr at [this+0] (orig only final 0x8104cc); needs header layout fix
// 0042a1c0 public: __thiscall MainLogManager::MainLogManager(char const *) as its own unit (from MainLogManagerRecovery.cpp), no afx prelude; body identical to the source unit. hand-written
#include <afxwin.h>
namespace RBX { const char* get_thread_name(); }
#include "../native-donor-2007/LogManager.h"
#include "util/FileSystem.h"
#include <G3D/Log.h>
#include "util/Guid.h"
#include <G3D/debugAssert.h>
extern MainLogManager* mainLogManager;   // the exe global (MainLogManagerState.cpp)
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

