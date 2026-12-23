// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "util/LDrawEntities.h"

namespace RBX { namespace LDraw2Lua {
		LuaObjectWriter::~LuaObjectWriter() {}
		LuaWriter::LuaWriter(const char* value) : name(value) {}
		void LuaWriter::add(LuaObjectWriter* item) { LuaObjectWriter* copy = item; items.push_back(copy); }

		LDrawCommand::LDrawCommand(LDraw2RobloxMapRoot* owner) : output(owner)
		{
			values[0] = 0.0; values[1] = 0.0; values[2] = 0.0; values[3] = 0.0;
			type = 0;
			values[4] = 0.0;
			color = 0;
			values[5] = 0.0; values[6] = 0.0; values[7] = 0.0; values[8] = 0.0;
			values[9] = 0.0; values[10] = 0.0; values[11] = 0.0;
			(void)std::string(""); // The original constructs and discards this temporary.
		}
	} }

template class std::_Vector_iterator<RBX::LDraw2Lua::LuaObjectWriter *,
	std::allocator<RBX::LDraw2Lua::LuaObjectWriter *> >;

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::LDraw2Lua::LuaObjectWriter *> >;
