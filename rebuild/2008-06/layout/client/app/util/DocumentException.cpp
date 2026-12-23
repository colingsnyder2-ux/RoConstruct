// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/StandardOut.h"
#include <exception>

void reportDocumentException(const std::exception& error)
{
    RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, error.what());
}
