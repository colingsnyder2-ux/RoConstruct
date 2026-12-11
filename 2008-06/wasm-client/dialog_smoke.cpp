#include "browser_types.h"
#include <emscripten.h>

extern "C" EMSCRIPTEN_KEEPALIVE int dialog_smoke()
{
    return browserConfirm("Put this tool into the starter pack (otherwise drop into the 3d view)?");
}
