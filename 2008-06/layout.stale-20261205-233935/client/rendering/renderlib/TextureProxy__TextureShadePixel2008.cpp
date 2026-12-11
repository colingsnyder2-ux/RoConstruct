// =============================================================================
// TextureProxy__TextureShadePixel2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/TextureProxy__TextureShadePixel2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include "RenderLib/TextureProxy2008.h"
#include <G3D/Color3uint8.h>
#include <G3D/g3dmath.h>
#include <algorithm>
#include <cmath>
namespace RBX { namespace RenderNew {
// INFERRED: method declaration from original resolve caller; body from 2008 donor.
void TextureProxy::shadePixel(const G3D::Color3uint8& base, G3D::Color3uint8& lighting) {
 for (int i = 0; i < 3; i++) {
  const int shade = lighting[i];
  float color = base[i];
  if (shade > 130) {
   float a = std::min(float((shade - 128.0f) / 128.0f), 1.0f);
   color = (1.0 - a) * color + 255.0f * a;
  } else if (shade < 126) {
   float a = shade / 128.0f;
   a = 0.5 + a * 0.5;
   color = color * a;
  }
  lighting[i] = std::min(255, std::max(0, G3D::iRound(255.0 * pow(color / 255.0, 1.0))));
 }
}
}}
