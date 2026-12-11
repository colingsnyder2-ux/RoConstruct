// =============================================================================
// Vector3__SlingshotToolLaunch.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__SlingshotToolLaunch.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ShootTools.h"
#include "util/Units.h"
#include "v8kernel/Constants.h"
#include <math.h>
namespace RBX
{
float __cdecl ballisticAngle(float,float,float,float);
PV SlingshotTool::launch(const UIEvent& event,const G3D::CoordinateFrame& frame) {
 float unused1=0,unused2=0;
 G3D::Vector3 hit;
 PartInstance* part=getPart(event,0,hit);
 G3D::Vector3 direction=part?(hit-frame.translation).direction():frame.lookVector();
 G3D::Vector3 position=frame.translation+direction*3.0f;
 if(!part){
  G3D::CoordinateFrame launchFrame(position);
  return PV(launchFrame,Velocity(direction*85.0f,G3D::Vector3::zero()));
 } else {
  G3D::Vector3 delta=hit;delta-=position;
  float height=delta.y;delta.y=0;
  float distance=delta.unitize(0.000001f);
  float angle=ballisticAngle(85.0f,distance,height,Units::kmsAccelerationToRbx(Constants::getKmsGravity()).y);
  delta.y=sinf(angle);
  float c=cosf(angle);
  delta.x*=c;delta.z*=c;
  G3D::CoordinateFrame launchFrame(position);
  return PV(launchFrame,Velocity(delta*85.0f,G3D::Vector3::zero()));
 }
}
int SlingshotTool::getShootSound() { return 6; }
}
