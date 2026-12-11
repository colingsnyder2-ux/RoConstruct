// =============================================================================
// Body__ControllerEnums.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8kernel/Body__ControllerEnums.cpp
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

#include "util/Controller.h"
#include "reflection/enumconverter.h"

namespace RBX
{
namespace Reflection
{

template <>
EnumDesc<Controller::InputType>::EnumDesc() : EnumDescriptor("InputType", typeid(Controller::InputType))
{
	addPair(Controller::NO_INPUT, "NoInput");
	addPair(Controller::LEFT_TRACK_INPUT, "LeftTread");
	addPair(Controller::RIGHT_TRACK_INPUT, "RightTread");
	addPair(Controller::RIGHT_LEFT_INPUT, "Steer");
	addPair(Controller::BACK_FORWARD_INPUT, "Throtle");
	addPair(Controller::UP_DOWN_INPUT, "UpDown");
	addPair(Controller::BUTTON_1_INPUT, "Action1");
	addPair(Controller::BUTTON_2_INPUT, "Action2");
	addPair(Controller::BUTTON_3_INPUT, "Action3");
	addPair(Controller::BUTTON_4_INPUT, "Action4");
	addPair(Controller::BUTTON_3_4_INPUT, "Action5");
	addPair(Controller::CONSTANT_INPUT, "Constant");
	addPair(Controller::SIN_INPUT, "Sin");
}

template <>
EnumDesc<Controller::ControllerType>::EnumDesc() : EnumDescriptor("ControllerType", typeid(Controller::ControllerType))
{
	addPair(Controller::PLAYER_CONTROLLER, "Player");
	addPair(Controller::PRIMARY_CONTROLLER, "KeyboardRight");
	addPair(Controller::SECONDARY_CONTROLLER, "KeyboardLeft");
	addPair(Controller::PAD_ONE_CONTROLLER, "Joypad1");
	addPair(Controller::PAD_TWO_CONTROLLER, "Joypad2");
	addPair(Controller::AI_CHASE_CONTROLLER, "Chase");
	addPair(Controller::AI_FLEE_CONTROLLER, "Flee");
	addPair(Controller::NO_CONTROLLER, "None");
}

}
}
