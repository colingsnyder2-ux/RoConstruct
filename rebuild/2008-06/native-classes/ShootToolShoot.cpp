// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/part-embedded
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ShootTools.h"
#include "v8datamodel/PartInstance.h"
#include "v8world/Primitive.h"
#include "humanoid/Humanoid.h"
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
