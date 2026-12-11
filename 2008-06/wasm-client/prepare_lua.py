"""Generate Lua 5.1.4 with the recovered Roblox thread-state hooks."""
from pathlib import Path
import shutil


def prepare(root, output):
    source = root / 'tools/libs/lua-5.1.4/src'
    roblox_config = (root / 'tools/rbxgs/Client/App/lua-5.1.1/src/luaconf.h').read_text()
    output.mkdir(parents=True, exist_ok=True)
    for path in source.iterdir():
        if path.is_file():
            shutil.copy2(path, output / path.name)
    path = output / 'luaconf.h'
    text = path.read_text()
    start = '#define LUAI_EXTRASPACE'
    end = '#define luai_userstateyield(L,n)'
    if any(s.count(start) != 1 or s.count(end) != 1 for s in (text, roblox_config)):
        raise RuntimeError('Lua state hooks changed; review browser compatibility patch')
    def bounds(value):
        return value.index(start), value.index('\n', value.index(end))
    a, b = bounds(text)
    x, y = bounds(roblox_config)
    text = text[:a] + roblox_config[x:y] + text[b:]
    text = text.replace('#include <stddef.h>', '#include <stddef.h>\n#include "boost/shared_ptr.hpp"', 1)
    path.write_text(text)

    # Roblox luaD_rawrunprotected 00602b10 (native-classes/LuaRobloxLdo.cpp): a std::exception thrown by a bridge
    # call becomes a Lua runtime error carrying e.what() (luaG_runerror). Vanilla 5.1.4 catch(...) drops the message.
    path = output / 'ldo.c'
    text = path.read_text()
    old = '  LUAI_TRY(L, &lj,\n    (*f)(L, ud);\n  );\n'
    new = ('  try {\n    (*f)(L, ud);\n  }\n'
           '  catch (struct lua_longjmp*) {\n    if (lj.status == 0) lj.status = -1;\n  }\n'
           '  catch (std::exception& e) {\n'
           '    try {\n      luaG_runerror(L, e.what());\n    }\n'
           '    catch (struct lua_longjmp*) {\n      if (lj.status == 0) lj.status = -1;\n    }\n  }\n')
    if text.count(old) != 1 or text.count('#include <string.h>\n') != 1:
        raise RuntimeError('ldo.c rawrunprotected changed; review Roblox error patch')
    text = text.replace(old, new).replace('#include <string.h>\n', '#include <string.h>\n\n#include <exception>\n', 1)
    path.write_text(text)
