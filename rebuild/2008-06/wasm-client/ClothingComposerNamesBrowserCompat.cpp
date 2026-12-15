// Name bridges for the 2008 clothing composer 005ef840 (Unit_005ef840.cpp, named migrateAtlas there).
// The recovered units disagree on inferred names for the same 2008 bodies; these forward each name to its body:
//   composeClothingTexture (ViewNewPartMaterial.cpp caller 004eb56c/004eb71e) -> migrateAtlas 005ef840
//   compareFiles  -> RBX::isCachedFileCurrent 005ef7a0 (CachedFileCheck.cpp)
//   rotatedPaste  -> G3D::rotateAndPasteSubImage 0050e280 (Unit_0050eef0.cpp; src is read-only there)
//   rotateRegion  -> G3D::smoothRegion 0050eef0
//   G3D::setPixel -> same body as Unit_0050eef0.cpp's file-static setPixel (inlined in the original).
#include <G3D/GImage.h>
#include <util/Name.h>
#include <string>

std::string migrateAtlas(std::string filename, const RBX::Name& mime, bool, float scale);
namespace RBX { bool isCachedFileCurrent(const std::string& cachedFile, const std::string& sourceFile); }
namespace G3D {
bool rotateAndPasteSubImage(GImage& dest, GImage& src, int destX, int destY, int srcX, int srcY, int srcWidth, int srcHeight, int rotation);
void smoothRegion(GImage& image, int x, int y, int w, int h, int size);
void setPixel(GImage& image, int x, int y, Color4uint8 value) { *((Color4uint8*)image.byte() + x + y * image.width) = value; }
}

std::string composeClothingTexture(std::string filename, const RBX::Name& mime, bool flag, float scale) { return migrateAtlas(filename, mime, flag, scale); }
bool compareFiles(const std::string& a, const std::string& b) { return RBX::isCachedFileCurrent(a, b); }
bool rotatedPaste(G3D::GImage& dest, const G3D::GImage& src, int a, int b, int c, int d, int e, int f, int g) { return G3D::rotateAndPasteSubImage(dest, const_cast<G3D::GImage&>(src), a, b, c, d, e, f, g); }
void rotateRegion(G3D::GImage& image, int a, int b, int c, int d, int e) { G3D::smoothRegion(image, a, b, c, d, e); }
