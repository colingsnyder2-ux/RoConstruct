// =============================================================================
// textureproxy__TextureProxyImageLoader2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/textureproxy__TextureProxyImageLoader2008.cpp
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
#include <winsock2.h>
#include <OgreImage.h>
#include <OgreString.h>
#include <OgreDataStream.h>
#include <G3D/GImage.h>
#include <leaves2008/StandardOut2008.h>
#include <fstream>
#include <cstring>
// INFERRED: loadTexture spelling; original caller TextureProxy::resolve binds007adfb0.
bool loadTexture(const Ogre::String& filename, Ogre::Image& image)
{
    const char* extensions[] = {"png","jpg","gif","bmp","tif","tiff","pbm","pgm","tga","dds","xpm","jig","ico"};
    bool success;
    int i = 0;
    do {
        const char* extension = extensions[i];
        unsigned length = strlen(extension);
        success = filename.substr(filename.length() - length - 1).find(Ogre::String(".") + extension) != Ogre::String::npos;
        if (success)
            break;
    } while (++i < 13);
    if (success) {
        success = true;
        try {
            image.load(filename, "General");
        } catch (...) {
            success = false;
        }
    } else {
    int type = G3D::GImage::resolveFormat(filename);
    if (type == 9) {
        RBX::StandardOut::singleton()->print(
            static_cast<RBX::MessageType>(3),
            "Failed to load texture '%s': unknown format",
            filename.c_str());
        success = false;
    } else {
        const char* ext;
        switch (type) {
        case 0: ext = "jpg"; break;
        case 1: ext = "bmp"; break;
        case 5: ext = "png"; break;
        case 2: ext = "tga"; break;
        case 4: ext = "ico"; break;
        case 3: ext = "pcx"; break;
        case 6: case 7: ext = "ppm"; break;
        }
        try {
            std::ifstream stream;
            stream.open(filename.c_str(), std::ios::in | std::ios::binary);
            Ogre::DataStreamPtr data(new Ogre::FileStreamDataStream(&stream, false));
            image.load(data, ext);
            success = true;
        } catch (...) {
            RBX::StandardOut::singleton()->print(static_cast<RBX::MessageType>(3), "Failed to load texture '%s'", filename.c_str());
            success = false;
        }
    }
    }
    return success;
}
