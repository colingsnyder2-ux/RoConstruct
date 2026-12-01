// =============================================================================
// AutoRecover_00551a30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00551a30.cpp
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

#include <exception>
#include <string>

// INFERRED: opaque forward declarations; the function only forwards the two arguments.
namespace G3D { class TextureManager; }

extern "C" void* fn_006a0920(unsigned int size); // operator new
extern "C" void* __fastcall fn_007ae4b0(void* self, int unusedEdx, G3D::TextureManager& mgr, const std::string& name); // RenderNew::MegaTextureProxy::MegaTextureProxy
extern "C" void* __fastcall fn_007b8fb0(void* self, int unusedEdx, G3D::TextureManager& mgr, const std::string& name); // Render::MegaTextureProxy::MegaTextureProxy

// INFERRED: global render factory type selector at 0x942ec4 (0 = RenderNew, 1 = Render)
extern int g_renderFactoryType;

extern "C" void* fn_00551a30(G3D::TextureManager& mgr, const std::string& name)
{
    if (g_renderFactoryType == 0) {
        void* mem = fn_006a0920(0x64);
        return mem ? fn_007ae4b0(mem, 0, mgr, name) : 0;
    }
    if (g_renderFactoryType == 1) {
        void* mem = fn_006a0920(0x58);
        return mem ? fn_007b8fb0(mem, 0, mgr, name) : 0;
    }
    const char* msg = "Invalid factory type";
    throw std::exception(msg);
}
