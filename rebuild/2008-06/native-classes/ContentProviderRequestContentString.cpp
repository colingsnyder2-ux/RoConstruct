// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_cp /I{headers}/content-cache-inline
// NOT BYTE-EXACT (478 B vs 417 B: exception-state layout differs; 3 spelling variants tried), same behaviour as the donor, never census.
// 2008-06 native RBX::ContentProvider::requestContentString(ContentId) 00562730 (417 B; hidden shared_ptr result, ret 8). Body after the
// donor tools/openrbx ContentProvider::requestContentString: loadContent(id, 1, 0) 00561980 (mode 1 pushed before the null callback,
// `push 0 / push 1` at 00562755), NULL -> empty result; else under contentCacheMutex (+0x170) a missing `data` is filled by reading
// the cached file (ifstream, binary) into an ostringstream through boost::iostreams::copy (copy_impl 0055f4f0) and `new std::string`.
#include "util/NativeContentProvider.h"
#include <boost/iostreams/copy.hpp>
#include <fstream>
#include <sstream>

namespace RBX {
boost::shared_ptr<const std::string> ContentProvider::requestContentString(ContentId id) {
    CachedContent* content = loadContent(id, 1, NULL);
    if (!content)
        return boost::shared_ptr<const std::string>();

    boost::mutex::scoped_lock lock(contentCacheMutex);
    if (!content->data) {
        std::ifstream stream(content->filename->c_str(), std::ios_base::in | std::ios_base::binary);
        std::ostringstream data;
        boost::iostreams::copy(stream, data);
        content->data.reset(new std::string(data.str()));
    }
    return content->data;
}
}
