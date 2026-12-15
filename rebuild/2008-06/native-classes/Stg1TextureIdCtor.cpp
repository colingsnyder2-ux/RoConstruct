// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
// stg1: TypedPropertyDescriptor<TextureId> protected ctor 005978a0. The original passes Type::singleton<ContentId>()
// (56cd80) as the property type, evaluated before the base-ctor arguments: TextureId is a ContentId-typed property.
#include "reflection/property.h"
#include "reflection/type.h"
#include "util/ContentId.h"
#include "util/TextureId.h"

namespace RBX {
namespace Reflection {
// INFERRED: TextureId properties are typed as ContentId (original ctor 005978a0 evaluates singleton<ContentId>()).
template<> inline const Type& Type::singleton<TextureId>() { return Type::singleton<ContentId>(); }
template TypedPropertyDescriptor<TextureId>::TypedPropertyDescriptor(ClassDescriptor&, const char*, const char*,
    std::auto_ptr<TypedPropertyDescriptor<TextureId>::GetSet>, PropertyDescriptor::Functionality);
}
}
