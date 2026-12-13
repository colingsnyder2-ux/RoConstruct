// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
// 005d7b60 public: virtual class G3D::Vector3 __thiscall RBX::Reflection::PropDescriptor<class RBX::Humanoid,class G3D::Vector3>::GetSetImpl<class G3D::Vector3 const & (__thiscall RBX::Humanoid::*)(void)const ,void (__thiscall RBX::Humanoid::*)(class G3D::Vector3 const &)>::getValue(class RBX::Reflection::DescribedBase const *)const  as its own unit (template mode, extract_fn.py; includes from Humanoid2008.cpp), no afx prelude.
#include "humanoid/Humanoid2008.h"
#include "v8tree/Service.h"
#include "util/Object.h"
#include "v8datamodel/ModelInstance.h"
#include "AppDraw/DrawAdorn.h"
#include "Network/Players.h"   // findLocalCharacter 0049aca0 (getLocalHumanoidFromContext 005d9bb0)
#include <G3D/g3dmath.h>
#include "v8datamodel/PartInstance.h"   // getIntendedMovementVector(bool) 005d9a50: getCoordinateFrame 00598cb0
#include "v8datamodel/Workspace.h"      // native (read only): getWorldIfInWorkspace 005a3390, findWorkspace 005a3380
#include "v8datamodel/Camera.h"         // native (read only): getCameraSubject 005cc420, setCameraSubject 005cde10
#include "v8kernel/Kernel.h"            // donor: insertConnector2ndPass 005fad50 / removeConnector2ndPass 005fad80
#include "v8datamodel/Teams.h"          // native (read only): getTeamColorForHumanoid 005d6180
#include "util/Color.h"                 // Color::lightGreen 005d7560
#include "RbxGraphics/Adorn.h"

template G3D::Vector3 RBX::Reflection::PropDescriptor<RBX::Humanoid,G3D::Vector3>::GetSetImpl<G3D::Vector3 const & ( RBX::Humanoid::*)(void)const ,void ( RBX::Humanoid::*)(G3D::Vector3 const &)>::getValue(RBX::Reflection::DescribedBase const *)const;
