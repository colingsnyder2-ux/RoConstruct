// =============================================================================
// GImage__G3DGImageFlip2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/GImage__G3DGImageFlip2008.cpp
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

#line 1 ".\\G3Dcpp\\GImage.cpp"
/**
  @file GImage.cpp
  @author Morgan McGuire, morgan@graphics3d.com
  @created 2002-05-27
  @edited  2006-02-10
 */
#include "G3D/platform.h"
#include "G3D/GImage.h"
#include "G3D/debug.h"
#include "G3D/stringutils.h"
#include "G3D/TextInput.h"
#include "G3D/TextOutput.h"
#include "G3D/BinaryInput.h"
#include "G3D/BinaryOutput.h"
#include "G3D/Log.h"

#include "../png/png.h"
#include <sys/stat.h>
#include <assert.h>
#include <sys/types.h>

//////////////////////////////////////////////////////////////////////////////////////////////

namespace G3D
{

void GImage::flipRGBAVertical(
	const uint8*            in,
	uint8*                  out,
	int                     width,
	int                     height) {

	// Allocate a temp row so the operation
	// is still safe if in == out
	uint8* temp = (uint8*)System::malloc(width * 4);
#line 393
	alwaysAssertM(temp != NULL, "Out of memory");

	int oneRow = width * 4;

	// if height is an odd value, don't swap odd middle row
	for (int i = 0; i < height / 2; ++i) {
		int topOff = i * oneRow;
		int botOff = (height - i - 1) * oneRow;
		System::memcpy(temp,         in + topOff, oneRow);
		System::memcpy(out + topOff, in + botOff, oneRow);
		System::memcpy(out + botOff, temp,        oneRow);
	}

	System::free(temp);
}

////////////////////////////////////////////////////////////////////////////////////////

void GImage::convertToRGB() {
	switch(channels) {
	case 1:
		{
			// Spread
			uint8* old = _byte;
			_byte = NULL;
			resize(width, height, 3);
			for (int i = width * height - 1; i >= 0; --i) {
				const uint8  s = old[i];
				Color3uint8& d = ((Color3uint8*)_byte)[i];
				d.r = d.g = d.b = s;
			}
			System::free(old);
		}
		break;

	case 3:
		return;

	case 4:
		// Strip alpha
		{
			Color4uint8* old = (Color4uint8*)_byte;
			_byte = NULL;
			resize(width, height, 3);
			for (int i = width * height - 1; i >= 0; --i) {
				const Color4uint8   s = old[i];
				Color3uint8&        d = ((Color3uint8*)_byte)[i];
				d.r = s.r;
				d.g = s.g;
				d.b = s.b;
			}
			System::free(old);
		}
		break;

	default:
#line 3072
		alwaysAssertM(false, "Bad number of channels in input image");
	}
}

}
