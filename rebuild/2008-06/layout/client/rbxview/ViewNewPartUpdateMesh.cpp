// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
//   2. The limb factory 004e54e0 is only an INFERRED free function in ViewNewBrickCacheRecovery2008.cpp
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
#include <winsock2.h>
#include "util/NativeContentProvider.h"
#include "ViewNew/PartChunk.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Clothing.h"
#include "humanoid/Humanoid2008.h"
#include "ViewNew/SphereMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/HeadMesh.h"
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/WedgeMesh.h"
#include "ViewNew/BrickMesh.h"
#include "ViewNew/FileMesh.h"
#include <cmath>

// Pending guard: define to compile the parked draft once blockers 1-5 above are resolved in their owning headers.
