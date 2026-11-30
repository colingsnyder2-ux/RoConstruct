// INFERRED: RBX::UserInputBase::sub_004674a0 (placeholder name for 004674a0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/UserInputBase.h"

bool RBX::UserInputBase::sub_004674a0()
{
    return keyDown(SDLK_w) ||
           keyDown(SDLK_s) ||
           keyDown(SDLK_a) ||
           keyDown(SDLK_d) ||
           keyDown(SDLK_UP) ||
           keyDown(SDLK_DOWN) ||
           keyDown(SDLK_LEFT) ||
           keyDown(SDLK_RIGHT);
}

namespace RBX {
bool UserInputBase::ctrlKeyDown() const
{
    return keyDown(SDLK_RCTRL) || keyDown(SDLK_LCTRL);
}
}

typedef char NativeUserInputBaseSize[sizeof(RBX::UserInputBase) == 0x28 ? 1 : -1];

namespace RBX {
UserInputBase::UserInputBase() : currentCursor(NULL) {}
UserInputBase::~UserInputBase() {}
}
