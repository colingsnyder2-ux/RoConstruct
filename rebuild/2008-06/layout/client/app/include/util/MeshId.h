// MeshId.h
// Declares MeshId.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "util/ContentProvider.h"

namespace RBX
{
    class MeshId : public ContentId
    {
    public:
        MeshId() : ContentId() {}
        MeshId(const std::string& id) : ContentId(id) {}
        MeshId(const char* id) : ContentId(id) {}
        MeshId(const ContentId& id) : ContentId(id) {}
    };
}
