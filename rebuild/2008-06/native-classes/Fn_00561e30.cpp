// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// hand-written: 00561e30 ContentProvider::getFile as its own unit (from ContentProviderGetFile.cpp, no /D_AFXDLL)
#include "util/NativeContentProvider.h"
#include <G3D/format.h>
#include <stdexcept>

namespace RBX {
std::string ContentProvider::getFile(ContentId ticket)
{
    CachedContent* content = loadContent(ticket, /* SyncHttpRequest */ 2, 0);
    if (content && registerFile(content))
        return *content->filename;
    throw std::runtime_error(G3D::format("Unable to load %s", ticket.c_str()));
}
}
