// =============================================================================
// V4_0066eb90.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/V4_0066eb90.cpp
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

#pragma float_control(precise,off,push)
namespace G3D{struct Vector3{float x,y,z;Vector3(){} Vector3(float a,float b,float c):x(a),y(b),z(c){}};}
#include <algorithm>
struct Cofm{float mass();};struct SimBody{void accumulateForce(const G3D::Vector3&,const G3D::Vector3&);};struct Link{char prefix[0x2c];SimBody*sim;};
struct Body{char prefix[0x10];Link*link;char gap[0x14];Cofm*cofm;char gap2[0x60];float mass;float getMass(){return cofm?cofm->mass():mass;}};
struct Primitive{char prefix[0xa0];Body*body;};struct Human{Body* torso();};
G3D::Vector3 scaleBy20(const G3D::Vector3&);
struct GettingUp{char prefix[0x2c];G3D::Vector3 position;Human*human();Primitive*floor();void update(float);};
void GettingUp::update(float dt){Body*torso=human()->torso();if(!torso)return;Primitive*part=floor();if(!part)return;float firstMass=torso->getMass();float secondMass=part->body->getMass();float mass=std::min(firstMass,secondMass);static G3D::Vector3 gravity(0,-9.81f,0);G3D::Vector3 force;force.x=0;float scaled=scaleBy20(gravity).y;SimBody*sim=part->body->link->sim;force.y=scaled*mass*dt*.5f;force.z=0;if(sim)sim->accumulateForce(force,position);}
