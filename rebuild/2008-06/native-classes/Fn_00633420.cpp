// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 00633420 private: static class RBX::Name const & __cdecl RBX::Name::doDeclare<&char * RBX::sBrickColorValue>(void) as its own unit (template mode, extract_fn.py; includes from GeneratedInit_Creators.cpp), no afx prelude.
#include "v8datamodel/BodyMovers.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/Seat.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/Value.h"
#define CREATOR(C, D, N) template const RBX::ICreator& RBX::FactoryProduct<C, D, N>::getCreator();

template RBX::Name const & RBX::Name::doDeclare<RBX::sBrickColorValue>(void);
