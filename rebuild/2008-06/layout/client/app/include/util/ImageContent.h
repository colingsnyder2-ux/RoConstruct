// ImageContent.h
// Declares RBX.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
#include <iosfwd>
#include "util/Name.h"

namespace RBX
{
class ContentId;
const Name& getMimeType(const char*);
ContentId registerImageContent(std::istream&, const Name&);
std::string findHashFile(ContentId);
std::string findAsset(ContentId);
}
