#include "v8datamodel/DebugSettings.h"
#include "RenderLib/Profiler.h"

namespace RBX {
// dedup: RBX::DebugSettings::videoMemory defined in client_app_v8datamodel_DebugSettings.cpp.obj
// dedup: RBX::DebugSettings::cpuSpeed defined in client_app_v8datamodel_DebugSettings.cpp.obj
// dedup: RBX::DebugSettings::cpuCount defined in client_app_v8datamodel_DebugSettings.cpp.obj
// dedup: RBX::DebugSettings::ram defined in client_app_v8datamodel_DebugSettings.cpp.obj
// dedup: RBX::DebugSettings::shaderModel defined in client_app_v8datamodel_DebugSettings.cpp.obj
std::string DebugSettings::glVendor() const { return Render::SpecData().glVendor; }
std::string DebugSettings::cpu() const { return Render::SpecData().cpu; }
std::string DebugSettings::resolution() const { return Render::SpecData().resolution; }
}
