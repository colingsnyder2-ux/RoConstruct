// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "util/LDrawEntities.h"

namespace RBX { namespace LDraw2Lua {
LuaObjectWriter::~LuaObjectWriter() {}
LuaWriter::LuaWriter(const char* value) : name(value) {}
LuaWriter::~LuaWriter()
{
    unsigned int count = items.size();
    for (unsigned int i = 0; i < count; ++i) {
        LuaObjectWriter* item = items.at(i);
        if (item) delete item;
    }
    items.erase(items.begin(), items.end());
}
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

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::LDraw2Lua::LuaObjectWriter *> >;
template class std::_Vector_iterator<RBX::LDraw2Lua::LuaObjectWriter *,std::allocator<RBX::LDraw2Lua::LuaObjectWriter *> >;
