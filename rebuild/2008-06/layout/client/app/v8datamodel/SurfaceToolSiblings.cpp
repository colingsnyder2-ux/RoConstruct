// =============================================================================
// SurfaceToolSiblings.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/SurfaceToolSiblings.cpp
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

#include "tool/SurfaceTools.h"
#include "v8datamodel/Surface.h"
#include "v8datamodel/PartInstance.h"
#include "util/Sound.h"

namespace RBX
{
#define RBX_SURFACE_CURSOR(Class, Cursor) \
const std::string Class::getCursorName() const { return Cursor; } \
MouseCommand* Class::isSticky() const { return new Class(workspace); }

RBX_SURFACE_CURSOR(GlueTool, "GlueCursor")
void GlueTool::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->flat(); surface->setSurfaceType(GLUE); surface->getPartInstance()->join(); ServiceProvider::create<Soundscape::SoundService>(reinterpret_cast<Instance*>(workspace))->playSound(PING_SOUND); }
RBX_SURFACE_CURSOR(WeldTool, "WeldCursor")
void WeldTool::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->flat(); surface->setSurfaceType(WELD); surface->getPartInstance()->join(); ServiceProvider::create<Soundscape::SoundService>(reinterpret_cast<Instance*>(workspace))->playSound(PING_SOUND); }
RBX_SURFACE_CURSOR(StudsTool, "StudsCursor")
void StudsTool::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->flat(); surface->setSurfaceType(STUDS); surface->getPartInstance()->join(); ServiceProvider::create<Soundscape::SoundService>(reinterpret_cast<Instance*>(workspace))->playSound(PING_SOUND); }
RBX_SURFACE_CURSOR(InletTool, "InletCursor")
void InletTool::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->flat(); surface->setSurfaceType(INLET); surface->getPartInstance()->join(); ServiceProvider::create<Soundscape::SoundService>(reinterpret_cast<Instance*>(workspace))->playSound(PING_SOUND); }
RBX_SURFACE_CURSOR(HingeTool, "HingeCursor")
void HingeTool::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->setSurfaceType(ROTATE); surface->setSurfaceInput(Controller::NO_INPUT); surface->setParamA(0.0f); surface->setParamB(0.0f); surface->getPartInstance()->join(); }
#undef RBX_SURFACE_CURSOR

#define RBX_MOTOR_TOOL(Class, Input) \
const std::string Class::getCursorName() const { return "MotorCursor"; } \
MouseCommand* Class::isSticky() const { return NULL; } \
void Class::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->setSurfaceType(ROTATE_V); surface->setSurfaceInput(Input); surface->setParamA(-0.1f); surface->setParamB(0.1f); surface->getPartInstance()->join(); }
RBX_MOTOR_TOOL(RightMotorTool, Controller::RIGHT_TRACK_INPUT)
RBX_MOTOR_TOOL(LeftMotorTool, Controller::LEFT_TRACK_INPUT)
RBX_MOTOR_TOOL(OscillateMotorTool, Controller::SIN_INPUT)
#undef RBX_MOTOR_TOOL
}
