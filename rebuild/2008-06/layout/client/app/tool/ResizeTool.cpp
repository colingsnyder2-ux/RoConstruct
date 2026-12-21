#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ResizeTool.h"
#include "v8datamodel/PartInstance.h"
#include "util/Sound.h"

namespace RBX {
void ResizeTool::capturedDrag(int axisDelta) {
    if (!targetPV.expired()) {
        PartInstance* part = static_cast<PartInstance*>(targetPV.lock().get());
        part->destroyJoints();
        if (part->resize(localNormalId, axisDelta))
            ServiceProvider::create<Soundscape::SoundService>(static_cast<Instance*>(workspace))->playSound(CLICK_SOUND);
        part->join();
    }
}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<RBX::PVInstance>;
template class boost::weak_ptr<RBX::PVInstance>;

#include "StandardVerbs.h"

namespace RBX {
char sResizeTool[] = "Resize";
ResizeTool::ResizeTool(Workspace* w) : Named<ArrowToolBase, sResizeTool>(w), overHandle(false), moveAxis(0), movePerp(0) {}

// dedup: RBX::TToolVerb<class RBX::ResizeTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_ToolVerbFactories.cpp.obj



// dedup: RBX::Named<class RBX::ArrowToolBase,&char * RBX::sResizeTool>::getName defined in client_app_v8datamodel_ToolVerbFactories.cpp.obj


}

// ---- merged from ResizeTool_onMouseUp.cpp ----
namespace RBX
{
	void recordCameraHistory(const char*, const Instance*);
	MouseCommand* ResizeTool::onMouseUp(const UIEvent&) {
		if (captured()) {
			releaseCapture();
			if (!targetPV.expired()) {
				recordCameraHistory(getName().c_str(), workspace);
				workspace->getDataState().setDirty(true);
			}
		}
		return NULL;
	}
}
