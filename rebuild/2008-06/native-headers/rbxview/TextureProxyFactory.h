#pragma once
// Part and strip texture factories (TextureProxyBase.cpp).
#include <string>
namespace G3D { class TextureManager; }
namespace RBX { class TextureProxyBase; }
RBX::TextureProxyBase* createPartTexture(G3D::TextureManager* textureManager, const std::string& filename, bool tiled);
RBX::TextureProxyBase* createStripTexture(G3D::TextureManager* textureManager, const std::string& filename);
