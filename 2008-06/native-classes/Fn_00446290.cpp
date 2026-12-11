// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNATIVE_DEBUGSETTINGS_PENDING /GS- /U_RELEASEASSERT
// 00446290 protected: void __thiscall std::vector<enum RBX::DebugSettings::ErrorReporting,class std::allocator<enum RBX::DebugSettings::ErrorReporting> >::_Insert_n(class std::_Vector_const_iterator<enum RBX::DebugSettings::ErrorReporting,class std::allocator<enum RBX::DebugSettings::ErrorReporting> >,unsigned int,enum RBX::DebugSettings::ErrorReporting const &) as its own unit (template mode, extract_fn.py; includes from DebugSettings.cpp), no afx prelude.
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h" // showModelCoord for setShowModelCoordinateFrames (same include as DebugSettingsCoordinateGetters.cpp)
#include "reflection/enumconverter.h"
#include <G3D/format.h>
#include <stdexcept>
#include "../native-headers/AppUnit500/RenderSpecData.h"

template void std::vector<RBX::DebugSettings::ErrorReporting,std::allocator<RBX::DebugSettings::ErrorReporting> >::_Insert_n(std::_Vector_const_iterator<RBX::DebugSettings::ErrorReporting,std::allocator<RBX::DebugSettings::ErrorReporting> >,unsigned int,RBX::DebugSettings::ErrorReporting const &);
