// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 00633590 private: static void __cdecl RBX::Name::callDoDeclare<&char * RBX::sBrickColorValue>(void) as its own unit (template mode, extract_fn.py; includes from GeneratedInit_Creators.cpp), no afx prelude.
#include "v8datamodel/BodyMovers.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/Seat.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/Value.h"
#define CREATOR(C, D, N) template const RBX::ICreator& RBX::FactoryProduct<C, D, N>::getCreator();

template void RBX::Name::callDoDeclare<RBX::sBrickColorValue>(void);
