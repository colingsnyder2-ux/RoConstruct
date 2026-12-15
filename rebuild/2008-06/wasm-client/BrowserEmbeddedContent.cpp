// Browser cache for XML-embedded 2008 content. IDs retain the recovered MD5
// and MIME behavior; bytes live in memory instead of an ATL disk cache.
#include "util/ContentProvider.h"
#include <G3D/Crypto.h>
#include <map>
#include <sstream>
#include <iterator>

namespace RBX
{
	class BrowserMD5Hasher : public MD5Hasher
	{
		std::string data;
		std::string digest;

	public:
		void addData(const char* bytes, size_t size) { data.append(bytes, size); }
		void addData(const std::string& bytes) { data.append(bytes); }
		void addData(std::istream& stream)
		{
			data.append(std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>());
		}
		std::string toString()		{
			c_str();
			return digest;
		}
		const char* c_str()
		{
			if (digest.empty())
			{
				G3D::Crypto crypto;
				G3D::MD5Hash hash = crypto.md5(data.data(), data.size());
				static const char hex[] = "0123456789abcdef";
				for (int i = 0; i < 16; ++i)
				{
					digest += hex[hash[i] >> 4];
					digest += hex[hash[i] & 15];
				}
			}
			return digest.c_str();
		}
	};

	MD5Hasher* MD5Hasher::create()
	{
		return new BrowserMD5Hasher();
	}

	static std::map<ContentId, boost::shared_ptr<const std::string> > embeddedContent;
	static boost::mutex embeddedContentMutex;

	void cacheBrowserEmbeddedContent(const ContentId& id, const boost::shared_ptr<const std::string>& data)
	{
		boost::mutex::scoped_lock lock(embeddedContentMutex);
		embeddedContent[id] = data;
	}

	boost::shared_ptr<const std::string> getBrowserEmbeddedContent(const ContentId& id)
	{
		boost::mutex::scoped_lock lock(embeddedContentMutex);
		std::map<ContentId, boost::shared_ptr<const std::string> >::const_iterator found = embeddedContent.find(id);
		return found == embeddedContent.end() ? boost::shared_ptr<const std::string>() : found->second;
	}

	ContentId ContentProvider::registerContent(std::istream& stream, const Name& mimeType)
	{
		std::string data((std::istreambuf_iterator<char>(stream)), std::istreambuf_iterator<char>());
		boost::scoped_ptr<MD5Hasher> hasher(MD5Hasher::create());
		hasher->addData(data);
		ContentId id(hasher->toString(), mimeType);
		boost::shared_ptr<const std::string> bytes(new std::string(data));
		cacheBrowserEmbeddedContent(id, bytes);
		stream.clear();
		stream.seekg(0, std::ios::beg);
		return id;
	}
}
