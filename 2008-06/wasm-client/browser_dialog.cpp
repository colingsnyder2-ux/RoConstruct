#include <emscripten.h>

// The 2008 insert-tool prompt requires an immediate yes/no answer.
EM_JS(int, browserConfirm, (const char* message), {
    return window.confirm(UTF8ToString(message)) ? 1 : 0;
});
