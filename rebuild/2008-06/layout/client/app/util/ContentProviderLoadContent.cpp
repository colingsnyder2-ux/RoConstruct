// =============================================================================
// ContentProvider__ContentProviderLoadContent.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/ContentProvider__ContentProviderLoadContent.cpp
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

#include "util/NativeContentProvider.h"
#include "util/ImageContent.h"
#include "util/Http.h"
#include <algorithm>

namespace RBX
{
ContentProvider::CachedContent* ContentProvider::loadContent(ContentId id, int mode, const RequestCallback* callback) {
    if (id.isNull()) return NULL;
    {
        boost::mutex::scoped_lock lock(contentCacheMutex);
        std::map<ContentId,CachedContent>::iterator found = contentCache.find(id);
        if (found != contentCache.end()) return &found->second;
    }
    if (id.isAsset()) {
        boost::shared_ptr<const std::string> filename(new std::string(findAsset(id)));
        if (filename->empty()) return NULL;
        boost::mutex::scoped_lock lock(contentCacheMutex);
        CachedContent& content = contentCache[id];
        content.filename = filename;
        return &content;
    } else {
        boost::shared_ptr<const std::string> filename(new std::string(findHashFile(id)));
        if (!filename->empty()) {
            boost::mutex::scoped_lock lock(contentCacheMutex);
            CachedContent& content = contentCache[id];
            content.filename = filename;
            return &content;
        }
    }
    if (id.isHttp()) {
        switch(mode) {
        case 1: {
            boost::mutex::scoped_lock lock(requestSync);
            if (!isUrlBad(id.c_str())) {
                std::list<ContentRequest>::iterator found = std::find(requestQueue.begin(),requestQueue.end(),id);
                if (found == requestQueue.end()) {
                    requestQueue.push_back(ContentRequest());
                    ContentRequest& request = requestQueue.back();
                    request.id = id;
                    if (callback) request.callbacks.push_back(*callback);
                } else if (callback) {
                    found->callbacks.push_back(*callback);
                }
            }
            requestProcessor->wake();
            break;
        }
        case 2: {
            boost::shared_ptr<std::string> text(new std::string);
            try {
                Http(id.toString()).get(*text);
            } catch (std::exception&) {
                boost::mutex::scoped_lock lock(requestSync);
                {
                    FailedUrl failed(id.c_str());
                    failedUrls.push_front(failed);
                }
                throw;
            }
            boost::mutex::scoped_lock lock(contentCacheMutex);
            CachedContent& content = contentCache[id];
            content.data = text;
            return &content;
        }
        }
    }
    return NULL;
}
}
