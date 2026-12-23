// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/NativeContentProvider.h"
#include "util/ImageContent.h"
#include "util/Http.h"
#include <algorithm>
#include "util/standardout.h"
#include <windows.h>
#include <atlbase.h>
#include <atlstr.h>
#include <atlpath.h>
#include <atlutil.h>
#include <fstream>
#include <boost/scoped_ptr.hpp>
#include "util/FileSystem.h"
#include "util/ContentProvider.h"
#include "util/MD5Hasher2008.h"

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

template std::_List_nod<RBX::ContentProvider::FailedUrl,std::allocator<RBX::ContentProvider::FailedUrl> >::_Node * std::list<RBX::ContentProvider::FailedUrl,std::allocator<RBX::ContentProvider::FailedUrl> >::_Buynode(
	std::_List_nod<RBX::ContentProvider::FailedUrl,std::allocator<RBX::ContentProvider::FailedUrl> >::_Node *,
	std::_List_nod<RBX::ContentProvider::FailedUrl,std::allocator<RBX::ContentProvider::FailedUrl> >::_Node *,
	RBX::ContentProvider::FailedUrl const &);

namespace RBX
{
static ATL::CPath getLocalCachePath(bool createPath)
{
    ATL::CPath path;
    if (createPath) {
        static std::string cached = FileSystem::getCacheDirectory(true);
        path.m_strPath = cached.c_str();
    } else {
        static std::string cached = FileSystem::getCacheDirectory(false);
        path.m_strPath = cached.c_str();
    }
    return path;
}

ContentId ContentProvider::readContent(const char* id, std::istream& stream, unsigned long dataLength)
{
    ContentId result(id);

    if (hasContent(result)) {
        stream.clear();
        stream.seekg(dataLength, std::ios_base::cur);
    } else {
        ATL::CPath filePath = getLocalCachePath(true);
        filePath.Append(result.c_str());

        std::ofstream content;
        content.open(filePath, std::ios_base::out | std::ios_base::binary);

        for (; dataLength > 0; --dataLength) {
            char data;
            stream.get(data);
            content << data;
        }
    }

    return result;
}
}

namespace RBX
{
	MD5HasherImpl::MD5HasherImpl()
		: hProv(NULL),
		  hHash(NULL),
		  result()
	{
		if (!CryptAcquireContextA(&hProv, NULL, NULL, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT))
		{
			StandardOut::singleton()->print(MESSAGE_ERROR, "Error during CryptAcquireContext. GetLastError = %d", GetLastError());
		}

		if (!CryptCreateHash(hProv, CALG_MD5, NULL, NULL, &hHash))
		{
			StandardOut::singleton()->print(MESSAGE_ERROR, "Error during CryptCreateHash. GetLastError = %d", GetLastError());
		}
	}

	void MD5HasherImpl::addData(const char* data, size_t nBytes)
	{
		if (!CryptHashData(hHash, (const BYTE*)data, (DWORD)nBytes, 0))
		{
			StandardOut::singleton()->print(MESSAGE_ERROR, "Error during CryptHashData. GetLastError = %d", GetLastError());
		}
	}

	void MD5HasherImpl::addData(const std::string& data)
	{
		if (!CryptHashData(hHash, (const BYTE*)data.c_str(), (DWORD)data.length(), 0))
		{
			StandardOut::singleton()->print(MESSAGE_ERROR, "Error during CryptHashData. GetLastError = %d", GetLastError());
		}
	}

	void MD5HasherImpl::addData(std::istream& data)
	{
		data.clear();
		data.seekg(0, std::ios_base::beg);

		char buffer[1024];
		do
		{
			data.read(buffer, sizeof(buffer));
			addData(buffer, data.gcount());
		}
		while (data.gcount() > 0);
	}

	std::string MD5HasherImpl::toString()
	{
		c_str();
		return result;
	}

	const char* MD5HasherImpl::c_str()
	{
		if (result.size() == 0)
		{
			DWORD hashSize;
			DWORD hashSizeLen = sizeof(DWORD);
			if (!CryptGetHashParam(hHash, HP_HASHSIZE, (BYTE*)&hashSize, &hashSizeLen, 0))
			{
				StandardOut::singleton()->print(MESSAGE_ERROR, "Error during CryptGetHashParam. GetLastError = %d", GetLastError());
			}

			char* hashValue = new char[hashSize];
			if (!CryptGetHashParam(hHash, HP_HASHVAL, (BYTE*)hashValue, &hashSize, 0))
			{
				StandardOut::singleton()->print(MESSAGE_ERROR, "Error during CryptGetHashParam. GetLastError = %d", GetLastError());
			}

			for (DWORD i = 0; i < hashSize; ++i)
			{
				ATL::CString temp;
				temp.Format("%02x", (unsigned char)hashValue[i]);
				result += temp.GetString();
			}

			delete[] hashValue;
		}

		return result.c_str();
	}

	MD5Hasher* MD5Hasher::create()
	{
		return new MD5HasherImpl();
	}
}
