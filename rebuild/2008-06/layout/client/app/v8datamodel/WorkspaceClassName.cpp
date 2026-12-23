// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Workspace.h"
namespace RBX
{
template<class DerivedClass, const char* ClassName>
const Name& NonFactoryProduct<DerivedClass, ClassName>::className() { return Name::declare<ClassName>(); }
template<> const Name& NonFactoryProduct<RootInstance,sWorkspace>::getClassName() const { return className(); }
}

namespace RBX {
template const Name& NonFactoryProduct<RootInstance,sWorkspace>::className();
}
