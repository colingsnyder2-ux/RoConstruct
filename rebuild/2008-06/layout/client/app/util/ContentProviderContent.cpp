// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/NativeContentProvider.h"
#include "util/ImageContent.h"
#include "util/Http.h"
#include <atlpath.h>
#include "util/FileSystem.h"
#include "util/MD5Hasher2008.h"
#include "util/ContentProvider.h"

namespace RBX
{
	ContentProvider::CachedContent* ContentProvider::loadContent(
	    ContentId id, int mode, const RequestCallback* callback)
	{
		if (id.isNull())
			return NULL;
		{
			boost::mutex::scoped_lock lock(contentCacheMutex);
			std::map<ContentId, CachedContent>::iterator found = contentCache.find(id);
			if (found != contentCache.end())
				return &found->second;
		}
		if (id.isAsset())
		{
			boost::shared_ptr<const std::string> filename(new std::string(findAsset(id)));
			if (filename->empty())
				return NULL;
			boost::mutex::scoped_lock lock(contentCacheMutex);
			CachedContent& content = contentCache[id];
			content.filename = filename;
			return &content;
		}
		else
		{
			boost::shared_ptr<const std::string> filename(new std::string(findHashFile(id)));
			if (!filename->empty())
			{
				boost::mutex::scoped_lock lock(contentCacheMutex);
				CachedContent& content = contentCache[id];
				content.filename = filename;
				return &content;
			}
		}
		if (id.isHttp())
		{
			switch (mode)
			{
			case 1: {
				boost::mutex::scoped_lock lock(requestSync);
				if (!isUrlBad(id.c_str()))
				{
					std::list<ContentRequest>::iterator found = std::find(requestQueue.begin(), requestQueue.end(), id);
					if (found == requestQueue.end())
					{
						requestQueue.push_back(ContentRequest());
						ContentRequest& request = requestQueue.back();
						request.id = id;
						if (callback)
							request.callbacks.push_back(*callback);
					}
					else if (callback)
					{
						found->callbacks.push_back(*callback);
					}
				}
				requestProcessor->wake();
				break;
			}
			case 2: {
				boost::shared_ptr<std::string> text(new std::string);
				try
				{
					Http(id.toString()).get(*text);
				}
				catch (std::exception&)
				{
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

template std::_List_nod<RBX::ContentProvider::FailedUrl, std::allocator<RBX::ContentProvider::FailedUrl> >::_Node* std::
    list<RBX::ContentProvider::FailedUrl, std::allocator<RBX::ContentProvider::FailedUrl> >::_Buynode(
        std::_List_nod<RBX::ContentProvider::FailedUrl, std::allocator<RBX::ContentProvider::FailedUrl> >::_Node*,
        std::_List_nod<RBX::ContentProvider::FailedUrl, std::allocator<RBX::ContentProvider::FailedUrl> >::_Node*,
        RBX::ContentProvider::FailedUrl const&);

namespace RBX
{
	static ATL::CPath getLocalCachePath(bool createPath)
	{
		ATL::CPath path;
		if (createPath)
		{
			static std::string cached = FileSystem::getCacheDirectory(true);
			path.m_strPath = cached.c_str();
		}
		else
		{
			static std::string cached = FileSystem::getCacheDirectory(false);
			path.m_strPath = cached.c_str();
		}
		return path;
	}

	ContentId ContentProvider::readContent(const char* id, std::istream& stream, unsigned long dataLength)
	{
		ContentId result(id);

		if (hasContent(result))
		{
			stream.clear();
			stream.seekg(dataLength, std::ios_base::cur);
		}
		else
		{
			ATL::CPath filePath = getLocalCachePath(true);
			filePath.Append(result.c_str());

			std::ofstream content;
			content.open(filePath, std::ios_base::out | std::ios_base::binary);

			for (; dataLength > 0; --dataLength)
			{
				char data;
				stream.get(data);
				content << data;
			}
		}

		return result;
	}

	MD5HasherImpl::MD5HasherImpl() : hProv(NULL), hHash(NULL), result()
	{
		if (!CryptAcquireContextA(&hProv, NULL, NULL, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT))
		{
			StandardOut::singleton()->print(
			    MESSAGE_ERROR, "Error during CryptAcquireContext. GetLastError = %d", GetLastError());
		}

		if (!CryptCreateHash(hProv, CALG_MD5, NULL, NULL, &hHash))
		{
			StandardOut::singleton()->print(
			    MESSAGE_ERROR, "Error during CryptCreateHash. GetLastError = %d", GetLastError());
		}
	}

	void MD5HasherImpl::addData(const char* data, size_t nBytes)
	{
		if (!CryptHashData(hHash, (const BYTE*)data, (DWORD)nBytes, 0))
		{
			StandardOut::singleton()->print(
			    MESSAGE_ERROR, "Error during CryptHashData. GetLastError = %d", GetLastError());
		}
	}

	void MD5HasherImpl::addData(const std::string& data)
	{
		if (!CryptHashData(hHash, (const BYTE*)data.c_str(), (DWORD)data.length(), 0))
		{
			StandardOut::singleton()->print(
			    MESSAGE_ERROR, "Error during CryptHashData. GetLastError = %d", GetLastError());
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
		} while (data.gcount() > 0);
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
				StandardOut::singleton()->print(
				    MESSAGE_ERROR, "Error during CryptGetHashParam. GetLastError = %d", GetLastError());
			}

			char* hashValue = new char[hashSize];
			if (!CryptGetHashParam(hHash, HP_HASHVAL, (BYTE*)hashValue, &hashSize, 0))
			{
				StandardOut::singleton()->print(
				    MESSAGE_ERROR, "Error during CryptGetHashParam. GetLastError = %d", GetLastError());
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

namespace RBX
{
	ContentRequest::ContentRequest(const ContentRequest& other) : id(other.id), callbacks(other.callbacks) {}

	ContentRequest::ContentRequest() {}

}

namespace RBX
{

	// AFX_MANAGE_STATE). INFERRED name after the 2007 client ContentProvider::clearFileCache (a free function here, like
	void clearFileCache()
	{
		ATL::CPath path = getLocalCachePath(false);
		if (path.m_strPath != "")
		{
			WIN32_FIND_DATA FindFileData;
			HANDLE hFind = FindFirstFile(path.m_strPath + "*.*", &FindFileData);
			if (hFind != INVALID_HANDLE_VALUE)
			{
				do
				{
					if (!(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
						DeleteFile(path.m_strPath + FindFileData.cFileName);
				} while (FindNextFile(hFind, &FindFileData));
			}
		}
	}

	ContentId registerImageContent(std::istream& content, const Name& mimeType)
	{
		ContentId id;
		{
			boost::scoped_ptr<MD5Hasher> hasher(MD5Hasher::create());
			hasher->addData(content);
			id = ContentId(hasher->toString(), mimeType);
		}
		ATL::CPath filePath = getLocalCachePath(true);
		filePath.Append(id.c_str());
		if (!filePath.FileExists())
		{
			std::ofstream output(filePath, std::ios::binary | std::ios::out);
			content.clear();
			content.seekg(0, std::ios::beg);
			do
			{
				char buffer[1024];
				content.read(buffer, sizeof(buffer));
				output.write(buffer, content.gcount());
			} while (content.gcount() > 0);
		}
		return id;
	}

	std::string findHashFile(ContentId contentId)
	{
		ATL::CPath cachePath = getLocalCachePath(true);
		ATL::CPath filePath = cachePath;
		filePath.Append(contentId.c_str());
		if (!filePath.FileExists())
			return "";
		return std::string(filePath);
	}

	namespace LDraw2Lua
	{
		std::string originalAssetFolder();
	}

	std::string findAsset(ContentId contentId)
	{
		const char* suffix = contentId.c_str();
		suffix += 11;
		typedef std::string(__cdecl * Append)(const std::string&, const char*);
		Append append = &std::operator+ <char, std::char_traits<char>, std::allocator<char> >;
		ATL::CPath path(append(LDraw2Lua::originalAssetFolder(), suffix).c_str());
		if (!path.FileExists())
			return "";
		return std::string(path);
	}
}

template class boost::scoped_ptr<RBX::MD5Hasher>;
