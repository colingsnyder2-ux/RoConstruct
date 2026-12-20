// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/variants/g3d-image-2008
// 2008-06 native GImage flip/convert rows at the 2008 binary's line numbers (inactive): upstream tools/libs/g3d-6.09/source/G3Dcpp/GImage.cpp bodies.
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

namespace G3D {

// GImage::flipRGBAVertical and GImage::convertToRGB: duplicates; the linked definitions come from
// the gimage.cpp unit (Unit_0050eef0.obj). Cut 12-13 (owner option a).


}
