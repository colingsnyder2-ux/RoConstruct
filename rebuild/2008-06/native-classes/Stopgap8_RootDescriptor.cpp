// STOPGAP: root class-descriptor accessor 0040ad20 (Instance's base): `static ClassDescriptor d; return d;` (no name literal), not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: the ClassDescriptor() ctor (exe 00570820) is private in native-headers/reflection/object.h and the header has no friend for this
//   accessor. Instead of editing the core header, this TU opens access only while including it, then aliases the (public-spelled)
//   ctor symbol it emits to the registry's private-spelled one (access letter A vs Q in the mangled name).
#define private public
#include "v8datamodel/Workspace.h"
#include "reflection/reflection.h"
#undef private
#pragma comment(linker, "/alternatename:??0ClassDescriptor@Reflection@RBX@@QAE@XZ=??0ClassDescriptor@Reflection@RBX@@AAE@XZ")
using RBX::Reflection::ClassDescriptor;
extern "C" ClassDescriptor& fn_0040ad20() { static ClassDescriptor d; return d; }
