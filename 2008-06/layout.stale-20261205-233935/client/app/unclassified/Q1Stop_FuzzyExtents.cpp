// =============================================================================
// Q1Stop_FuzzyExtents.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Q1Stop_FuzzyExtents.cpp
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

#pragma float_control(precise,off)
#include <util/Extents.h>
#include <G3D/CoordinateFrame.h>
struct Body{char pad[0x94];G3D::CoordinateFrame frame;void update();const G3D::CoordinateFrame& getFrame(){update();return frame;}};
struct Geometry{virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4();virtual G3D::Vector3 corner(const G3D::Matrix3&);};
struct Primitive{char pad[0x9c];Geometry*geometry;Body*body;RBX::Extents compute();};
RBX::Extents Primitive::compute(){RBX::Extents ext=RBX::Extents::fromCenterCorner(body->getFrame().translation,geometry->corner(body->getFrame().rotation));ext.expand(0.01f);return ext;}
