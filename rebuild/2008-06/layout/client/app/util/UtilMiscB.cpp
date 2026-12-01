#include "util/Math.h"

namespace RBX {
G3D::Vector3 Math::closestPointOnRay(const G3D::Ray& pointOnRay, const G3D::Ray& otherRay) {
    G3D::Vector3 pa = pointOnRay.origin;
    G3D::Vector3 pPlane = otherRay.origin;
    G3D::Vector3 ua = pointOnRay.direction;
    G3D::Vector3 ub = otherRay.direction;
    G3D::Vector3 p = pPlane - pa;
    float uaub = ua.dot(ub);
    float q1 = ua.dot(p);
    float q2 = -ub.dot(p);
    float d = 1 - uaub * uaub;
    if (d > 1e-5) {
        float alpha = (q1 + uaub * q2) / d;
        return pa + alpha * ua;
    }
    return pa;
}
}

#undef _RELEASEASSERT
// 2008-06 native RBX::Math::radWrap (inactive). Flags copied from AppUnit5DC_2008Math.cpp (the util/Math.cpp rows).
// Identity: registry ?radWrap@Math@RBX@@SAMM@Z 005cbec0 (identity-closure); its row sits between the ControllerService
// rows (005cbe70) and Camera::askSetParent 005cbf20, away from the other Math rows 005dd780..005df47f; callers include
// Math::rotationToByte 005ded68 and the Humanoid/Camera bodies. Declaration: util/Math.h (static float radWrap(float)).
#include <cmath>

namespace RBX
{
	// 005cbec0: -pi [0083a318] / pi [0081e378] range test, then floor((rad + pi) * (1 / twoPi) [0083a314]) rounded by
	// fistp (Math::iRound) and rad - n * twoPi [0082b3b4]. Donor body: util/Math.cpp.
	float Math::radWrap(float rad)
	{
		if (rad >= -pi() && rad < pi())
			return rad;

		float rot = 1 / twoPi();
		float f = floor((rad + pi()) * rot);
		return rad - Math::iRound(f) * twoPi();
	}
}

namespace RBX {
const G3D::Matrix3 Math::matrixTiltQuadrant(int quadrant)
{
    switch (quadrant) {
    case 0: return G3D::Matrix3(1, 0, 0, 0, 0, -1, 0, 1, 0);
    case 1: return matrixTiltZ();
    case 2: return G3D::Matrix3(1, 0, 0, 0, 0, 1, 0, -1, 0);
    case 3: return matrixTiltNegativeZ();
    default: return G3D::Matrix3::identity();
    }
}
}

#include "util/Name.h"

static inline bool isNullName(const RBX::Name* name)
{
    return !name || name == &RBX::Name::getNullName();
}

int RBX::Name::compare(Name& first, Name& second)
{
    if (isNullName(&first)) return isNullName(&second) ? 0 : -1;
    if (isNullName(&second)) return isNullName(&first) ? 0 : 1;
    if (&first == &second) return 0;
    return first.toString().compare(second.toString());
}

// 2008-06 RunService::stop (00554460, 16 B, inactive): joins the run thread (boost::thread::join 005a6850) when RunService::runThread (+0x27c) is set.
#include "util/RunStateOwner.h"
#include <boost/thread/thread.hpp>

namespace RBX
{
    void RunService::stop()
    {
        if (runThread)
            runThread->join();
    }
}

#include "util/Sound.h"
#include <G3D/System.h>
#include <fmod.hpp>
#include <stdlib.h>

namespace RBX {
namespace Soundscape {

void logFmodResult(FMOD_RESULT result);   // 005b87a0 (non-throwing check)

void SoundService::updateAmbientReverb()
		{
			if (system)
			{
				switch (ambientReverb)
				{
				case NoReverb:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_OFF;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case GenericReverb:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_GENERIC;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case PaddedCell:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_PADDEDCELL;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Room:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_PADDEDCELL;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Bathroom:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_BATHROOM;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case LivingRoom:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_LIVINGROOM;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case StoneRoom:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_STONEROOM;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Auditorium:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_AUDITORIUM;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case ConcertHall:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_CONCERTHALL;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Cave:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_CAVE;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Arena:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_ARENA;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Hangar:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_HANGAR;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case CarpettedHallway:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_CARPETTEDHALLWAY;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Hallway:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_HALLWAY;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case StoneCorridor:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_STONECORRIDOR;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Alley:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_ALLEY;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Forest:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_FOREST;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case City:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_CITY;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Mountains:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_MOUNTAINS;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Quarry:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_QUARRY;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Plain:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_PLAIN;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case ParkingLot:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_PARKINGLOT;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case SewerPipe:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_SEWERPIPE;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case UnderWater:
				{
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_UNDERWATER;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				}
			}
		}


}
}
