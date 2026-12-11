// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /DNDEBUG /D_MBCS /I{headers}/../../../tools/openrbx/Client/fmod/api/inc /I{headers}/../../../tools/openrbx/Client/fmod/api/inc
// 005bb060 public: __thiscall boost::detail::shared_count::shared_count<class RBX::Soundscape::Sound>(class RBX::Soundscape::Sound *) as its own unit (template mode, extract_fn.py; includes from SoundServiceFmod.cpp), no afx prelude.
#include "util/Sound.h"
#include <G3D/System.h>
#include <fmod.hpp>
#include <fmod_errors.h>
#include <stdlib.h>
#include <stdexcept>
#include <G3D/format.h>
#include "util/standardout.h"
#include "util/Math.h"
#include "v8datamodel/DebugSettings.h"

template boost::detail::shared_count::shared_count<RBX::Soundscape::Sound>(RBX::Soundscape::Sound *);
