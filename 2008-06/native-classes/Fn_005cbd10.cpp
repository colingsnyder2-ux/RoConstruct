// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 005cbd10 public: class G3D::ReferenceCountedPointer<class RBX::Controller> __thiscall RBX::ControllerService::getController(enum RBX::Controller::ControllerType,class RBX::PVInstance const *) as its own unit (template mode, extract_fn.py; includes from UserController.cpp), no afx prelude.
#include "v8datamodel/UserController.h"
#include "v8datamodel/PVInstance.h"
#include "util/Math.h"
#include <G3D/Vector3.h>
#pragma warning (push)
#pragma warning (disable : 4355) // warning C4355: 'this' : used in base member initializer list
#pragma warning (pop)
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ResizeTool.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/PartInstance.h"
#include "util/MovementKeys.h"
#include "util/Name.h"
#include "v8datamodel/ForceField.h"

template G3D::ReferenceCountedPointer<RBX::Controller> RBX::ControllerService::getController(RBX::Controller::ControllerType,RBX::PVInstance const *);
