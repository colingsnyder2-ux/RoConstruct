// TextureProxyFactory.h
// Shared declarations of TextureProxyFactory.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <string>
namespace G3D { class TextureManager; }
namespace RBX { class TextureProxyBase; }
RBX::TextureProxyBase* createPartTexture(G3D::TextureManager* textureManager, const std::string& filename, bool tiled);
RBX::TextureProxyBase* createStripTexture(G3D::TextureManager* textureManager, const std::string& filename);
