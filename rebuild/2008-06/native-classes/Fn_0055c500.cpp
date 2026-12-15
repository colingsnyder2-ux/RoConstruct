// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0055c500 hand-written: autopack (body of ?fromAssets@ContentId@RBX@@SA?AV12@ABV?$basic_string@DU?$cha from ContentProvider.cpp)
#include "util/NativeContentProvider.h"
#include <fstream>
#include <sstream>
#include "util/Name.h"
#include "util/Http.h"
#include "util/standardout.h"
#include <algorithm>
#include <G3D/format.h>
#include <stdexcept>
#include "v8xml/XmlSerializer.h"
#include "v8xml/SerializerV2.h"
#include <boost/scoped_ptr.hpp>
#include <istream>
#include "util/ImageContent.h"
#include "util/ContentProvider.h"
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include <boost/iostreams/copy.hpp>
#include "util/ContentRequest.h"
#include "util/StandardOut.h"
#include <string>
#include <typeinfo>

namespace RBX {
ContentId ContentId::fromAssets(const std::string& filePath) {
 return fromAssets(filePath.c_str());
}
}
