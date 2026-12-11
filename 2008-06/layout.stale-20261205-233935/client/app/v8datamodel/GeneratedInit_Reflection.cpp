// =============================================================================
// GeneratedInit_Reflection.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/GeneratedInit_Reflection.cpp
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

#include "v8datamodel/Workspace.h"
#include <limits>
#include "util/Name.h"
#include "reflection/reflection.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Stats.h"
#include "v8datamodel/ModelInstance.h"

using namespace RBX;

// INFERRED: 007f25e0 builds G3D Vector3::inf (three inlined G3D::inf() calls share one function-local static, guard 0096f020).
static inline const double& g3dInf() { static double i = std::numeric_limits<double>::infinity(); return i; }
// INFERRED: 007f2640 builds Vector3::nan the same way (guard 009735b0).
static inline const double& g3dNan() { static double n = std::numeric_limits<double>::quiet_NaN(); return n; }

struct InitVec3 {
    float x, y, z;
    InitVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

static InitVec3 g_vec3Inf((float)g3dInf(), (float)g3dInf(), (float)g3dInf());   // 007f25e0 -> 00973834
static InitVec3 g_vec3Nan((float)g3dNan(), (float)g3dNan(), (float)g3dNan());   // 007f2640 -> 00973828

namespace RBX
{
static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3), 1> desc_move(
    &ModelInstance::moveToPoint,
    "move",
    "location",
    Reflection::FunctionDescriptor::AnyCaller);
static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3), 1> desc_MoveTo(
    &ModelInstance::moveToPoint,
    "MoveTo",
    "location",
    Reflection::FunctionDescriptor::AnyCaller);

static Reflection::BoundFuncDesc<ChangeHistoryService, Reflection::Tuple(), 0> desc_getCanRedo(
    &ChangeHistoryService::getCanRedo,
    "GetCanRedo",
    Reflection::FunctionDescriptor::AnyCaller);

static Reflection::BoundFuncDesc<ModelInstance, void(), 0> desc_GetMass(
    &ModelInstance::getMass,
    "GetMass",
    Reflection::FunctionDescriptor::AnyCaller);

static const Name& name_Part = Name::declare("Part", 1000);
static const Name& name_CFrame = Name::declare("CFrame", 1001);
static const Name& name_Position = Name::declare("Position", 1002);

static Reflection::BoundFuncDesc<Stats::Item, std::string(), 0> desc_getValueString(
    &Stats::Item::getStringValue2,
    "GetValueString",
    Reflection::FunctionDescriptor::AnyCaller);
static Reflection::BoundFuncDesc<Stats::Item, double(), 0> desc_getValue(
    &Stats::Item::getValue,
    "GetValue",
    Reflection::FunctionDescriptor::AnyCaller);

static const Name& name_utterance = Name::declare("utterance", -1);
}
