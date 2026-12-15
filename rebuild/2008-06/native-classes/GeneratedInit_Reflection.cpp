// STOPGAP: namespace-scope static initializers (family 1) so .CRT$XCU carries the original reflection/Name registrations, not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// Defined in ascending original address order (007f25e0 .. 007f8f70). Not emitted (blocked): 007f1c20 (ConnectionFailed signal),
// 007f3eb0/007f3ef0/007f4530 (ModelInstance move/MoveTo/GetMass: members not declared in ModelInstance.h), 007f8830 (Data/Value
// via 00637880), 007f5c30/007f5c40 (jmp thunks to 005c8aa0/005c8b00).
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

namespace RBX {
// 007f3eb0 / 007f3ef0: ModelInstance 'move' / 'MoveTo' (target 00608960 = PVInstance::moveToPoint(Vector3), N=1 from mangled $00), arg 'location'
static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3), 1> desc_move(&ModelInstance::moveToPoint, "move", "location", Reflection::FunctionDescriptor::AnyCaller);
static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3), 1> desc_MoveTo(&ModelInstance::moveToPoint, "MoveTo", "location", Reflection::FunctionDescriptor::AnyCaller);

// 007f40e0: BoundFuncDesc N=0, "GetCanRedo", result Tuple (00589ed0)
static Reflection::BoundFuncDesc<ChangeHistoryService, Reflection::Tuple(), 0> desc_getCanRedo(&ChangeHistoryService::getCanRedo, "GetCanRedo", Reflection::FunctionDescriptor::AnyCaller);

// 007f4530: ModelInstance 'GetMass' (target 00598cc0), mangled signature void()
static Reflection::BoundFuncDesc<ModelInstance, void(), 0> desc_GetMass(&ModelInstance::getMass, "GetMass", Reflection::FunctionDescriptor::AnyCaller);

// 007f42d0 / 007f42f0 / 007f4310 / 007f8f70: Name::declare registrations (dictionary indices from the push operands)
static const Name& name_Part = Name::declare("Part", 1000);
static const Name& name_CFrame = Name::declare("CFrame", 1001);
static const Name& name_Position = Name::declare("Position", 1002);

// 007f5c50 / 007f5c80: Stats::Item GetValueString (005c8e70) and GetValue (005c8e50)
static Reflection::BoundFuncDesc<Stats::Item, std::string(), 0> desc_getValueString(&Stats::Item::getStringValue2, "GetValueString", Reflection::FunctionDescriptor::AnyCaller);
static Reflection::BoundFuncDesc<Stats::Item, double(), 0> desc_getValue(&Stats::Item::getValue, "GetValue", Reflection::FunctionDescriptor::AnyCaller);

// 007f8f70: declare("utterance", -1), result discarded
static const Name& name_utterance = Name::declare("utterance", -1);
}
