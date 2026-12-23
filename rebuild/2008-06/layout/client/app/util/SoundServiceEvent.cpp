// =============================================================================
// SoundServiceEvent.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/SoundServiceEvent.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "axis-vector-negation/G3D/Vector3.h"
#include "util/Sound.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/PVInstance.h"
#include <G3D/System.h>
#include <fmod.hpp>

namespace RBX
{
	namespace Soundscape
	{

		double gcIntervalSeconds = 5.0;

		void logFmodResult(FMOD_RESULT result);
		bool toFmodVector(const G3D::Vector3& value, FMOD_VECTOR& out);

		void SoundService::garbageCollectSounds()
		{
			if (G3D::System::getTick() < nextGarbageCollectTime)
				return;
			gcSounds(loadedSounds);
			gcSounds(loaded3DSounds);
			nextGarbageCollectTime = G3D::System::getTick() + gcIntervalSeconds;
		}

		void SoundService::onEvent(const RunService*, Heartbeat)
		{
			if (system)
			{
				if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
				{
					if (Camera* camera = workspace->getCamera())
					{
						G3D::CoordinateFrame cf = camera->getCameraCoordinateFrame();
						FMOD_VECTOR pos;
						if (toFmodVector(cf.translation, pos))
						{
							FMOD_VECTOR forward;
							if (toFmodVector(-cf.lookVector(), forward))
							{
								FMOD_VECTOR up;
								if (toFmodVector(cf.upVector(), up))
								{
									FMOD_VECTOR vel;
									vel.x = vel.y = vel.z = 0;
									if (PVInstance* pv = dynamic_cast<PVInstance*>(camera->getCameraSubjectInstance()))
									{
										if (PartInstance* part = pv->getPrimaryPart())
											toFmodVector(part->getLinearVelocity(), vel);
									}
									logFmodResult(system->set3DListenerAttributes(0, &pos, &vel, &forward, &up));
								}
							}
						}
					}
				}

				garbageCollectSounds();
				logFmodResult(system->update());
			}
		}

	}
}
