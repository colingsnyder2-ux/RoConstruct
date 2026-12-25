// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "LuaBridge2008/LuaBridge2008.h"
#include "G3D/Quat.h"
#include "v8tree/Service.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "LuaBridge2008/LuaSignalBridge2008.h"
#include "LuaBridge2008/LuaArguments2008.h"
#include "util/Sound.h"
#include "v8datamodel/DataModel.h"
#include "gui/Gui.h"
#include <boost/thread/tss.hpp>
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "script/Script.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"

using namespace RBX;
using namespace RBX::Lua;

// 0095b1cc
const char* RBX::Lua::emptyString2008 = "";

// 0061c790: lua_tostring, or "" for a non-string (called by ScriptContext 005aec88 / 005afb7f / 005b02ff).
const char* RBX::Lua::tostringOrEmpty(lua_State* L, int index)
{
	const char* s = lua_tostring(L, index);
	if (!s)
		return emptyString2008;
	return s;
}

// 0061c7b0: lua_tostring that throws "String expected" (called by ObjectBridge::newInstance 0061bb91, the property
// assignment 0061b190 and ScriptContext 005ade74).
const char* RBX::Lua::tostringChecked(lua_State* L, int index)
{
	const char* s = lua_tostring(L, index);
	if (!s)
		throw std::runtime_error("String expected");
	return s;
}

// 0061c830
float RBX::Lua::tonumberClamped(lua_State* L, int index)
{
	double value = lua_tonumber(L, index);
	if (value == std::numeric_limits<double>::infinity())
		return std::numeric_limits<float>::infinity();
	if (value == -std::numeric_limits<double>::infinity())
		return -std::numeric_limits<float>::infinity();
	if (!(value < 0.0) && !(value >= 0.0))
		return value;
	if (value > FLT_MAX)
		return FLT_MAX;
	if (value < -FLT_MAX)
		return -FLT_MAX;
	return value;
}

const luaL_Reg Color3Bridge::classLibrary[] = {{"new", Color3Bridge::newColor3}, {NULL, NULL}};

int Color3Bridge::newColor3(lua_State* L)
{
	float color[3];
	int nargs = std::min(3, lua_gettop(L));

	for (int i = 0; i < nargs; i++)
		color[i] = tonumberClamped(L, i + 1);

	for (int i = nargs; i < 3; i++)
		color[i] = 0;

	pushColor3(L, color);
	return 1;
}

template<>
int Color3Bridge::on_index(const G3D::Color3& object, const char* name, lua_State* L)
{
	if (strcmp(name, "r") == 0)
	{
		lua_pushnumber(L, object.r);
		return 1;
	}

	if (strcmp(name, "g") == 0)
	{
		lua_pushnumber(L, object.g);
		return 1;
	}

	if (strcmp(name, "b") == 0)
	{
		lua_pushnumber(L, object.b);
		return 1;
	}

	throw std::runtime_error(G3D::format("%s is not a valid member", name));
}

const luaL_Reg Vector3Bridge::classLibrary[] = {{"new", Vector3Bridge::newVector3}, {NULL, NULL}};

int Vector3Bridge::on_add(lua_State* L)
{
	G3D::Vector3& a = getObject(L, 1);
	G3D::Vector3& b = getObject(L, 2);
	pushVector3(L, a + b);
	return 1;
}

int Vector3Bridge::on_sub(lua_State* L)
{
	G3D::Vector3& a = getObject(L, 1);
	G3D::Vector3& b = getObject(L, 2);
	pushVector3(L, a - b);
	return 1;
}

int Vector3Bridge::on_mul(lua_State* L)
{
	G3D::Vector3 a;
	if (getValue(L, 1, a))
	{
		G3D::Vector3 b;
		if (getValue(L, 2, b))
		{
			pushVector3(L, a * b);
			return 1;
		}
		else
		{
			float x = tonumberClamped(L, 2);
			pushVector3(L, a * x);
			return 1;
		}
	}
	else
	{
		a = getObject(L, 2);
		float x = tonumberClamped(L, 1);
		pushVector3(L, a * x);
		return 1;
	}
}

int Vector3Bridge::on_div(lua_State* L)
{
	G3D::Vector3 a;
	if (getValue(L, 1, a))
	{
		G3D::Vector3 b;
		if (getValue(L, 2, b))
		{
			pushVector3(L, a / b);
			return 1;
		}
		else
		{
			float x = tonumberClamped(L, 2);
			pushVector3(L, a / x);
			return 1;
		}
	}
	else
	{
		a = getObject(L, 2);
		float x = tonumberClamped(L, 1);
		G3D::Vector3 xVec(x, x, x);
		pushVector3(L, xVec / a);
		return 1;
	}
}

int Vector3Bridge::on_unm(lua_State* L)
{
	G3D::Vector3& vec = getObject(L, 1);
	pushVector3(L, -vec);
	return 1;
}

int Vector3Bridge::newVector3(lua_State* L)
{
	float vector[3];
	int nargs = std::min(3, lua_gettop(L));

	for (int i = 0; i < nargs; i++)
		vector[i] = tonumberClamped(L, i + 1);

	for (int i = nargs; i < 3; i++)
		vector[i] = 0;

	pushVector3(L, vector);
	return 1;
}

static int lerp(lua_State* L)
{
	G3D::Vector3& a = Vector3Bridge::getObject(L, 1);
	G3D::Vector3& b = Vector3Bridge::getObject(L, 2);
	float c = tonumberClamped(L, 3);

	G3D::Vector3 result = (b - a) * c + a;

	Vector3Bridge::pushNewObject(L, result);
	return 1;
}

template<>
int Vector3Bridge::on_index(const G3D::Vector3& object, const char* name, lua_State* L)
{
	if (strcmp(name, "x") == 0)
	{
		lua_pushnumber(L, object.x);
		return 1;
	}

	if (strcmp(name, "y") == 0)
	{
		lua_pushnumber(L, object.y);
		return 1;
	}

	if (strcmp(name, "z") == 0)
	{
		lua_pushnumber(L, object.z);
		return 1;
	}

	if (strcmp(name, "unit") == 0)
	{
		Vector3Bridge::pushNewObject(L, object.unit());
		return 1;
	}

	if (strcmp(name, "magnitude") == 0)
	{
		lua_pushnumber(L, object.magnitude());
		return 1;
	}

	if (strcmp(name, "lerp") == 0)
	{
		lua_pushcfunction(L, lerp);
		return 1;
	}

	throw std::runtime_error(G3D::format("%s is not a valid member", name));
}

static int pushRed(lua_State* L)
{
	BrickColorBridge::pushNewObject(L, BrickColor::legoRed());
	return 1;
}

static int pushWhite(lua_State* L)
{
	BrickColorBridge::pushNewObject(L, BrickColor::legoWhite());
	return 1;
}

static int pushGray(lua_State* L)
{
	BrickColorBridge::pushNewObject(L, BrickColor::legoGray());
	return 1;
}

static int pushDarkGray(lua_State* L)
{
	BrickColorBridge::pushNewObject(L, BrickColor::legoDarkGray());
	return 1;
}

static int pushBlack(lua_State* L)
{
	BrickColorBridge::pushNewObject(L, BrickColor::legoBlack());
	return 1;
}

static int pushYellow(lua_State* L)
{
	BrickColorBridge::pushNewObject(L, BrickColor::legoYellow());
	return 1;
}

static int pushGreen(lua_State* L)
{
	BrickColorBridge::pushNewObject(L, BrickColor::legoGreen());
	return 1;
}

static int pushBlue(lua_State* L)
{
	BrickColorBridge::pushNewObject(L, BrickColor::legoBlue());
	return 1;
}

const luaL_Reg BrickColorBridge::classLibrary[] = {{"new", BrickColorBridge::newBrickColor},
    {"random", BrickColorBridge::randomBrickColor}, {"New", BrickColorBridge::newBrickColor},
    {"Random", BrickColorBridge::randomBrickColor}, {"White", pushWhite}, {"Gray", pushGray},
    {"DarkGray", pushDarkGray}, {"Black", pushBlack}, {"Red", pushRed}, {"Yellow", pushYellow}, {"Green", pushGreen},
    {"Blue", pushBlue}, {NULL, NULL}};

int BrickColorBridge::newBrickColor(lua_State* L)
{
	int nargs = std::min(4, lua_gettop(L));

	if (nargs == 0)
	{
		pushNewObject(L, BrickColor::defaultColor());
		// bug! there's no return here lol
	}

	if (nargs == 1)
	{
		if (lua_isnumber(L, 1))
		{
			int num = lua_tointeger(L, 1);
			pushNewObject(L, BrickColor(num));
			return 1;
		}
		else if (lua_isstring(L, 1))
		{
			const char* name = lua_tostring(L, 1);
			pushNewObject(L, BrickColor::parse(name));
			return 1;
		}
		else
		{
			G3D::Color3& color3 = Color3Bridge::getObject(L, 1);
			pushNewObject(L, BrickColor::closest(color3));
			return 1;
		}
	}

	G3D::Color4 color(0, 0, 0);

	for (int i = 0; i < nargs; i++)
		color[i] = tonumberClamped(L, i + 1);

	pushNewObject(L, BrickColor::closest(color));
	return 1;
}

int BrickColorBridge::randomBrickColor(lua_State* L)
{
	pushNewObject(L, BrickColor::random().number);
	return 1;
}

template<>
int BrickColorBridge::on_index(const BrickColor& object, const char* name, lua_State* L)
{
	if (strcmp(name, "number") == 0)
	{
		lua_pushinteger(L, object.number);
		return 1;
	}

	if (strcmp(name, "Number") == 0)
	{
		lua_pushinteger(L, object.number);
		return 1;
	}

	if (strcmp(name, "Color") == 0)
	{
		Color3Bridge::pushColor3(L, object.color3());
		return 1;
	}

	if (strcmp(name, "r") == 0)
	{
		lua_pushnumber(L, object.color3().r);
		return 1;
	}

	if (strcmp(name, "g") == 0)
	{
		lua_pushnumber(L, object.color3().g);
		return 1;
	}

	if (strcmp(name, "b") == 0)
	{
		lua_pushnumber(L, object.color3().b);
		return 1;
	}

	if (strcmp(name, "name") == 0)
	{
		lua_pushstring(L, object.name().c_str());
		return 1;
	}

	if (strcmp(name, "Name") == 0)
	{
		lua_pushstring(L, object.name().c_str());
		return 1;
	}

	throw std::runtime_error(G3D::format("%s is not a valid member", name));
}

const luaL_Reg CoordinateFrameBridge::classLibrary[] = {{"new", CoordinateFrameBridge::newCoordinateFrame},
    {"fromEulerAnglesXYZ", CoordinateFrameBridge::fromEulerAnglesXYZ},
    {"fromAxisAngle", CoordinateFrameBridge::fromAxisAngle}, {NULL, NULL}};

int CoordinateFrameBridge::newCoordinateFrame(lua_State* L)
{
	G3D::CoordinateFrame cf;

	int nargs = lua_gettop(L);

	switch (nargs)
	{
	case 0:
		break;

	case 1:
		cf.translation = Vector3Bridge::getObject(L, 1);
		break;

	case 2:
		cf.translation = Vector3Bridge::getObject(L, 1);
		cf.lookAt(Vector3Bridge::getObject(L, 2));
		break;

	case 3:
		for (int i = 0; i < 3; i++)
			cf.translation[i] = tonumberClamped(L, i + 1);
		break;

	case 7: // the switch byte table at 0061dbe0 maps 7 (not 4) to the quaternion case
	{
		for (int i = 0; i < 3; i++)
			cf.translation[i] = tonumberClamped(L, i + 1);

		G3D::Quat q;
		q.x = tonumberClamped(L, 4);
		q.y = tonumberClamped(L, 5);
		q.z = tonumberClamped(L, 6);
		q.w = tonumberClamped(L, 7);

		cf.rotation = q;
		break;
	}

	case 12: {
		for (int i = 0; i < 3; i++)
			cf.translation[i] = tonumberClamped(L, i + 1);

		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 3; j++)
				cf.rotation[i][j] = tonumberClamped(L, 4 + i * 3 + j);
		}

		break;
	}

	default:
		throw std::runtime_error(G3D::format("Invalid number of arguments: %d", nargs));
	}

	pushNewObject(L, cf);
	return 1;
}

int CoordinateFrameBridge::on_add(lua_State* L)
{
	G3D::CoordinateFrame& a = getObject(L, 1);
	G3D::Vector3& b = Vector3Bridge::getObject(L, 2);
	pushCoordinateFrame(L, a + b);
	return 1;
}

int CoordinateFrameBridge::on_sub(lua_State* L)
{
	G3D::CoordinateFrame& a = getObject(L, 1);
	G3D::Vector3& b = Vector3Bridge::getObject(L, 2);
	pushCoordinateFrame(L, a - b);
	return 1;
}

int CoordinateFrameBridge::on_mul(lua_State* L)
{
	G3D::CoordinateFrame& a = getObject(L, 1);
	G3D::CoordinateFrame b;

	if (getValue(L, 2, b))
	{
		pushCoordinateFrame(L, a * b);
		return 1;
	}
	else
	{
		G3D::Vector4 v(Vector3Bridge::getObject(L, 2), 1.0f);
		Vector3Bridge::pushVector3(L, a.toWorldSpace(v).xyz());
		return 1;
	}
}

int CoordinateFrameBridge::on_inverse(lua_State* L)
{
	G3D::CoordinateFrame& cf = getObject(L, 1);
	pushCoordinateFrame(L, cf.inverse());
	return 1;
}

int CoordinateFrameBridge::on_toWorldSpace(lua_State* L)
{
	G3D::CoordinateFrame& a = getObject(L, 1);
	int count = lua_gettop(L) - 1;

	if (count == 0)
	{
		pushCoordinateFrame(L, a);
		return 1;
	}

	for (int i = 0; i < count; i++)
	{
		G3D::CoordinateFrame& b = getObject(L, 2 + i);
		pushCoordinateFrame(L, a * b);
	}

	return count;
}

int CoordinateFrameBridge::on_toObjectSpace(lua_State* L)
{
	G3D::CoordinateFrame& a = getObject(L, 1);
	int count = lua_gettop(L) - 1;

	if (count == 0)
	{
		pushCoordinateFrame(L, a.inverse());
		return 1;
	}

	for (int i = 0; i < count; i++)
	{
		G3D::CoordinateFrame& b = getObject(L, 2 + i);
		pushCoordinateFrame(L, a.toObjectSpace(b));
	}

	return count;
}

int CoordinateFrameBridge::on_pointToWorldSpace(lua_State* L)
{
	G3D::CoordinateFrame& a = getObject(L, 1);
	int count = lua_gettop(L) - 1;

	if (count == 0)
	{
		Vector3Bridge::pushVector3(L, a.pointToWorldSpace(G3D::Vector3::zero()));
		return 1;
	}

	for (int i = 0; i < count; i++)
	{
		G3D::Vector3& b = Vector3Bridge::getObject(L, 2 + i);
		Vector3Bridge::pushVector3(L, a.pointToWorldSpace(b));
	}

	return count;
}

int CoordinateFrameBridge::on_pointToObjectSpace(lua_State* L)
{
	G3D::CoordinateFrame& a = getObject(L, 1);
	int count = lua_gettop(L) - 1;

	if (count == 0)
	{
		Vector3Bridge::pushVector3(L, a.pointToObjectSpace(G3D::Vector3::zero()));
		return 1;
	}

	for (int i = 0; i < count; i++)
	{
		G3D::Vector3& b = Vector3Bridge::getObject(L, 2 + i);
		Vector3Bridge::pushVector3(L, a.pointToObjectSpace(b));
	}

	return count;
}

int CoordinateFrameBridge::on_vectorToWorldSpace(lua_State* L)
{
	G3D::CoordinateFrame& a = getObject(L, 1);
	int count = lua_gettop(L) - 1;

	if (count == 0)
	{
		Vector3Bridge::pushVector3(L, a.vectorToWorldSpace(G3D::Vector3::zero()));
		return 1;
	}

	for (int i = 0; i < count; i++)
	{
		G3D::Vector3& b = Vector3Bridge::getObject(L, 2 + i);
		Vector3Bridge::pushVector3(L, a.vectorToWorldSpace(b));
	}

	return count;
}

int CoordinateFrameBridge::on_components(lua_State* L)
{
	G3D::CoordinateFrame& cf = getObject(L, 1);

	lua_pushnumber(L, cf.translation.x);
	lua_pushnumber(L, cf.translation.y);
	lua_pushnumber(L, cf.translation.z);

	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
			lua_pushnumber(L, cf.rotation[i][j]);
	}

	return 12;
}

int CoordinateFrameBridge::on_toEulerAnglesXYZ(lua_State* L)
{
	G3D::CoordinateFrame& cf = getObject(L, 1);
	float x, y, z;
	cf.rotation.toEulerAnglesXYZ(x, y, z);
	lua_pushnumber(L, x);
	lua_pushnumber(L, y);
	lua_pushnumber(L, z);
	return 3;
}

int CoordinateFrameBridge::on_vectorToObjectSpace(lua_State* L)
{
	G3D::CoordinateFrame& a = getObject(L, 1);
	int count = lua_gettop(L) - 1;

	if (count == 0)
	{
		Vector3Bridge::pushVector3(L, a.vectorToObjectSpace(G3D::Vector3::zero()));
		return 1;
	}

	for (int i = 0; i < count; i++)
	{
		G3D::Vector3& b = Vector3Bridge::getObject(L, 2 + i);
		Vector3Bridge::pushVector3(L, a.vectorToObjectSpace(b));
	}

	return count;
}

int CoordinateFrameBridge::fromEulerAnglesXYZ(lua_State* L)
{
	G3D::CoordinateFrame cf;
	cf.rotation =
	    G3D::Matrix3::fromEulerAnglesXYZ(luaL_checknumber(L, 1), luaL_checknumber(L, 2), luaL_checknumber(L, 3));

	pushNewObject(L, cf);
	return 1;
}

int CoordinateFrameBridge::fromAxisAngle(lua_State* L)
{
	G3D::CoordinateFrame cf;
	G3D::Vector3& v = Vector3Bridge::getObject(L, 1);
	float r = luaL_checknumber(L, 2);
	cf.rotation = G3D::Matrix3::fromAxisAngle(v, r);

	pushNewObject(L, cf);
	return 1;
}

template<>
int CoordinateFrameBridge::on_index(const G3D::CoordinateFrame& object, const char* name, lua_State* L)
{
	if (strcmp(name, "p") == 0)
	{
		Vector3Bridge::pushVector3(L, object.translation);
		return 1;
	}

	if (strcmp(name, "lookVector") == 0)
	{
		Vector3Bridge::pushVector3(L, object.lookVector());
		return 1;
	}

	if (strcmp(name, "inverse") == 0)
	{
		lua_pushvalue(L, -1);
		lua_pushcclosure(L, CoordinateFrameBridge::on_inverse, 1);
		return 1;
	}

	if (strcmp(name, "toWorldSpace") == 0)
	{
		lua_pushvalue(L, -1);
		lua_pushcclosure(L, CoordinateFrameBridge::on_toWorldSpace, 1);
		return 1;
	}

	if (strcmp(name, "toObjectSpace") == 0)
	{
		lua_pushvalue(L, -1);
		lua_pushcclosure(L, CoordinateFrameBridge::on_toObjectSpace, 1);
		return 1;
	}

	if (strcmp(name, "pointToWorldSpace") == 0)
	{
		lua_pushvalue(L, -1);
		lua_pushcclosure(L, CoordinateFrameBridge::on_pointToWorldSpace, 1);
		return 1;
	}

	if (strcmp(name, "pointToObjectSpace") == 0)
	{
		lua_pushvalue(L, -1);
		lua_pushcclosure(L, CoordinateFrameBridge::on_pointToObjectSpace, 1);
		return 1;
	}

	if (strcmp(name, "vectorToWorldSpace") == 0)
	{
		lua_pushvalue(L, -1);
		lua_pushcclosure(L, CoordinateFrameBridge::on_vectorToWorldSpace, 1);
		return 1;
	}

	if (strcmp(name, "vectorToObjectSpace") == 0)
	{
		lua_pushvalue(L, -1);
		lua_pushcclosure(L, CoordinateFrameBridge::on_vectorToObjectSpace, 1);
		return 1;
	}

	if (strcmp(name, "toEulerAnglesXYZ") == 0)
	{
		lua_pushvalue(L, -1);
		lua_pushcclosure(L, CoordinateFrameBridge::on_toEulerAnglesXYZ, 1);
		return 1;
	}

	if (strcmp(name, "components") == 0)
	{
		lua_pushvalue(L, -1);
		lua_pushcclosure(L, CoordinateFrameBridge::on_components, 1);
		return 1;
	}

	if (strcmp(name, "x") == 0)
	{
		lua_pushnumber(L, object.translation.x);
		return 1;
	}

	if (strcmp(name, "y") == 0)
	{
		lua_pushnumber(L, object.translation.y);
		return 1;
	}

	if (strcmp(name, "z") == 0)
	{
		lua_pushnumber(L, object.translation.z);
		return 1;
	}

	throw std::runtime_error(G3D::format("%s is not a valid member", name));
}

// 0061ca00
namespace RBX
{
	namespace Lua
	{
	}

	static Reflection::BoundFuncDesc<Instance, boost::shared_ptr<Instance>(std::string, bool), 2> func_findFirstChild(
	    &Instance::findFirstChildByName2, "FindFirstChild", "name", "recursive", false,
	    static_cast<Reflection::FunctionDescriptor::Security>(0));
	static Reflection::BoundFuncDesc<Instance, boost::shared_ptr<Instance>(), 0> func_clone(
	    &Instance::clone, "Clone", static_cast<Reflection::FunctionDescriptor::Security>(0));
	static Reflection::BoundFuncDesc<Instance, void(), 0> func_remove(
	    &Instance::remove, "Remove", static_cast<Reflection::FunctionDescriptor::Security>(0));
	static Reflection::BoundFuncDesc<Instance, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(), 0>
	    func_childrenOld(&Instance::getChildren2, "children", static_cast<Reflection::FunctionDescriptor::Security>(0));
	static Reflection::BoundFuncDesc<Instance, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(), 0>
	    func_children(&Instance::getChildren2, "GetChildren", static_cast<Reflection::FunctionDescriptor::Security>(0));
	static Reflection::BoundFuncDesc<Instance, bool(boost::shared_ptr<Instance>), 1> func_isDescendantOf(
	    &Instance::isDescendentOf2, "IsDescendantOf", "ancestor",
	    static_cast<Reflection::FunctionDescriptor::Security>(0));
	static Reflection::BoundFuncDesc<Instance, bool(boost::shared_ptr<Instance>), 1> func_isAncestorOf(
	    &Instance::isAncestorOf2, "IsAncestorOf", "descendant",
	    static_cast<Reflection::FunctionDescriptor::Security>(0));
}

const RBX::Name& tag_schema_version = RBX::Name::declare("schema_version", -1);
const RBX::Name& tag_color_map = RBX::Name::declare("color_map", -1);
const RBX::Name& tag_color = RBX::Name::declare("color", -1);
const RBX::Name& tag_ldraw_code = RBX::Name::declare("ldraw_code", -1);
const RBX::Name& tag_roblox_code = RBX::Name::declare("roblox_code", -1);
const RBX::Name& tag_part_map = RBX::Name::declare("part_map", -1);
const RBX::Name& tag_part = RBX::Name::declare("part", -1);
const RBX::Name& tag_name = RBX::Name::declare("name", -1);
const RBX::Name& tag_description = RBX::Name::declare("description", -1);
const RBX::Name& tag_ldraw_filename = RBX::Name::declare("ldraw_filename", -1);
const RBX::Name& tag_mapping_fidelity = RBX::Name::declare("mapping_fidelity", -1);
const RBX::Name& tag_roblox_part = RBX::Name::declare("roblox_part", -1);
const RBX::Name& tag_shape = RBX::Name::declare("shape", -1);
const RBX::Name& tag_form_factor = RBX::Name::declare("form_factor", -1);
const RBX::Name& tag_size_vect3 = RBX::Name::declare("size_vect3", -1);
const RBX::Name& tag_y_offset = RBX::Name::declare("y_offset", -1);

namespace RBX
{
	Reflection::BoundFuncDesc<ServiceProvider, boost::shared_ptr<Instance>(std::string), 1> ServiceProvider::
	    func_service(&ServiceProvider::findServiceByClassNameString, "service", "name",
	        static_cast<Reflection::FunctionDescriptor::Security>(0));
	Reflection::BoundFuncDesc<ServiceProvider, boost::shared_ptr<Instance>(std::string), 1> ServiceProvider::
	    func_GetService(&ServiceProvider::findServiceByClassNameString, "GetService", "name",
	        static_cast<Reflection::FunctionDescriptor::Security>(0));
}

extern "C" int __fastcall fn_004ad060(void*, int);
extern "C" float __fastcall fn_004ad0c0(void*, int);
extern "C" double __fastcall fn_004adc90(void*, int);
extern "C" void fn_00612220(void*, int);
extern "C" void fn_00612200(void*, double);

// INFERRED: Partial recovery; not byte-exact. The original uses ESI for
// the Lua state, and the remaining branches are unresolved.
extern "C" void fn_0061abe0(RBX::Reflection::ConstProperty p, void* state)
{
	using RBX::Reflection::Type;

	if (&p.getDescriptor().type == &Type::singleton<int>())
	{
		fn_00612220(state, fn_004ad060(&p, 0));
		return;
	}
	if (&p.getDescriptor().type == &Type::singleton<bool>())
	{
		lua_pushboolean(static_cast<lua_State*>(state), p.getValue<bool>());
		return;
	}
	if (&p.getDescriptor().type == &Type::singleton<float>())
	{
		fn_00612200(state, fn_004ad0c0(&p, 0));
		return;
	}
	if (&p.getDescriptor().type == &Type::singleton<double>())
	{
		fn_00612200(state, fn_004adc90(&p, 0));
		return;
	}
}

template int Bridge<G3D::Color3, true>::on_newindex(lua_State*);

using namespace RBX::Reflection;

namespace RBX { namespace Lua {
		// constant-initialized className statics (data in the exe's .data; see the header comment)
		template<> const char* Bridge<G3D::Color3, true>::className = "Color3";                 // 0095b1bc
		template<> const char* Bridge<G3D::Vector3, true>::className = "Vector3";               // 0095b1c0
		template<> const char* Bridge<RBX::BrickColor, true>::className = "BrickColor";         // 0095b1c4
		template<> const char* Bridge<G3D::CoordinateFrame, true>::className = "CFrame";        // 0095b1c8

		// INFERRED: the layout objects reference these three under the ,true decoration (exe: Bridge<EnumDescriptorPtr,false> 0095b1d4/d8,
		template<> const char* Bridge<AllEnumDescriptorsPtr, true>::className = "Enums";       // exe 0095b1d4 (as ,false)
		template<> const char* Bridge<EnumDescriptorPtr, true>::className = "Enum";            // exe 0095b1d8 (as ,false)
		template<> const char* Bridge<boost::shared_ptr<RBX::Instance>, true>::className = "Object"; // exe 0095af74 (DescribedBase)

#define CANNOT_ASSIGN(T) \
template<> void Bridge<T, true>::on_newindex(T& object, const char* name, lua_State* L) \
{ throw std::runtime_error(G3D::format("%s cannot be assigned to", name)); }

		CANNOT_ASSIGN(G3D::Vector3)
		CANNOT_ASSIGN(G3D::Color3)
		CANNOT_ASSIGN(G3D::CoordinateFrame)
		CANNOT_ASSIGN(BrickColor)
		CANNOT_ASSIGN(boost::signals::connection)
		CANNOT_ASSIGN(boost::shared_ptr<ThreadRef::Node>)

		// Enum bridges under the ,true decoration (INFERRED, see above); bodies as LuaBridge2008Enum.cpp.
		template<> void Bridge<AllEnumDescriptorsPtr, true>::on_newindex(AllEnumDescriptorsPtr& object, const char* name, lua_State* L)
		{ throw std::runtime_error(G3D::format("Enums cannot be modified")); }
		template<> void Bridge<EnumDescriptorPtr, true>::on_newindex(EnumDescriptorPtr& object, const char* name, lua_State* L)
		{ throw std::runtime_error(G3D::format("Enum cannot be modified")); }
		template<> void Bridge<EnumDescriptorItemPtr, true>::on_newindex(EnumDescriptorItemPtr& object, const char* name, lua_State* L)
		{ throw std::runtime_error(G3D::format("EnumItem cannot be modified")); }

		template<> int Bridge<EnumDescriptorItemPtr, true>::on_index(const EnumDescriptorItemPtr& object, const char* name, lua_State* L)
		{
			if (strcmp(name, "Name") == 0)
			{
				lua_pushstring(L, object->name.c_str());
				return 1;
			}
			if (strcmp(name, "Value") == 0)
			{
				lua_pushnumber(L, object->value);
				return 1;
			}
			throw std::runtime_error(G3D::format("%s is not a valid member", name));
		}

		template<> int Bridge<EnumDescriptorPtr, true>::on_index(const EnumDescriptorPtr& object, const char* name, lua_State* L)
		{
			if (const EnumDescriptor::Item* item = object->lookup(name))
			{
				EnumItem::push(L, item);
				return 1;
			}
			throw std::runtime_error(G3D::format("%s is not a valid EnumItem", name));
		}

}}

using namespace RBX::Soundscape;

template<>
inline bool RBX::Reflection::TypedPropertyDescriptor<int>::equalValues(
    const RBX::Reflection::DescribedBase* a, const RBX::Reflection::DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

void RBX::Lua::newweaktable(lua_State* L, const char* mode)
{
	lua_newtable(L);
	lua_pushvalue(L, -1);
	lua_setmetatable(L, -2);
	lua_pushliteral(L, "__mode");
	lua_pushstring(L, mode);
	lua_settable(L, -3);
}

size_t LuaArguments2008::size() const
{
	return lua_gettop(L) - 1;
}

void LuaArguments2008::get(int index, Reflection::Value& value) const
{
	get(L, index + offset, value, true);
}

const luaL_Reg ObjectBridge::classLibrary[] = {{"new", ObjectBridge::newInstance}, {NULL, NULL}};

bool Reflection::EnumPropertyDescriptor::setEnumItem(
    Reflection::DescribedBase* instance, const Reflection::EnumDescriptor::Item& item) const
{
	if (&item.owner != &enumDescriptor)
		return false;
	return setEnumValue(instance, item.value);
}

int ObjectBridge::newInstance(lua_State* thread)
{
	const Name& name = Name::lookup(tostringChecked(thread, 1));
	boost::shared_ptr<Instance> instance = AbstractFactoryProduct<Instance>::create(name);

	if (lua_gettop(thread) >= 2)
	{
		boost::shared_ptr<Instance> parent = ObjectBridge::getInstance(thread, 2);

		if (parent)
			instance->setParent(parent.get()); // 0061bb70: original calls setParent(Instance*) here
	}

	ObjectBridge::push(thread, instance);

	return 1;
}

static void pushLuaValue(ConstProperty p, lua_State* L)
{
	if (p.getDescriptor().type == Type::singleton<int>())
	{
		lua_pushinteger(L, p.getValue<int>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<bool>())
	{
		lua_pushboolean(L, p.getValue<bool>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<float>())
	{
		lua_pushnumber(L, p.getValue<float>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<double>())
	{
		lua_pushnumber(L, p.getValue<double>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<std::string>())
	{
		lua_pushstring(L, p.getStringValue().c_str());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<Instance> >())
	{
		ObjectBridge::push(L, p.getValue<boost::shared_ptr<Instance> >());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<DescribedBase> >())
	{
		ObjectBridge::push(L, p.getValue<boost::shared_ptr<DescribedBase> >());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::Vector3>())
	{
		Vector3Bridge::pushVector3(L, p.getValue<G3D::Vector3>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::CoordinateFrame>())
	{
		CoordinateFrameBridge::pushCoordinateFrame(L, p.getValue<G3D::CoordinateFrame>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::Color3>())
	{
		Color3Bridge::pushColor3(L, p.getValue<G3D::Color3>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<BrickColor>())
	{
		BrickColorBridge::pushNewObject(L, p.getValue<BrickColor>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<ContentId>())
	{
		lua_pushstring(L, p.getStringValue().c_str());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<FunctionRef>())
	{
		lua_pushfunction(L, p.getValue<FunctionRef>());
		return;
	}

	if (p.getDescriptor().type ==
	    Type::singleton<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >())
	{
		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > objects =
		    p.getValue<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >();
		if (objects)
		{
			std::vector<boost::shared_ptr<Instance> >::const_iterator iter = objects->begin();
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = objects->end();

			lua_createtable(L, end - iter, 0);

			for (int i = 1; iter != end; i++)
			{
				ObjectBridge::push(L, *iter);
				lua_rawseti(L, -2, i);
				++iter;
			}
		}
		else
		{
			lua_newtable(L);
		}
		return;
	}

	PropertyDescriptor& descriptor = const_cast<PropertyDescriptor&>(p.getDescriptor());
	EnumPropertyDescriptor* enumDesc = dynamic_cast<EnumPropertyDescriptor*>(&descriptor);
	if (enumDesc)
	{
		int val = enumDesc->getEnumValue(p.getInstance());
		for (std::vector<const EnumDescriptor::Item*>::const_iterator it = enumDesc->enumDescriptor.begin();
		    it != enumDesc->enumDescriptor.end(); ++it)
		{
			if ((*it)->value == val)
			{
				EnumItem::push(L, *it);
				return;
			}
		}
		lua_pushinteger(L, val);
		return;
	}

	RefPropertyDescriptor* refDesc = dynamic_cast<RefPropertyDescriptor*>(&descriptor);
	if (refDesc)
	{
		DescribedBase* ref = refDesc->getRefValue(p.getInstance());

		if (ref)
			ObjectBridge::push(L, static_cast<Instance*>(ref)->shared_from_this());
		else
			ObjectBridge::push(L, boost::shared_ptr<Instance>());

		return;
	}

	throw std::runtime_error(
	    G3D::format("Unable to get property %s, type %s", descriptor.name.c_str(), descriptor.type.name.c_str()));
}

template<>
int ObjectBridge::on_index(const boost::shared_ptr<DescribedBase>& object, const char* name, lua_State* L)
{
	if (!object)
		throw std::runtime_error("The object has been deleted");

	const Name& name2 = Name::lookup(name);

	// what's with the scopes? they can't be inlines

	{
		PropertyIterator iter = object->findProperty(name2);
		if (iter != object->properties_end())
		{
			pushLuaValue(*iter, L);
			return 1;
		}
	}

	{
		FunctionIterator iter = object->findFunction(name2);
		if (iter != object->functions_end())
		{
			const FunctionDescriptor* fd = (*iter).getDescriptor();

			lua_pushlightuserdata(L, (void*)fd);
			lua_rawget(L, LUA_ENVIRONINDEX);

			if (lua_type(L, -1) == LUA_TNIL)
			{
				lua_pop(L, 1);
				lua_pushlightuserdata(L, (void*)fd);
				lua_pushcclosure(L, ObjectBridge::callMemberFunction, 1);
				lua_pushlightuserdata(L, (void*)fd);
				lua_pushvalue(L, -2);
				lua_settable(L, LUA_ENVIRONINDEX);
			}

			return 1;
		}
	}

	{
		SignalIterator iter = object->findSignal(name2);
		if (iter != object->signals_end())
		{
			Signal s = *iter;
			SignalBridge::push(L, s.getSignalInstance());
			return 1;
		}
	}

	Instance* instance = dynamic_cast<Instance*>(object.get());
	if (instance)
	{
		Instance* child = instance->findFirstChildByName(name);
		if (child)
		{
			ObjectBridge::push(L, shared_from(child));
			return 1;
		}
	}

	if (name2.empty())
	{
		std::string pascalName = name;
		pascalName[0] = toupper(name[0]);

		if (pascalName[0] != name[0] && !Name::lookup(pascalName).empty())
			return on_index(object, pascalName.c_str(), L);
	}

	throw std::runtime_error(G3D::format("%s is not a valid member of %s", name, instance->getClassName().c_str()));
}

static void assignLuaValue(Property p, lua_State* L, int index)
{
	if (p.getDescriptor().type == Type::singleton<int>())
	{
		p.setValue<int>(lua_tointeger(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<bool>())
	{
		p.setValue<bool>(lua_toboolean(L, index) != 0);
		return;
	}

	if (p.getDescriptor().type == Type::singleton<float>())
	{
		p.setValue<float>(tonumberClamped(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<double>())
	{
		p.setValue<double>(tonumberClamped(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<std::string>())
	{
		p.setValue<std::string>(tostringChecked(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<FunctionRef>())
	{
		p.setValue(FunctionRef(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<Instance> >())
	{
		p.setValue(ObjectBridge::getInstance(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<DescribedBase> >())
	{
		p.setValue(ObjectBridge::getPtr(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::Vector3>())
	{
		p.setValue(Vector3Bridge::getObject(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::CoordinateFrame>())
	{
		p.setValue(CoordinateFrameBridge::getObject(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::Color3>())
	{
		p.setValue(Color3Bridge::getObject(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<BrickColor>())
	{
		p.setValue(BrickColorBridge::getObject(L, index));
		return;
	}

	if (dynamic_cast<const TypedPropertyDescriptor<SoundId>*>(&p.getDescriptor()))
	{
		p.setValue<SoundId>(ContentId(tostringChecked(L, index)));
		return;
	}

	if (dynamic_cast<const TypedPropertyDescriptor<TextureId>*>(&p.getDescriptor()))
	{
		p.setValue<TextureId>(ContentId(tostringChecked(L, index)));
		return;
	}

	if (const EnumPropertyDescriptor* enumDesc = dynamic_cast<const EnumPropertyDescriptor*>(&p.getDescriptor()))
	{
		const EnumDescriptor::Item* item;
		if (Bridge<EnumDescriptorItemPtr, false>::getValue(L, index, item))
		{
			if (!enumDesc->setEnumItem(p.getInstance(), *item))
				throw std::runtime_error(
				    G3D::format("Invalid type %s for enum %s", item->owner.name.c_str(), enumDesc->name.c_str()));
		}
		else if (lua_isnumber(L, index))
		{
			if (!enumDesc->setEnumValue(p.getInstance(), lua_tointeger(L, index)))
				throw std::runtime_error(
				    G3D::format("Invalid value %d for enum %s", lua_tointeger(L, index), enumDesc->name.c_str()));
		}
		else if (lua_isstring(L, index))
		{
			if (!enumDesc->setStringValue(p.getInstance(), lua_tostring(L, index)))
				throw std::runtime_error(
				    G3D::format("Invalid value \"%s\" for enum %s", lua_tostring(L, index), enumDesc->name.c_str()));
		}
		else
		{
			throw std::runtime_error(G3D::format("Invalid value for enum %s", enumDesc->name.c_str()));
		}
		return;
	}

	if (const RefPropertyDescriptor* refDesc = dynamic_cast<const RefPropertyDescriptor*>(&p.getDescriptor()))
	{
		boost::shared_ptr<Instance> value = ObjectBridge::getInstance(L, index);
		refDesc->setRefValue(p.getInstance(), value.get());
		return;
	}

	const PropertyDescriptor& descriptor = p.getDescriptor();
	throw std::runtime_error(
	    G3D::format("Unable to set property %s, type %s", descriptor.name.c_str(), descriptor.type.name.c_str()));
}

// TODO: 91.56%
// a lot of stack space gets wasted for some reason
template<>
void ObjectBridge::on_newindex(boost::shared_ptr<DescribedBase>& object, const char* name, lua_State* L)
{
	// (0033F8)  S_BPREL32: [FFFFFF68], Type:             0x3058, iter
	// (00340C)  S_BPREL32: [FFFFFF58], Type:             0x238B, parent (boost::shared_ptr<RBX::Instance>)

	if (!object)
		throw std::runtime_error("The object has been deleted");

	DescribedBase* objectPtr = object.get();
	PropertyIterator iter = object->findProperty(Name::lookup(name));
	if (iter != object->properties_end())
	{
		if ((*iter).getDescriptor() == Instance::propParent)
		{
			Instance* instance = dynamic_cast<Instance*>(objectPtr);

			if (!instance)
				throw std::runtime_error(
				    G3D::format("%s is not a valid member of %s", name, object->classDescriptor().name.c_str()));

			boost::shared_ptr<Instance> parent = ObjectBridge::getInstance(L, 3);

			if (instance->getParent() != parent.get())
			{
				if (!instance->canSetParent(parent.get()))
					StandardOut::singleton()->print(MESSAGE_WARNING, "%s should not be a child of %s",
					    instance->getFullName().c_str(), parent->getFullName().c_str());

				instance->setParent2(parent);
			}
		}
		else
		{
			assignLuaValue(*iter, L, 3);
		}

		return;
	}

	throw std::runtime_error(
	    G3D::format("%s is not a valid member of %s", name, object->classDescriptor().name.c_str()));
}

namespace RBX
{
	namespace Lua
	{
		template bool Bridge<EnumDescriptorItemPtr, false>::getValue<EnumDescriptorItemPtr>(
		    lua_State*, size_t, EnumDescriptorItemPtr&);
		template bool SharedPtrBridge<Reflection::DescribedBase>::getPtr<boost::shared_ptr<Reflection::DescribedBase> >(
		    lua_State*, size_t, boost::shared_ptr<Reflection::DescribedBase>&);
	}

	namespace Reflection
	{
		template<typename T>
		T ConstProperty::getValue() const
		{
			const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
			if (typed == NULL)
				throw std::bad_cast();
			return typed->getValue(getInstance());
		}

		template<typename T>
		void Property::setValue(const T& value)
		{
			const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
			if (typed == NULL)
				throw std::bad_cast();
			typed->setValue(getInstance(), value);
		}

	}

	namespace Lua
	{
		bool LuaArguments2008::get(lua_State* L, int luaIndex, Reflection::Value& value, bool nested)
		{
			if (luaIndex > lua_gettop(L))
				return false;

			switch (lua_type(L, luaIndex))
			{
			case LUA_TNUMBER: {
				double rhs = lua_tonumber(L, luaIndex);
				value = rhs;
				break;
			}
			case LUA_TBOOLEAN: {
				bool rhs = lua_toboolean(L, luaIndex) != 0;
				value = rhs;
				break;
			}
			case LUA_TSTRING:
				value = std::string(lua_tostring(L, luaIndex));
				break;
			case LUA_TTABLE: {
				const int n = static_cast<const int>(lua_objlen(L, luaIndex));
				value = Reflection::ValueCollection(n);
				int i = 1;
				Reflection::ValueCollection& values = value.cast<Reflection::ValueCollection&>();
				if (n >= 1)
				{
					do
					{
						Reflection::Value& ival = values[i - 1];
						lua_rawgeti(L, luaIndex, i);
						get(L, -1, ival, false);
						lua_pop(L, 1);
						i++;
					} while (i <= n);
				}
				return true;
			}
			case LUA_TNIL:
				if (nested)
					return false;
				value = Reflection::Value();
				break;
			case LUA_TFUNCTION:
				value = lua_tofunction(L, luaIndex);
				break;
			default:
				value = Reflection::Value();
				break;
			case LUA_TUSERDATA:
				if (CoordinateFrameBridge::getValue(L, luaIndex, value) ||
				    Vector3Bridge::getValue(L, luaIndex, value) || Color3Bridge::getValue(L, luaIndex, value) ||
				    BrickColorBridge::getValue(L, luaIndex, value) || ObjectBridge::getPtr(L, luaIndex, value))
					break;
				value = Reflection::Value();
				break;
			}
			return true;
		}
	}
}

static void checkWriteAccess(Instance* instance)
{
	if (Security::Context::current().hasPermission(Security::Administrator))
		return;

	if (dynamic_cast<Stats::StatsService*>(instance))
		Security::Context::current().requirePermission(Security::Administrator, "modify a StatsService");

	Instance* root = instance->getParent() ? instance->getParent()->getRootAncestor() : instance;
	DataModel* dataModel = dynamic_cast<DataModel*>(root);
	if (dataModel)
	{
		Instance* guiRoot = dataModel->guiRoot.get();
		if (guiRoot == instance || guiRoot->isAncestorOf(instance))
			Security::Context::current().requirePermission(Security::Administrator, "GuiRoot");

		Instance* guiHooks = dataModel->guiHooks.get();
		if (guiHooks == instance || guiHooks->isAncestorOf(instance))
			Security::Context::current().requirePermission(Security::Administrator, "GuiHooks");
	}
}

int ObjectBridge::callMemberFunction(lua_State* L)
{
	const Reflection::FunctionDescriptor* fd =
	    static_cast<const Reflection::FunctionDescriptor*>(lua_touserdata(L, lua_upvalueindex(1)));

	// INFERRED: the 2008 security value is used directly as a Security::Permissions (cmp [fd+0x10], 0 then pushed
	if (fd->security)
		Security::Context::current().requirePermission(
		    static_cast<Security::Permissions>(fd->security), fd->name.c_str());

	boost::shared_ptr<Reflection::DescribedBase> instance;

	if (!getPtr(L, 1, instance) || !instance)
		throw std::runtime_error(
		    G3D::format("Did you forget a semicolon?  The first argument of member function %s must be an Object",
		        fd->name.c_str()));

	checkWriteAccess(dynamic_cast<Instance*>(instance.get()));

	if (!fd->isMemberOf(instance.get()))
		throw std::runtime_error(G3D::format(
		    "The function %s is not a member of \"%s\"", fd->name.c_str(), instance->classDescriptor().name.c_str()));

	LuaArguments2008 args(L, 1);
	fd->execute(instance.get(), args);
	return args.pushReturnValue();
}

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

namespace RBX
{
	namespace Lua
	{
		template<>
		const char* Bridge<AllEnumDescriptorsPtr, false>::className = "Enums";
		template<>
		const char* Bridge<EnumDescriptorPtr, false>::className = "Enum";
		template<>
		const char* Bridge<EnumDescriptorItemPtr, false>::className = "EnumItem";
	}
}

template<>
void Bridge<AllEnumDescriptorsPtr, false>::on_newindex(AllEnumDescriptorsPtr& object, const char* name, lua_State* L)
{
	throw std::runtime_error(G3D::format("Enums cannot be modified"));
}

template<>
void Bridge<EnumDescriptorPtr, false>::on_newindex(EnumDescriptorPtr& object, const char* name, lua_State* L)
{
	throw std::runtime_error(G3D::format("Enum cannot be modified"));
}

template<>
int Bridge<EnumDescriptorItemPtr, false>::on_index(const EnumDescriptorItemPtr& object, const char* name, lua_State* L)
{
	if (strcmp(name, "Name") == 0)
	{
		lua_pushstring(L, object->name.c_str());
		return 1;
	}

	if (strcmp(name, "Value") == 0)
	{
		lua_pushnumber(L, object->value);
		return 1;
	}

	throw std::runtime_error(G3D::format("%s is not a valid member", name));
}

template<>
void Bridge<EnumDescriptorItemPtr, false>::on_newindex(EnumDescriptorItemPtr& object, const char* name, lua_State* L)
{
	throw std::runtime_error(G3D::format("EnumItem cannot be modified"));
}

template<>
int Bridge<EnumDescriptorPtr, false>::on_index(const EnumDescriptorPtr& object, const char* name, lua_State* L)
{
	if (const EnumDescriptor::Item* item = object->lookup(name))
	{
		EnumItem::push(L, item);
		return 1;
	}

	throw std::runtime_error(G3D::format("%s is not a valid EnumItem", name));
}

static AllEnumDescriptors allEnumDescriptors;

void Enums::declareAllEnums(lua_State* L)
{
	lua_pushstring(L, "Enum");
	push(L, &allEnumDescriptors);
	lua_settable(L, LUA_GLOBALSINDEX);
}

namespace RBX
{
	namespace Lua
	{
	}
}

template<>
int Bridge<AllEnumDescriptorsPtr, false>::on_index(const AllEnumDescriptorsPtr& object, const char* name, lua_State* L)
{
	if (const EnumDescriptor* desc = EnumDescriptor::lookupDescriptor(Name::lookup(name)))
	{
		Enum::push(L, desc);
		return 1;
	}

	throw std::runtime_error(G3D::format("%s is not a valid EnumItem", name));
}

template int Bridge<AllEnumDescriptorsPtr, false>::on_newindex(lua_State*);
template int Bridge<EnumDescriptorPtr, false>::on_newindex(lua_State*);
template int Bridge<EnumDescriptorItemPtr, false>::on_newindex(lua_State*);
#pragma float_control(pop)

typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, DHTMLWindow, RBX::Lua::FunctionRef>,
    boost::_bi::list2<boost::_bi::value<boost::shared_ptr<DHTMLWindow> >, boost::_bi::value<RBX::Lua::FunctionRef> > >
    F;

namespace RBX
{
	namespace Lua
	{
		// INFERRED: unit-local declaration; layout and members copied from LuaBridge2008/LuaArguments2008.h (vtable
		// 00844174: size() 0061a5f0, get(int, Value&) 0061bcb0; offset +0xc, L +0x10).
		class LuaArguments : public Reflection::FunctionDescriptor::Arguments
		{
		private:
			const int offset;
			lua_State* L;

		public:
			LuaArguments(lua_State* L, int offset) : offset(offset), L(L) {}

			virtual size_t size() const;
			virtual void get(int index, Reflection::Value& value) const;

		public:
			static bool get(lua_State* L, int luaIndex, Reflection::Value& value, bool nested); // 005ad380
			static int push(const Reflection::Value& value, lua_State* const L);                // 005aba50

			// lua_rawseti(L, -2, ++i) 00612780, return 1.
			template<typename T>
			static int pushTable(T first, T last, lua_State* const L)
			{
				lua_createtable(L, last - first, 0);

				int i = 0;
				for (; first != last; first++)
				{
					push(*first, L);
					lua_rawseti(L, -2, ++i);
				}

				return 1;
			}
		};
	}
}

// @005aa000 pushTable<vector<Value>::const_iterator> (200 B)
template int RBX::Lua::LuaArguments::pushTable<std::vector<RBX::Reflection::Value>::const_iterator>(
    std::vector<RBX::Reflection::Value>::const_iterator, std::vector<RBX::Reflection::Value>::const_iterator,
    lua_State* const);
template int RBX::Lua::LuaArguments::pushTable<std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator>(
    std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator,
    std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator, lua_State* const);

namespace RBX
{
	namespace Lua
	{
		// 005aba50
		int LuaArguments::push(const Reflection::Value& value, lua_State* const L)
		{
			if (value.isType<void>())
				return 0;

			if (value.isType<int>())
			{
				lua_pushinteger(L, value.cast<int>());
				return 1;
			}

			if (value.isType<bool>())
			{
				lua_pushboolean(L, value.cast<bool>());
				return 1;
			}

			if (value.isType<float>())
			{
				lua_pushnumber(L, value.cast<float>());
				return 1;
			}

			if (value.isType<double>())
			{
				lua_pushnumber(L, value.cast<double>());
				return 1;
			}

			if (value.isType<FunctionRef>())
			{
				lua_pushfunction(L, value.cast<const FunctionRef&>());
				return 1;
			}

			if (value.isType<std::string>())
			{
				lua_pushstring(L, value.cast<const std::string&>().c_str());
				return 1;
			}

			if (value.isType<G3D::Vector3>())
			{
				Vector3Bridge::pushVector3(L, value.cast<const G3D::Vector3&>());
				return 1;
			}

			if (value.isType<G3D::CoordinateFrame>())
			{
				CoordinateFrameBridge::pushCoordinateFrame(L, value.cast<const G3D::CoordinateFrame&>());
				return 1;
			}

			if (value.isType<G3D::Color3>())
			{
				Color3Bridge::pushColor3(L, value.cast<const G3D::Color3&>());
				return 1;
			}

			if (value.isType<BrickColor>())
			{
				Bridge<BrickColor, true>::pushNewObject(L, value.cast<const BrickColor&>());
				return 1;
			}

			if (value.isType<ContentId>())
			{
				lua_pushstring(L, value.cast<const ContentId&>().c_str());
				return 1;
			}

			if (value.isType<boost::shared_ptr<Instance> >())
			{
				SharedPtrBridge<Reflection::DescribedBase>::push(L, value.cast<const boost::shared_ptr<Instance>&>());
				return 1;
			}

			if (value.isType<boost::shared_ptr<Reflection::DescribedBase> >())
			{
				SharedPtrBridge<Reflection::DescribedBase>::push(
				    L, value.cast<const boost::shared_ptr<Reflection::DescribedBase>&>());
				return 1;
			}

			if (value.isType<Reflection::ValueCollection>())
			{
				const Reflection::ValueCollection& values = value.cast<const Reflection::ValueCollection&>();
				return pushTable(values.begin(), values.end(), L);
			}

			if (value.isType<Reflection::Tuple>())
			{
				const Reflection::Tuple& tuple = value.cast<const Reflection::Tuple&>();
				int count = 0;
				for (Reflection::ValueCollection::const_iterator iter = tuple.values.begin(), end = tuple.values.end();
				    iter != end; ++iter)
					count += push(*iter, L);
				return count;
			}

			if (value.isType<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >())
			{
				boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > instances =
				    value.cast<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >();
				if (instances)
					return pushTable(instances->begin(), instances->end(), L);

				lua_newtable(L);
				return 1;
			}

			return 0;
		}
	}
}

// INFERRED: the exe only has Bridge<shared_ptr<Node>, true> (593be0 on_index, 005aaa30/005ab6c0 registerClass); instantiating SharedPtrBridge<Node> would add the non-existent Bridge<..., false> base members, so it is omitted.

// INFERRED: the exe only has Bridge<shared_ptr<Node>, true> (593be0 on_index, 005aaa30/005ab6c0 registerClass); instantiating SharedPtrBridge<Node> would add the non-existent Bridge<..., false> base members, so it is omitted.

template boost::function0<void, std::allocator<boost::function_base> >::function0(
    F, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);
template void RBX::Name::callDoDeclare<RBX::sLocalScript>();
template class RBX::Lua::Bridge<RBX::Lua::EnumDescriptorItemPtr, true>;
template bool RBX::Lua::Bridge<RBX::Lua::EnumDescriptorItemPtr, true>::getValue<RBX::Reflection::Value>(
    lua_State*, size_t, RBX::Reflection::Value&);
template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Lua::ThreadRef::Node>, true>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Lua::ThreadRef::Node>, true>::getValue<RBX::Reflection::Value>(
    lua_State*, size_t, RBX::Reflection::Value&);
template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Lua::ThreadRef::Node>, true>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Lua::ThreadRef::Node>, true>::getValue<RBX::Reflection::Value>(
    lua_State*, size_t, RBX::Reflection::Value&);

template<>
int SignalBridge::on_index(const boost::shared_ptr<Reflection::SignalInstance>& object, const char* name, lua_State* L)
{
	if (!object.get())
		throw std::runtime_error(G3D::format("The %s event has been deleted", name));

	if (strcmp(name, "connect") == 0)
	{
		lua_pushcfunction(L, SignalBridge::connect);
		return 1;
	}

	if (strcmp(name, "wait") == 0)
	{
		lua_pushcfunction(L, SignalBridge::wait);
		return 1;
	}

	if (strcmp(name, "disconnect") == 0)
		throw std::runtime_error(
		    G3D::format("Event:disconnect() has been deprecated. Use connection object returned by connect()"));

	throw std::runtime_error(G3D::format("%s is not a valid member", name));
}

template<>
void SignalBridge::on_newindex(boost::shared_ptr<Reflection::SignalInstance>& object, const char* name, lua_State* L)
{
	if (!object.get())
		throw std::runtime_error(G3D::format("The %s event has been deleted", name));

	throw std::runtime_error(G3D::format("%s cannot be assigned to", name));
}

// The specialization above is of a member lua/LuaBridge.h defines inside the class body, which MSVC emits only when
// referenced (it is treated as inline): the __newindex wrapper that calls it (ScriptContext unit) is instantiated here
// so that 0061f220 is emitted. The wrapper instance itself is not a row.
namespace RBX
{
	namespace Lua
	{
	}
}

static size_t pushArgs(lua_State* L, const Arguments& arguments)
{
	Arguments::const_iterator iter = arguments.begin();
	Arguments::const_iterator end = arguments.end();

	for (; iter != end; iter++)
	{
		const type_info& argType = iter->type();

		if (argType == typeid(std::string))
		{
			lua_pushstring(L, boost::any_cast<std::string>(*iter).c_str());
		}
		else if (argType == typeid(int))
		{
			lua_pushinteger(L, boost::any_cast<int>(*iter));
		}
		else if (argType == typeid(size_t))
		{
			lua_pushinteger(L, boost::any_cast<size_t>(*iter));
		}
		else if (argType == typeid(float))
		{
			lua_pushnumber(L, boost::any_cast<float>(*iter));
		}
		else if (argType == typeid(double))
		{
			lua_pushnumber(L, boost::any_cast<double>(*iter));
		}
		else if (argType == typeid(bool))
		{
			lua_pushboolean(L, boost::any_cast<bool>(*iter));
		}
		else if (argType == typeid(boost::shared_ptr<Instance>))
		{
			ObjectBridge::push(L, boost::any_cast<boost::shared_ptr<Instance> >(*iter));
		}
		else if (argType == typeid(const Reflection::PropertyDescriptor*))
		{
			lua_pushstring(L, boost::any_cast<const Reflection::PropertyDescriptor*>(*iter)->name.c_str());
		}
		else if (argType == typeid(const char*))
		{
			lua_pushstring(L, boost::any_cast<const char*>(*iter));
		}
		else
		{
			// 2008: the unknown argument type's name is taken (unused) and nil is pushed in its place
			// (lua_pushnil 006121e0 at 0061fe48).
			argType.name();
			lua_pushnil(L);
		}
	}

	return arguments.size();
}

FunctionScriptSlot::FunctionScriptSlot(lua_State* thread, int functionIndex)
    : context(ScriptContext::getContext(thread)),
      function(FunctionRef(thread, functionIndex)),
      cachedSlotThread(ThreadRef()),
      callDepth(0)
{
}

void FunctionScriptSlot::operator()(const Arguments& arguments)
{
	bool reentrant = callDepth > 0;
	const int depth = callDepth + 1;
	ScopedAssign2008 depthScope(callDepth, depth);

	if (callDepth > 6)
	{
		StandardOut::singleton()->print(MESSAGE_ERROR, "maximum event re-entrancy depth exceeded");
		return;
	}

	lua_State* mainThread = function.thread();

	if (!mainThread)
	{
		cnction->disconnect();
		return;
	}

	lua_State* newThread = reentrant ? NULL : cachedSlotThread.thread();
	bool createdThread;

	if (newThread)
		createdThread = false;
	else
	{
		newThread = lua_newthread(mainThread);

		if (!newThread)
			throw std::runtime_error("Unable to create a new event handler thread");

		createdThread = true;
	}

	lua_pushfunction(mainThread, function);
	lua_xmove(mainThread, newThread, 1);
	int narg = static_cast<int>(pushArgs(newThread, arguments));
	ScriptContext::Result resumeResult = context.resume(newThread, narg);

	switch (resumeResult)
	{
	case ScriptContext::Yield:
		if (!reentrant)
			cachedSlotThread.reset();
		break;

	case ScriptContext::Error:
		if (!reentrant)
			cachedSlotThread.reset();
		cnction->disconnect();
		break;
	}

	if (!function.thread())
		cnction->disconnect();

	if (createdThread)
	{
		if (!reentrant && resumeResult == ScriptContext::Success && function.thread())
			cachedSlotThread = ThreadRef(newThread);

		lua_pop(mainThread, 1);
	}

	lua_settop(newThread, 0);
}

WaitScriptSlot::WaitScriptSlot(lua_State* thread) : waitThread(ThreadRef(thread)) {}

void WaitScriptSlot::operator()(const Arguments& arguments)
{
	Slot::cnction->disconnect();

	if (lua_State* state = waitThread.thread())
	{
		int top = lua_gettop(state);
		ScriptContext::getContext(state).resume(state, pushArgs(state, arguments));
		lua_settop(state, top);
	}
}

int SignalBridge::connect(lua_State* L)
{
	boost::shared_ptr<Reflection::SignalInstance> si = getObject(L, 1);

	FunctionScriptSlot slot(L, 2);
	*(slot.cnction) = si->connectGeneric(slot, boost::signals::at_front);

	SignalConnectionBridge::pushNewObject(L, *(slot.cnction));

	return 1;
}

int SignalBridge::wait(lua_State* L)
{
	// what's with the scope? connect probably does the same thing
	{
		boost::shared_ptr<Reflection::SignalInstance> si = getObject(L, 1);

		WaitScriptSlot slot(L);
		*(slot.cnction) = si->connectGeneric(slot, boost::signals::at_front);

		RobloxExtraSpace::get(L)->yieldCaptured = true;
	}

	return lua_yield(L, 0);
}

template<>
int SignalConnectionBridge::on_index(const boost::signals::connection& object, const char* name, lua_State* L)
{
	if (strcmp(name, "disconnect") == 0)
	{
		lua_pushcfunction(L, SignalConnectionBridge::disconnect);
		return 1;
	}
	else if (strcmp(name, "connected") == 0)
	{
		lua_pushboolean(L, object.connected());
		return 1;
	}

	throw std::runtime_error(G3D::format("%s is not a valid member", name));
}

int SignalConnectionBridge::disconnect(lua_State* L)
{
	boost::signals::connection& cnction = getObject(L, 1);
	cnction.disconnect();
	return 0;
}

// INFERRED: layouts guessed from the disassembly; boost::signals internals are reached through fn_ externs.
extern "C" void __fastcall fn_00591e00(void* list, int unusedEdx);
extern "C" void __fastcall fn_00595780(void* self, int unusedEdx, void* node);
extern "C" void __fastcall fn_00595470(void* sc, int unusedEdx, void* conn);
extern "C" void __fastcall fn_005950f0(void* dst, int unusedEdx, void* src);
extern "C" void __fastcall fn_00595020(void* trackable, int unusedEdx, void* conn, void* bound);
extern "C" void* __fastcall fn_00595140(void* list, int unusedEdx, void* a, void* b, void* c);
extern "C" void __fastcall fn_00595190(void* list, int unusedEdx, int n);
extern "C" void __fastcall fn_00595500(void* sc, int unusedEdx, void* out);
extern "C" void __fastcall fn_00595370(void* conn, int unusedEdx);

// INFERRED: unknown global at 0x47d410 (binder vtable)
extern "C" char g_0047d410[];

struct Slots
{
	void** begin; // +0
	int pad[2];
	void** cur; // +0xc
	void** end; // +0x10
};

struct Owner
{
	Slots* slots; // +0
};

struct Binder
{
	Owner* owner; // +0
	int zero;     // +4
	void* vtbl;   // +8
	char flag;    // +0xc
	int pad;
	char list[0x1c]; // +0x10
};

extern "C" void __fastcall fn_00595840(Owner* self, int unusedEdx)
{
	Binder* b = (Binder*)::operator new(0x2c);
	if (b)
		fn_00591e00(b->list, 0);
	b->owner = self;
	b->zero = 0;
	b->flag = 0;
	b->vtbl = (void*)g_0047d410;
	fn_00595780((char*)self->slots + 0x18, 0, b);

	char sc[12];
	fn_00595470(sc, 0, (char*)self->slots + 0x18);

	// INFERRED: iterate slot vector, re-connecting each trackable into the binder's list
	void** it = self->slots->cur;
	while (it != self->slots->end)
	{
		char conn[12];
		char bound[12];
		fn_005950f0(conn, 0, (char*)self->slots + 0x18);
		fn_00595020(*it, 0, conn, bound);
		void* n = fn_00595140(b->list, 0, 0, 0, bound);
		fn_00595190(b->list, 0, 1);
		(void)n;
		++it;
	}

	char out[12];
	fn_00595500(sc, 0, out);
	fn_00595370(out, 0);
	*((char*)self->slots + 0x24) = 1;
	((boost::signals::scoped_connection*)sc)->~scoped_connection();
}

template int Bridge<boost::shared_ptr<Reflection::SignalInstance>, false>::on_newindex(lua_State*);
template class RBX::Lua::Bridge<boost::signals::connection, 1>;
template class RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>;
template class boost::shared_ptr<boost::mutex>;
template class boost::shared_ptr<boost::signals::connection>;
template class std::_Vector_const_iterator<boost::any, std::allocator<boost::any> >;

struct TreeSelf;
struct TreeOut;

// INFERRED: types opaque; names from callee conventions in the disassembly.
extern "C" void* __fastcall fn_00543580(TreeSelf* self, int unusedEdx, TreeSelf* arg1, int arg2);
extern "C" void __fastcall fn_0054e320(TreeOut* self, int unusedEdx, void* arg1);

extern "C" TreeOut* __fastcall fn_00541c70(TreeSelf* self, int unusedEdx, TreeOut* out, int key)
{
	fn_0054e320(out, 0, fn_00543580(self, 0, self, key));
	return out;
}

// INFERRED: takes one int argument and returns it plus 0x15 (cdecl)
extern "C" int fn_00541d90(int value)
{
	return value + 0x15;
}

// INFERRED: returns arg + 8 (cdecl, pointer-offset accessor); argument type unknown.
extern "C" char* fn_00541da0(char* self)
{
	return self + 8;
}

// INFERRED: the call site pushes one argument and cleans it with "add esp, 4",
// so the callee behaves as a cdecl function taking one argument. This differs
// from the 3-stack-arg __thiscall declaration given in the prompt.
extern "C" int fn_0054c640(void* a1);

extern "C" int __fastcall fn_005423f0(void* self, int unusedEdx)
{
	// INFERRED: the field at +0x18 is a pointer; its real type is unknown.
	void* field = *(void**)((char*)self + 0x18);
	return fn_0054c640(field);
}

// INFERRED: the CRT header did not declare this, so declare it as a dllimport (the call goes through an IAT slot).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is a checked-iterator operator++ (element size 0x28).
// Layout: [0] = container pointer, [4] = current element pointer.
struct FnCont_00542930
{
	int pad[4];
	char* endPtr; // +0x10
};

struct FnIter_00542930
{
	void* cont;
	char* ptr;
};

// INFERRED: the call-site pushes no stack args, so the declared stack params are dropped.
extern "C" unsigned char __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" FnCont_00542930* __fastcall fn_00402400(void* self, int unusedEdx);

extern "C" FnIter_00542930* __fastcall fn_00542930(FnIter_00542930* self, int unusedEdx)
{
	if (!fn_00402410(self, 0))
	{
		_invalid_parameter_noinfo();
	}
	if (!(self->ptr < fn_00402400(self, 0)->endPtr))
	{
		_invalid_parameter_noinfo();
	}
	self->ptr += 0x28;
	return self;
}

// INFERRED: the function takes one int-sized argument and returns it plus 0x1d (cdecl).
extern "C" int fn_00542e00(int value)
{
	return value + 0x1d;
}

// INFERRED: takes a pointer argument and returns it offset by 0x14 bytes (cdecl).
extern "C" char* fn_00543630(char* base)
{
	return base + 0x14;
}

// INFERRED: the target takes one pointer argument and returns the address
// of the member at offset 0xc. The real types are unknown, so it is typed
// as a byte pointer.
extern "C" char* fn_00543640(char* self)
{
	return self + 0xc;
}

template class RBX::Lua::Bridge<boost::signals::connection, true>;
template bool RBX::Lua::Bridge<boost::signals::connection, true>::getValue<RBX::Reflection::Value>(
    lua_State*, size_t, RBX::Reflection::Value&);
template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>,
    false>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>::getPtr<RBX::Reflection::Value>(
    lua_State*, size_t, RBX::Reflection::Value&);
