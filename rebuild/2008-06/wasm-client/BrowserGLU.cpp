// GLU mipmap builders for the Ogre 1.4.5 GL RenderSystem (OgreGLHardwarePixelBuffer::upload software-mipmap path,
// OgreGLRenderSystem error strings). On Windows these come from glu32.dll, which is SGI GLU (libutil/mipmap.c):
// the image is unpacked through the GL_UNPACK_* state into a tight buffer, each level is the 2x2 box filter
// (a+b+c+d+2)/4 of the previous one (two-texel average once a side reaches 1), and every level is uploaded with
// glTexImage{1,2}D at unpack alignment 1. The calls route to gl4es like the rest of the RenderSystem.
// Scope: byte-per-component formats (all Ogre passes here: UNSIGNED_BYTE / UNSIGNED_INT_8_8_8_8(_REV)) with
// power-of-two sizes (Ogre rounds to PO2 first); anything else returns GLU_INVALID_ENUM / GLU_INVALID_VALUE.
#include "gl4es_routing.h"
#include <GL/gl.h>
#include <cstring>
#include <vector>

#ifndef GLU_INVALID_ENUM
#define GLU_INVALID_ENUM 100900
#define GLU_INVALID_VALUE 100901
#define GLU_OUT_OF_MEMORY 100902
#endif
#ifndef GL_UNSIGNED_INT_8_8_8_8
#define GL_UNSIGNED_INT_8_8_8_8 0x8035
#define GL_UNSIGNED_INT_8_8_8_8_REV 0x8367
#endif
#ifndef GL_BGR
#define GL_BGR 0x80E0
#define GL_BGRA 0x80E1
#endif

namespace {

int componentsOf(GLenum format) {
	switch (format) {
	case GL_RGBA: case GL_BGRA: return 4;
	case GL_RGB: case GL_BGR: return 3;
	case GL_LUMINANCE_ALPHA: return 2;
	case GL_LUMINANCE: case GL_ALPHA: case GL_RED: case GL_GREEN: case GL_BLUE: case GL_INTENSITY: return 1;
	default: return 0;
	}
}

// Bytes per pixel for the byte-component types this builder handles; 0 for anything else.
int pixelBytes(GLenum format, GLenum type) {
	int n = componentsOf(format);
	if (!n) return 0;
	if (type == GL_UNSIGNED_BYTE || type == GL_BYTE) return n;
	if ((type == GL_UNSIGNED_INT_8_8_8_8 || type == GL_UNSIGNED_INT_8_8_8_8_REV) && n == 4) return 4;
	return 0;
}

bool powerOfTwo(GLsizei v) { return v > 0 && (v & (v - 1)) == 0; }

// One mip level down (SGI halveImage_ubyte / halve1Dimage_ubyte on a tight buffer).
void halve(const unsigned char* in, int width, int height, int bpp, unsigned char* out) {
	if (width == 1 || height == 1) {
		int n = (width == 1) ? height : width;
		for (int i = 0; i < n / 2; ++i)
			for (int k = 0; k < bpp; ++k)
				out[i * bpp + k] = (unsigned char)((in[2 * i * bpp + k] + in[(2 * i + 1) * bpp + k]) / 2);
		return;
	}
	int row = width * bpp;
	for (int y = 0; y < height / 2; ++y)
		for (int x = 0; x < width / 2; ++x)
			for (int k = 0; k < bpp; ++k) {
				const unsigned char* t = in + 2 * y * row + 2 * x * bpp + k;
				out[(y * (width / 2) + x) * bpp + k] = (unsigned char)((t[0] + t[bpp] + t[row] + t[row + bpp] + 2) / 4);
			}
}

GLint build(GLenum target, bool oneD, GLint internalFormat, GLsizei width, GLsizei height, GLenum format,
            GLenum type, const void* data) {
	if (width < 1 || height < 1) return GLU_INVALID_VALUE;
	int bpp = pixelBytes(format, type);
	if (!bpp) return GLU_INVALID_ENUM;
	if (!powerOfTwo(width) || !powerOfTwo(height)) return GLU_INVALID_VALUE;

	GLint rowLength = 0, alignment = 4, skipRows = 0, skipPixels = 0;
	glGetIntegerv(GL_UNPACK_ROW_LENGTH, &rowLength);
	glGetIntegerv(GL_UNPACK_ALIGNMENT, &alignment);
	glGetIntegerv(GL_UNPACK_SKIP_ROWS, &skipRows);
	glGetIntegerv(GL_UNPACK_SKIP_PIXELS, &skipPixels);
	int groups = rowLength > 0 ? rowLength : width;
	int stride = groups * bpp;
	if (alignment > 1 && stride % alignment) stride += alignment - stride % alignment;

	std::vector<unsigned char> level((size_t)width * height * bpp);
	const unsigned char* src = static_cast<const unsigned char*>(data);
	for (int y = 0; y < height; ++y)
		std::memcpy(&level[(size_t)y * width * bpp], src + (size_t)(y + skipRows) * stride + (size_t)skipPixels * bpp,
		            (size_t)width * bpp);

	glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glPixelStorei(GL_UNPACK_SKIP_ROWS, 0);
	glPixelStorei(GL_UNPACK_SKIP_PIXELS, 0);
	std::vector<unsigned char> next;
	for (int lod = 0;; ++lod) {
		if (oneD)
			glTexImage1D(target, lod, internalFormat, width, 0, format, type, &level[0]);
		else
			glTexImage2D(target, lod, internalFormat, width, height, 0, format, type, &level[0]);
		if (width == 1 && height == 1) break;
		int nw = width > 1 ? width / 2 : 1, nh = height > 1 ? height / 2 : 1;
		next.resize((size_t)nw * nh * bpp);
		halve(&level[0], width, height, bpp, &next[0]);
		level.swap(next);
		width = nw;
		height = nh;
	}
	glPixelStorei(GL_UNPACK_ROW_LENGTH, rowLength);
	glPixelStorei(GL_UNPACK_ALIGNMENT, alignment);
	glPixelStorei(GL_UNPACK_SKIP_ROWS, skipRows);
	glPixelStorei(GL_UNPACK_SKIP_PIXELS, skipPixels);
	return 0;
}

} // namespace

extern "C" {
GLint gluBuild2DMipmaps(GLenum target, GLint internalFormat, GLsizei width, GLsizei height, GLenum format,
                        GLenum type, const void* data) {
	return build(target, false, internalFormat, width, height, format, type, data);
}
GLint gluBuild1DMipmaps(GLenum target, GLint internalFormat, GLsizei width, GLenum format, GLenum type,
                        const void* data) {
	return build(target, true, internalFormat, width, 1, format, type, data);
}
// SGI GLU libutil/error.c strings for the codes Ogre's GLRenderSystem::getErrorDescription passes.
const GLubyte* gluErrorString(GLenum code) {
	const char* s;
	switch (code) {
	case GL_NO_ERROR: s = "no error"; break;
	case GL_INVALID_ENUM: s = "invalid enumerant"; break;
	case GL_INVALID_VALUE: s = "invalid value"; break;
	case GL_INVALID_OPERATION: s = "invalid operation"; break;
	case GL_STACK_OVERFLOW: s = "stack overflow"; break;
	case GL_STACK_UNDERFLOW: s = "stack underflow"; break;
	case GL_OUT_OF_MEMORY: s = "out of memory"; break;
	case GLU_INVALID_ENUM: s = "invalid enumerant"; break;
	case GLU_INVALID_VALUE: s = "invalid value"; break;
	case GLU_OUT_OF_MEMORY: s = "out of memory"; break;
	default: s = 0; break;
	}
	return reinterpret_cast<const GLubyte*>(s);
}
}
