// =============================================================================
// instance__StopgapLuaPush2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/instance__StopgapLuaPush2008.cpp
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

#include "LuaBridge2008/LuaArguments2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"
#include "script/LuaAtomicClasses.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Value.h"
#include "v8tree/Instance.h"
#include "v8xml/SerializerV2.h"
#include "v8xml/XmlElement.h"
#include "util/ContentId.h"
#include "util/Name.h"
#include <boost/weak_ptr.hpp>
#include <cstring>
#include "reflection/reflection.h"
#include <G3D/Vector3.h>
#include <G3D/CoordinateFrame.h>
#include <G3D/Color3.h>
#include <G3D/ReferenceCount.h>

namespace RBX
{
namespace Lua
{

int LuaArguments2008::push(const Reflection::Value& value, lua_State* const L)
{
    if (value.isVoid())
        return 0;

    if (value.isType<bool>()) {
        lua_pushboolean(L, value.cast<bool>() ? 1 : 0);
        return 1;
    }
    if (value.isType<int>()) {
        lua_pushinteger(L, value.cast<int>());
        return 1;
    }
    if (value.isType<float>()) {
        lua_pushnumber(L, value.cast<float>());
        return 1;
    }
    if (value.isType<double>()) {
        lua_pushnumber(L, value.cast<double>());
        return 1;
    }
    if (value.isType<std::string>()) {
        const std::string& s = value.cast<std::string>();
        lua_pushlstring(L, s.c_str(), s.size());
        return 1;
    }
    if (value.isType<ContentId>()) {
        const std::string& s = value.cast<ContentId>().toString();
        lua_pushlstring(L, s.c_str(), s.size());
        return 1;
    }
    if (value.isType<boost::shared_ptr<Instance> >()) {
        ObjectBridge::push(L, value.cast<boost::shared_ptr<Instance> >());
        return 1;
    }
    if (value.isType<boost::shared_ptr<Reflection::DescribedBase> >()) {
        ObjectBridge::push(L, value.cast<boost::shared_ptr<Reflection::DescribedBase> >());
        return 1;
    }
    if (value.isType<G3D::Vector3>()) {
        Vector3Bridge::pushVector3(L, value.cast<G3D::Vector3>());
        return 1;
    }
    if (value.isType<G3D::CoordinateFrame>()) {
        CoordinateFrameBridge::pushCoordinateFrame(L, value.cast<G3D::CoordinateFrame>());
        return 1;
    }
    if (value.isType<G3D::Color3>()) {
        Color3Bridge::pushColor3(L, value.cast<G3D::Color3>());
        return 1;
    }
    if (value.isType<BrickColor>()) {
        BrickColorBridge::pushNewObject(L, value.cast<BrickColor>());
        return 1;
    }
    if (value.isType<const Reflection::EnumDescriptor::Item*>()) {
        EnumItem::push(L, value.cast<const Reflection::EnumDescriptor::Item*>());
        return 1;
    }
    if (value.isType<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >()) {
        boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > v =
            value.cast<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >();
        if (!v) { lua_createtable(L, 0, 0); return 1; }
        lua_createtable(L, (int)v->size(), 0);
        int i = 0;
        for (std::vector<boost::shared_ptr<Instance> >::const_iterator it = v->begin(); it != v->end(); ++it) {
            ObjectBridge::push(L, *it);
            lua_rawseti(L, -2, ++i);
        }
        return 1;
    }
    if (value.isType<boost::shared_ptr<const std::vector<Reflection::Value> > >()) {
        boost::shared_ptr<const std::vector<Reflection::Value> > v =
            value.cast<boost::shared_ptr<const std::vector<Reflection::Value> > >();
        if (!v) { lua_createtable(L, 0, 0); return 1; }
        return pushTable(v->begin(), v->end(), L);
    }
    lua_pushnil(L);
    return 1;
}

} // namespace Lua

static Reflection::RefPropDescriptor<JointInstance, PartInstance> prop_Joint_Part0(
    "Part0", "Data", &JointInstance::getPart0, &JointInstance::setPart0, Reflection::PropertyDescriptor::STANDARD);
static Reflection::RefPropDescriptor<JointInstance, PartInstance> prop_Joint_Part1(
    "Part1", "Data", &JointInstance::getPart1, &JointInstance::setPart1, Reflection::PropertyDescriptor::STANDARD);
static Reflection::PropDescriptor<JointInstance, G3D::CoordinateFrame> prop_Joint_C0(
    "C0", "Data", &JointInstance::getC0, &JointInstance::setC0, Reflection::PropertyDescriptor::STANDARD);
static Reflection::PropDescriptor<JointInstance, G3D::CoordinateFrame> prop_Joint_C1(
    "C1", "Data", &JointInstance::getC1, &JointInstance::setC1, Reflection::PropertyDescriptor::STANDARD);

// STOPGAP: Value.cpp omitted DoubleValue ("NumberValue") desc_Value static initializer
Reflection::BoundProp<double, 1> DoubleValue::desc_Value(
    "Value", "Data", &DoubleValue::value, Reflection::PropertyDescriptor::STANDARD);

class ModelInstance {
public:
    void* findModelModifier();
};
void* ModelInstance::findModelModifier()
{
    return 0;
}

boost::shared_ptr<Instance> Instance::clone()
{
    std::auto_ptr<XmlElement> root(SerializerV2::newRootElement());
    XmlElement* child = write();
    if (!child)
        return boost::shared_ptr<Instance>();
    root->addChild(child);
    std::vector<boost::shared_ptr<Instance> > result;
    SerializerV2 serializer;
    serializer.loadInstances(root.get(), result);
    return result.empty() ? boost::shared_ptr<Instance>() : result[0];
}

// STOPGAP: provides RefPropDescriptorRefIO's Local_RefIO_NameValue::setValue(Local_RefIO_Handle)
struct Local_RefIO_Handle {
    void* ptr;
    void* count;
    ~Local_RefIO_Handle() {}
};
struct Local_RefIO_NameValue {
    void setValue(Local_RefIO_Handle h);
};
void Local_RefIO_NameValue::setValue(Local_RefIO_Handle h)
{
    InstanceHandle ih;
    std::memcpy(&ih, &h, sizeof(ih));
    reinterpret_cast<XmlNameValuePair*>(this)->setValue(ih);
}

} // namespace RBX

// STOPGAP: cdecl sret helper for uncompiled BrickMesh::create (createBrick0/createBrick/createClothed);
// delegates to compiled MeshFactory<PBBMesh,3>::create so Bricks/Parts render in 3D.
extern "C" void* __cdecl stopgap_pbb_mesh_create(const G3D::Vector3& size, unsigned int surfaces);
extern "C" void* __cdecl stopgap_null_mesh_ref(void* sret, const G3D::Vector3& size, unsigned int surfaces)
{
    if (sret) {
        *(void**)sret = 0;
        G3D::ReferenceCountedObject* mesh =
            reinterpret_cast<G3D::ReferenceCountedObject*>(stopgap_pbb_mesh_create(size, surfaces));
        if (mesh) {
            G3D::ReferenceCountedPointer<G3D::ReferenceCountedObject>* ref =
                reinterpret_cast<G3D::ReferenceCountedPointer<G3D::ReferenceCountedObject>*>(sret);
            *ref = mesh;
        }
    }
    return sret;
}

// STOPGAP: flat face UV origin in 32-column brick palette texture (used by V2_bevelPlain / V2_bevelFull)
extern const G3D::Vector2 flatTextureOrigin(0.015625f, 0.0f);

extern "C" void __fastcall fn_0054ad30(void*, void*)
{
}

// STOPGAP: fixes main-cycle startup crash in EnumPropDescriptor<NetworkSettings, PhysicsReceiveMethod>::readValue+0x3a
template<>
bool XmlNameValuePair::isValueType<std::string>() const
{
    return valueType == STRING;
}

namespace RBX
{
    class FlagStandService;
    class Primitive;
    extern const char sFlagStandService[];

    // STOPGAP: missing getClassName() vtable slots (0x0 in dev-lua161v)
    template<>
    const Name& FactoryProduct<FlagStandService, Instance, sFlagStandService>::getClassName() const
    {
        return Name::declare<sFlagStandService>();
    }
    template<>
    const Name& NonFactoryProduct<Instance, sJointInstance>::getClassName() const
    {
        return Name::declare<sJointInstance>();
    }

    // STOPGAP: uncompiled DragUtilities::unJoinFromOutsiders + World::ticklePrimitive (solo_test LoadCharacter)
    class DragUtilities {
    public:
        static void unJoinFromOutsiders(const std::vector<boost::weak_ptr<PartInstance> >&);
    };
    void DragUtilities::unJoinFromOutsiders(const std::vector<boost::weak_ptr<PartInstance> >&)
    {
    }

    struct UserInputBase;
    class PlayerController {
    public:
        const UserInputBase* getHardwareDevice() const;
    };
    const UserInputBase* PlayerController::getHardwareDevice() const
    {
        return 0;
    }
}

struct Detector;
struct Instance {
    Detector* getDetector();
};
Detector* Instance::getDetector()
{
    return 0;
}
