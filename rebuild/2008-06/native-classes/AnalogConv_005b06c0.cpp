// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 005b06c0 ?addScript@ScriptContext@RBX@@QAEXPAVScript@2@@Z: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "script/Script.h"
#include "script/ScriptContext.h"
#include <set>
#include <boost/shared_ptr.hpp>



template<typename T>
boost::shared_ptr<T> shared_from(T* p) { return boost::shared_ptr<T>(p); }
void RBX::ScriptContext::addScript(RBX::Script * script)
{
    if (scripts.insert(script).second == true) {
        if (!script->isDisabled())
            startScript(shared_from(script));
    }
}
