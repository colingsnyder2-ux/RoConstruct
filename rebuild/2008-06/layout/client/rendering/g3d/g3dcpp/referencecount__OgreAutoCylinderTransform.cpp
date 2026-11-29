// =============================================================================
// referencecount__OgreAutoCylinderTransform.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/referencecount__OgreAutoCylinderTransform.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#undef OGRE_NONCLIENT_BUILD
#include "OgreAuto/CylinderTransform2008.h"
#include <OgreVector2.h>
#include <OgreVector3.h>
#include "G3D/Vector2.h"
#include "G3D/Vector2int16.h"
#include "G3D/Vector3.h"
#include <stddef.h>
#include <cmath>

void CylinderTransform::operator()(G3D::Vector3& vertex,G3D::Vector3& normal,G3D::Vector2& tex,const G3D::Vector3& radius,const G3D::Vector2int16& index)const{
 float angleX=vertex.x/radius.x*0.7853981852531433f;
 float angleY=float(index.y-steps+1)*1.5707963705062866f/float(steps-1);
 vertex.x=(radius.x-(1-cosf(angleY))*bevel)*sinf(angleX);
 if(index.y>=steps)vertex.y=radius.y-(1-sinf(angleY))*bevel;
 else vertex.y=(sinf(angleY)+1)*bevel-radius.y;
 vertex.z=(radius.z-(1-cosf(angleY))*bevel)*cosf(angleX);
 normal.x=cosf(angleY)*sinf(angleX);
 normal.y=sinf(angleY);
 normal.z=cosf(angleY)*cosf(angleX);
 float arc=1.5707963705062866f*bevel;float factor=arc/(radius.y+arc-bevel);
 if(index.y>=steps)tex.y*=factor;
 else tex.y=2*radius.y-(1-(tex.y-radius.y)/radius.y)*radius.y*factor;
}
