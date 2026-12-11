// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 template members of the util/Sound.cpp / reflection run (inactive):
//   Name::callDoDeclare<sDebugSettings>() 005b83c0 (5 B jmp to doDeclare 005b7800);
//   BoundFuncDesc<SoundChannel, void(), 0>::execute 005bc100 and BoundFuncDesc<ChangeHistoryService, void(), 0>::execute
//   0058b090 (both: dynamic_cast the instance, call the stored member-function pointer).
#include "reflection/reflection.h"
#include "SoundChannel/SoundChannel.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/DebugSettings.h"

template void RBX::Name::callDoDeclare<RBX::sDebugSettings>();
template class RBX::Reflection::BoundFuncDesc<RBX::Soundscape::SoundChannel, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::ChangeHistoryService, void(), 0>;
