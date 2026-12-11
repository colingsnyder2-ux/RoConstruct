// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
#include "v8datamodel/DataModel.h"
#include "v8tree/PropertyChanged.h"

namespace RBX {
// dedup: RBX::DataModel::onChildChanged defined in client_app_v8datamodel_DataModel.cpp.obj





}

// DataModel vtable 008303cc slots 5 / 6 (vtable-slot-base over ??_7ServiceProvider slots 5 / 6, onDescendentAdded
// 005726a0 / onDescendentRemoving 005726c0): each calls the ServiceProvider override, then setDirty(true) through the
// IDataState subobject at +0x1f0 (virtual slot 0, tail call). Both overrides are now declared in the core headers
// v8tree/Service.h (ServiceProvider) and v8datamodel/DataModel.h (DataModel), so the former
// DATAMODEL_HEADER_DECLARES_DESCENDENT_HOOKS guard is dropped.
namespace RBX {
// 0057b040
// dedup: RBX::DataModel::onDescendentAdded defined in client_app_v8datamodel_DataModel.cpp.obj





// 0057b070
// dedup: RBX::DataModel::onDescendentRemoving defined in client_app_v8datamodel_DataModel.cpp.obj




}
