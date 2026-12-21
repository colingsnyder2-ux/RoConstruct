#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ShootTools.h"
#include "v8datamodel/PartInstance.h"
#include "v8world/Primitive.h"
#include "humanoid/Humanoid2008.h"
#include "util/Sound.h"

namespace RBX {
void ShootTool::shoot(const UIEvent& input) {
 remaining=delay;
 PartInstance* head=Humanoid::getLocalHeadFromContext(workspace);
 if (head) {
  if (!projectile) projectile=createProjectile();
  // 0063e890 calls the release-shape shared_polymorphic_downcast wrapper.
  boost::shared_ptr<PartInstance> part=boost::shared_polymorphic_downcast<PartInstance>(projectile->clone());
  part->setParent(workspace);
  part->getPrimitive()->setPV(launch(input,head->getCoordinateFrame()));
  ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(static_cast<SoundType>(getShootSound()));
 }
}
}

#include "StandardVerbs.h"

namespace RBX {
char sSlingshotTool[] = "Slingshot";
ShootTool::ShootTool(Workspace* w, bool enabled, int delay) : MouseCommand(w), enabled(enabled), delay(delay), remaining(0) {}
// dedup: RBX::TToolVerb<class RBX::SlingshotTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_ToolVerbFactories.cpp.obj
// dedup: RBX::Named<class RBX::ShootTool,&char * RBX::sSlingshotTool>::getName defined in client_app_v8datamodel_ToolVerbFactories.cpp.obj
}
