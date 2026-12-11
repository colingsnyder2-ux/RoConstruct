// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 004a56a0 (hand-written) public: void __thiscall RakNet::BitStream::Write<bool>(bool) as its own unit (template mode, extract_fn.py; includes from AppUnit49C_2008Streaming.cpp), no afx prelude. // PARKED: 26.67; original inlines Write0/Write1 into Write<bool>; donor header declares them out of line (inline defs must precede the specialization in the header)
#include "AppUnit49C_2008/Streaming2008.h"
#include <BitStream.h>
#include <StringCompressor.h>
#include <G3D/CoordinateFrame.h>
#include <G3D/vectorMath.h>
#include "util/Math.h"
#include "util/Quaternion.h"
#include "v8datamodel/BrickColor.h"
#include "reflection/property.h"
#include <typeinfo>
#include <stdexcept>

// INFERRED: the original instance is an inline explicit specialization used by some caller; reference it via a never-emitted constant member pointer.
static void (RakNet::BitStream::* const use)(bool) = &RakNet::BitStream::Write<bool>;
