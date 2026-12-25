// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "LuaBridge2008/LuaBridge2008.h"
#include "G3D/Quat.h"
#include "v8tree/Service.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "LuaBridge2008/LuaSignalBridge2008.h"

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
