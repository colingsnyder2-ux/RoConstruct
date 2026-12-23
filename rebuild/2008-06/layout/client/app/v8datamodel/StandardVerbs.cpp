// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// =============================================================================
// Commands__StandardVerbs.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/StandardVerbs.cpp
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

#include "StandardVerbs.h"

RBX::StandardVerbs::StandardVerbs(DataModel* dm)
    : playDelete(dm), deleteSelection(dm), selectAll(dm), group(dm), ungroup(dm), weld(dm), snap(dm), duplicate(dm), attach(dm), track(dm), follow(dm), watch(dm), anchor(dm), translucent(dm), canCollide(dm), canNotSelect(dm), allCanSelect(dm), moveUpPlate(dm), moveUpBrick(dm), moveDown(dm), rotate(dm), tilt(dm), primaryController(dm), secondaryController(dm), clearStarterpack(dm), clearBackpack(dm), run(dm), stop(dm), reset(dm), firstPerson(dm), stats(dm), forceAssertion(dm), engineStats(dm), join(dm), toolArrow(dm), toolResize(dm), toolAxisMove(dm), toolFlat(dm), toolGlue(dm), toolWeld(dm), toolStuds(dm), toolInlet(dm), toolHinge(dm), toolRightMotor(dm), toolLeftMotor(dm), toolOscillateMotor(dm), toolModelSetFront(dm), toolModelSetPrimaryPart(dm), toolAnchor(dm), toolLock(dm), toolFill(dm), toolDropper(dm), toolNull(dm), toolGame(dm), toolGrab(dm), toolClone(dm), toolHammer(dm), toolSlingshot(dm), toolRocket(dm), toolLaser(dm) {}
