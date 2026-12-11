// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "util/Object.h"
#include "reflection/reflection.h"
#include "v8datamodel/Sky.h"
struct P : RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId> { static const int off = sizeof(RBX::Reflection::PropertyDescriptor); };
char (*a)[sizeof(RBX::Reflection::PropertyDescriptor)] = 1;
char (*b)[sizeof(RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>)] = 1;
char (*c)[sizeof(RBX::Reflection::BoundProp<RBX::TextureId,1>)] = 1;
char (*d)[sizeof(RBX::Reflection::Descriptor)] = 1;
