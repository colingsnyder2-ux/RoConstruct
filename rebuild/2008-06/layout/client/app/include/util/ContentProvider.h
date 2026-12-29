// ContentProvider.h
// Declares ContentRequest, ContentProvider, HttpRequestType and related types.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#define MD5HASHER_HEADER_DECLARES_CONVERTTOLEGACYHASH
#include "util/ContentId.h"
#include <iosfwd>
#include <string>
#include <boost/function.hpp>
#include <boost/shared_ptr.hpp>

namespace RBX {
enum RequestResult { Waiting, Succeeded, Failed };
typedef boost::function<void(RequestResult, std::istream&)> RequestCallback;
void readContent(RequestCallback, RequestResult, boost::shared_ptr<const std::string>);
} // INFERRED: 2008 ContentProvider stores std::list<ContentRequest> (NativeContentProvider.h, sizeof 0x19c)
#include "util/boost.hpp"
#include "v8tree/Service.h"
#include "v8tree/Instance.h"     // INFERRED: 2008 ContentProvider inherits DescribedNonCreatable<ContentProvider, Instance, sContentProvider>
#include <list>
#include <map>
#include <vector>
#include <boost/date_time.hpp>
#include <boost/scoped_ptr.hpp>

namespace RBX
{
	class Instance;
	extern char sContentProvider[];

#ifndef RBX_CONTENT_REQUEST_DEFINED
#define RBX_CONTENT_REQUEST_DEFINED
	struct ContentRequest // INFERRED: 0x38 bytes (NativeContentProvider.h, 00562530)
	{
		ContentId id;
		std::vector<RequestCallback> callbacks;
		bool operator==(const ContentId& other) const { return id.toString() == other.toString(); }
		ContentRequest(const ContentRequest&);
		ContentRequest();
		~ContentRequest();
	};
#endif

	// INFERRED: 2008 ContentProvider is an Instance service (sizeof 0x19c; NativeContentProvider.h offset asserts)
	class ContentProvider : public DescribedNonCreatable<ContentProvider, Instance, sContentProvider>,
							public Service   // INFERRED: RTTI base array (original ContentProvider lists Service at +304)
	{
	private:
		enum HttpRequestType
		{
			NoHttpRequest,
			AsyncHttpRequest,
			SyncHttpRequest
		};

	public:
		struct CachedContent
		{
			boost::shared_ptr<const std::string> data;
			boost::shared_ptr<const std::string> filename;
		};

		struct FailedUrl
		{
		public:
			std::string url;
			boost::posix_time::ptime expiration;
		  
		public:
			FailedUrl(const char* url);
			bool expired() const;
		};

		boost::mutex requestSync;                          // +0x130
		std::list<ContentRequest> requestQueue;            // +0x138
		std::list<FailedUrl> failedUrls;                   // +0x154
		boost::mutex contentCacheMutex;                    // +0x170
		std::map<ContentId, CachedContent> contentCache;   // +0x178
		boost::scoped_ptr<worker_thread> requestProcessor; // +0x198
	  
	public:   // INFERRED: registry names ??0ContentProvider@RBX@@QAE@XZ 00562c30 / ??1ContentProvider@RBX@@UAE@XZ 00562e60 are public (was private: E/A spellings never bound to the exe symbols)
		ContentProvider();
		virtual ~ContentProvider();

	public:
		static ContentId registerContent(std::istream& content, const Name& mimeType);
		ContentId registerContent(const char*, const Name&);
		void clearFileCache();
		bool isUrlBad(const char* url);
		void load(ContentId id, std::vector<boost::shared_ptr<Instance>>& instances);
		void clearContentCache();
		bool isRequestQueueEmpty();
		bool hasContent(ContentId id);
		boost::shared_ptr<const std::string> requestContentString(ContentId id);
		::RBX::RequestResult requestContentFile(const ContentId& id, std::string& filename)
		{
			::RBX::RequestResult result;
			requestContentFile(id, result, filename);
			return result;
		}
		void requestContentFile(const ContentId& id, ::RBX::RequestResult& result, std::string& filename);
		void requestContent(const ContentId& id, boost::function<void(::RBX::RequestResult, std::istream&)> callback);
		boost::shared_ptr<const std::string> getContentString(const ContentId& id);
		enum RequestResult { RequestResultNested };
		void load(const ContentId& id, boost::function<void(RequestResult, boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > >)> callback);
		std::auto_ptr<std::istream> getContent(ContentId ticket);
		std::string getFile(ContentId ticket);
		std::string getAssetFile(const std::string& filePath);
		static void setAssetFolder(const char* sPath);   // 00560590: no this pointer at the call (InitInstance path)
		std::string assetFolder() const;
		ContentId readContent(const char* id, std::istream& stream, unsigned long dataLength);
		CachedContent* loadContent(ContentId, int, const RequestCallback*);
		worker_thread::work_result processRequests();
	private:
		CachedContent* loadContent(ContentId, HttpRequestType);
		bool registerFile(CachedContent* item);
	  
	public:
		static ContentProvider& singleton()
		{
			static ContentProvider sing;
			return sing;
		}

		static bool isUrl(const std::string&);
		static bool isHttpUrl(const std::string&);
	};

	class MD5Hasher
	{
	public:
		virtual void addData(std::istream& data) = 0;
		virtual void addData(const std::string& data) = 0;
		virtual void addData(const char* data, size_t nBytes) = 0;
		
		virtual std::string toString() = 0;
		virtual const char* c_str() = 0;

	public:
		static MD5Hasher* create();
		// INFERRED: 0055bf20 (called only by TextXmlParser::parse 0058f6c0); donor/2007 MD5Hasher::convertToLegacyHash.
		static std::string convertToLegacyHash(std::string hash);
	};
}

namespace RBX
{
	namespace LDraw2Lua
	{
		std::string originalAssetFolder();
		std::string resolveMapPath(const char* path);
	}
	void clearFileCache();
}

#include <iosfwd>
#include "util/Name.h"

namespace RBX {
class ContentId;
const Name& getMimeType(const char*);
ContentId registerImageContent(std::istream&, const Name&);
std::string findHashFile(ContentId);
std::string findAsset(ContentId);
}
