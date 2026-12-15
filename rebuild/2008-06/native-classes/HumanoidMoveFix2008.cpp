// HumanoidMoveFix2008: single-function TU with the byte-exact getIntendedMovementVector(bool) 005d9a50
// (y=0 flatten store + single sqrtf compare). Inserted before Humanoid2008.obj so its COMDAT copy wins;
// the full Humanoid2008 rebuild currently drifts 5 other bodies (equalValues x3, render2d,
// onLocalHumanoidEnteringWorkspace) from header changes since that obj was built.
// 2008-06 native RBX::Humanoid (inactive): one original unit (005d74a0..005dccxx; initializers 007f62d0..007f6950,
// atexit 007ff300..007ff660). Evidence in native-headers/humanoid/Humanoid2008.h; verified by
// tests/record_native_humanoid2008.py. Bodies after the donor tools/rbxgs Humanoid.cpp where the 2008 bytes agree.
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /U_RELEASEASSERT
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


namespace RBX
{
	G3D::Vector3 Humanoid::getIntendedMovementVector(bool setWalkMode)
	{
		G3D::Vector3 result = G3D::Vector3::zero();

		if (walkMode == DIRECTION_MOVE)
		{
			result = walkDirection;
		}
		else if (walkMode == CLICK_TO_MOVE)
		{
			PartInstance* torso = getTorso();
			G3D::Vector3 worldPosition;

			if (torso && hasWalkToPoint(worldPosition))
			{
				// Target: the distance test adds 3.0f (0081e380) to the y difference and the flattened delta
				// (y = 0) is stored before the 2.0f (0081c434) comparison; the delta lives in worldPosition's slot.
				// Rejected: donor body (delta.y = 0 before magnitude; separate delta, 308 bytes); separate
				// G3D::Vector3 delta = worldPosition - torsoPosition with y += 3 (335 bytes, extra 12-byte local);
				// in-place `worldPosition -= translation; worldPosition.y += 3.0f` (339 bytes, stores x'/y'/z' as
				// computed). Batch 25: (1) `-=` with `(worldPosition + G3D::Vector3(0, 3, 0)).magnitude()` -> 337
				// bytes, y' no longer stored but x'/z' stored before the subtractions finish; (2) this form
				// (assignment from operator- plus the temporary magnitude) -> 337 bytes, first divergence insn 63
				// (0x5d9b2f): z' is stored before `fadd 3.0f` and the flattened y = 0 store is scheduled before the
				// squares (target: z' stored after the fadd, y = 0 after the sum, sum order z'^2 + x'^2 + Y^2);
				// (3) assignment from operator- with `worldPosition.y += 3.0f; magnitude()` -> 339 bytes (y = 0
				// placed as the target, but sum order Y^2 last via fld st(2)). PARKED after three hypotheses.
				// Batch 36 rejected: `(Vector3(0, 3, 0) + worldPosition).magnitude()` and a named `raised` temporary with
				// y = 0 before the test (both identical, insn 63); y = 0 moved into the else branch (341 bytes).
				G3D::Vector3 delta = worldPosition - torso->getCoordinateFrame().translation;
				worldPosition.x = delta.x;
				worldPosition.y = delta.y + 3.0f;
				worldPosition.z = delta.z;
				float distance = (worldPosition.z * worldPosition.z + worldPosition.x * worldPosition.x) + worldPosition.y * worldPosition.y;
				worldPosition.y = 0.0f;  // 005d9a50 exact: target stores y=0 before the single sqrtf compare
				if (sqrtf(distance) < 2.0f)
				{
					if (setWalkMode)
						walkMode = DIRECTION_MOVE;

					result = G3D::Vector3::zero();
				}
				else
				{
					result = worldPosition.unit();
				}
			}
		}

		return result;
	}


}
