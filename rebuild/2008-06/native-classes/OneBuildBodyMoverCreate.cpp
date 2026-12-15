// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// One-build link TU: Creatable<Instance>::create<BodyX>() and its shared_ptr / shared_count instances, compiled against the
// NATIVE BodyMovers.h. The layout unit script/ScriptMiscC.cpp is built with tools/rbxgs/Client/App/include ahead of native-headers
// (donor 2007 Gyro.h: BodyMover::part is a PartInstance*, the exe and native header hold a weak_ptr), so ITS copies of these
// instances malloc 0x148 for BodyForce while the native constructor stores up to 0x154: heap overflow, the object's vptr at +0
// stays the DescribedCreatable base table and File->New crashes in DataModel::onDescendentAdded (onServiceProvider slot 12).
// This object precedes the layout objects in objects.json, so its copies of the same COMDAT symbols win.
#include "v8datamodel/BodyMovers.h"
#include "util/Object.h"

template boost::shared_ptr<RBX::BodyGyro> RBX::Creatable<RBX::Instance>::create<RBX::BodyGyro>();
template boost::shared_ptr<RBX::BodyPosition> RBX::Creatable<RBX::Instance>::create<RBX::BodyPosition>();
template boost::shared_ptr<RBX::BodyVelocity> RBX::Creatable<RBX::Instance>::create<RBX::BodyVelocity>();
template boost::shared_ptr<RBX::BodyAngularVelocity> RBX::Creatable<RBX::Instance>::create<RBX::BodyAngularVelocity>();
template boost::shared_ptr<RBX::BodyForce> RBX::Creatable<RBX::Instance>::create<RBX::BodyForce>();
template boost::shared_ptr<RBX::BodyThrust> RBX::Creatable<RBX::Instance>::create<RBX::BodyThrust>();

template class boost::shared_ptr<RBX::BodyGyro>;
template class boost::shared_ptr<RBX::BodyPosition>;
template class boost::shared_ptr<RBX::BodyVelocity>;
template class boost::shared_ptr<RBX::BodyAngularVelocity>;
template class boost::shared_ptr<RBX::BodyForce>;
template class boost::shared_ptr<RBX::BodyThrust>;
