// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast /U_RELEASEASSERT
// 00586b10 RBX::Script::requestCode as its own unit (hand-written: no afx prelude; ContentProvider::sub_00562730 is requestContentString)
#include "util/NativeContentProvider.h"
#include "script/Script.h"
#include "script/ScriptContext.h"
#include "v8tree/Service.h"

namespace RBX
{
boost::shared_ptr<const std::string> Script::requestCode()
{
    if (scriptId.isNull())
        return embeddedSource;
    if (ContentProvider* provider = ServiceProvider::create<ContentProvider>(this))
        return provider->sub_00562730(scriptId);
    return boost::shared_ptr<const std::string>();
}
}
