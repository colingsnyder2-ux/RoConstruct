// native-flags: /O2 /Ob0 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// W5: 0057b020 DataModel::setDirty(bool) inline virtual (also Ogre Resource::setBackgroundLoaded ICF). Forced out-of-line via /Ob0.
#include "v8datamodel/DataModel.h"
void w5_force_setDirty(RBX::DataModel* d, bool b) { d->RBX::DataModel::setDirty(b); }
