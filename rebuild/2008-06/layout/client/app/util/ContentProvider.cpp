// ContentProvider.cpp
// ContentProvider asset/HTTP loading, MD5 hashing, Log output, and NormalId conversions.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Object.inl"
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "util/ContentProvider.h"
#include <boost/bind.hpp>

typedef boost::_bi::bind_t<RBX::worker_thread::work_result,
    boost::_mfi::mf0<RBX::worker_thread::work_result, RBX::ContentProvider>,
    boost::_bi::list1<boost::_bi::value<RBX::ContentProvider*> > > ContentProviderBind;
#include "util/Http.h"
#include "v8xml/SerializerV2.h"
#include <boost/iostreams/copy.hpp>
#include "util/LDrawMapRoot.h"
#include <atlpath.h>
#include "util/FileSystem.h"
#include "util/MD5Hasher.h"

namespace boost
{
	template <>
	template <>
	function0<RBX::worker_thread::work_result, std::allocator<boost::function_base> >::function0(
	    ContentProviderBind target, int) throw()
	    : function_base()
	{
		assign_to(target);
	}
}

namespace RBX
{
	// Orders content ids by their text.
	inline bool operator<(const ContentId& a, const ContentId& b)
	{
		return a.toString() < b.toString();
	}

	// Returns the content's data as a string, reading it from the cached file if needed.
	boost::shared_ptr<const std::string> ContentProvider::getContentString(const ContentId& id)
	{
		CachedContent* content = loadContent(id, 1, NULL);
		if (!content)
			return boost::shared_ptr<const std::string>();
		boost::mutex::scoped_lock lock(contentCacheMutex);
		if (!content->data)
		{
			std::ifstream file(content->filename->c_str(), std::ios::in | std::ios::binary, _SH_DENYNO);
			std::ostringstream data(std::ios::out);
			boost::iostreams::copy(file, data);
			content->data.reset(new std::string(data.str()));
		}
		return content->data;
	}

	bool ContentProvider::hasContent(ContentId id)
	{
		return loadContent(id, 0, 0) != 0;
	}

	// 00562670 (INFERRED name, from iOS 2013 ContentProvider::requestContentFile)

	// Reports whether content is pending, failed or ready, giving its file name when ready.
	void ContentProvider::requestContentFile(const ContentId& id, ::RBX::RequestResult& result, std::string& filename)
	{
		CachedContent* content = loadContent(id, 1, NULL);
		if (!content)
		{
			if (id.isHttp() && !isUrlBad(id.c_str()))
			{
				result = (::RBX::RequestResult)0;
				return;
			}
			result = (::RBX::RequestResult)2;
			return;
		}
		if (!registerFile(content))
		{
			result = (::RBX::RequestResult)2;
			return;
		}
		filename = *content->filename;
		result = (::RBX::RequestResult)1;
	}

	ContentId ContentId::fromAssets(const char* path)
	{
		std::string prefix("rbxasset://");
		return ContentId(prefix + path);
	}

	// Worker step that downloads the next queued request and runs its callbacks.
	worker_thread::work_result ContentProvider::processRequests()
	{
		ContentRequest request;
		{
			boost::mutex::scoped_lock lock(requestSync);
			if (requestQueue.empty())
				return worker_thread::done;
			request = requestQueue.front();
		}
		boost::shared_ptr<std::string> text(new std::string);
		::RBX::RequestResult result;
		try
		{
			try
			{
				Http(request.id.toString()).get(*text);
				result = Succeeded;
			}
			catch (std::exception&)
			{
				result = Failed;
				boost::mutex::scoped_lock lock(requestSync);
				{
					FailedUrl failed(request.id.c_str());
					failedUrls.push_front(failed);
				}
				throw;
			}
			boost::mutex::scoped_lock lock(contentCacheMutex);
			contentCache[request.id].data = text;
		}
		catch (std::exception& error)
		{
			StandardOut::singleton()->print(
			    MESSAGE_ERROR, "Content failed for %s because %s", request.id.c_str(), error.what());
		}
		std::for_each(
		    request.callbacks.begin(), request.callbacks.end(), boost::bind(&::RBX::readContent, _1, result, text));
		boost::mutex::scoped_lock lock(requestSync);
		requestQueue.erase(requestQueue.begin());
		return worker_thread::more;
	}
	template <>
	Reflection::ClassDescriptor& Reflection::Described<ContentProvider, sContentProvider,
	    NonFactoryProduct<Instance, sContentProvider> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), sContentProvider);
		return descriptor;
	}
	ContentProvider::ContentProvider()
	{
		requestProcessor.reset(new worker_thread(boost::bind(&ContentProvider::processRequests, this), "rbx_content"));
	}
	ContentProvider::~ContentProvider()
	{
		requestProcessor->join();
	}

	ContentProvider::FailedUrl::FailedUrl(const char* value)
	    : url(value), expiration(boost::posix_time::second_clock::local_time() + boost::posix_time::minutes(5))
	{
	}

	// True if the URL failed recently; also drops expired failure entries.
	bool ContentProvider::isUrlBad(const char* url)
	{
		boost::mutex::scoped_lock lock(requestSync);
		std::list<FailedUrl>::iterator end = failedUrls.end();
		std::list<FailedUrl>::iterator iter = failedUrls.begin();
		for (; iter != end; iter++)
		{
			if (boost::posix_time::second_clock::local_time() >= iter->expiration)
			{
				failedUrls.erase(iter, end);
				return false;
			}
			else if (iter->url == url)
			{
				return true;
			}
		}
		return false;
	}

	// Loads content synchronously and returns a file path for it, throwing on failure.
	std::string ContentProvider::getFile(ContentId ticket)
	{
		CachedContent* content = loadContent(ticket, /* SyncHttpRequest */ 2, 0);
		if (content && registerFile(content))
			return *content->filename;
		throw std::runtime_error(G3D::format("Unable to load %s", ticket.c_str()));
	}

	// Parses the content as an XML model and loads its instances.
	void ContentProvider::load(ContentId id, std::vector<boost::shared_ptr<Instance> >& instances)
	{
		boost::scoped_ptr<std::istream> stream(getContent(id));
		TextXmlParser machine(stream->rdbuf());
		boost::scoped_ptr<XmlElement> root(machine.parse());
		SerializerV2().loadInstances(root.get(), instances);
	}

	// Makes sure a cached item has a file on disk, writing its data out by hash.
	bool ContentProvider::registerFile(CachedContent* item)
	{
		CachedContent temp;
		{
			boost::mutex::scoped_lock lock(contentCacheMutex);
			temp = *item;
		}
		if (!temp.filename)
		{
			std::istringstream stream(*temp.data);
			ContentId hash = registerImageContent(stream, Name::getNullName());
			std::string filename = findHashFile(hash);
			if (filename.empty())
				return false;
			temp.filename.reset(new std::string(filename));
			boost::mutex::scoped_lock lock(contentCacheMutex);
			*item = temp;
		}
		return true;
	}

	boost::shared_ptr<const std::string> ContentProvider::requestContentString(ContentId id)
	{
		CachedContent* content = loadContent(id, 1, NULL);
		if (!content)
			return boost::shared_ptr<const std::string>();

		boost::mutex::scoped_lock lock(contentCacheMutex);
		if (!content->data)
		{
			std::ifstream stream(content->filename->c_str(), std::ios_base::in | std::ios_base::binary);
			std::ostringstream data;
			boost::iostreams::copy(stream, data);
			content->data.reset(new std::string(data.str()));
		}
		return content->data;
	}

	// Calls a content callback with the data as a stream and logs any exception.
	void readContent(RequestCallback callback, RequestResult result, boost::shared_ptr<const std::string> text)
	{
		try
		{
			std::istringstream input(*text);
			callback(result, input);
		}
		catch (std::exception& error)
		{
			StandardOut::singleton()->print(MESSAGE_ERROR, "ContentProvider callback exception: %s", error.what());
		}
	}

	namespace LDraw2Lua
	{
		extern boost::once_flag assetFolderOnce;
		extern std::string assetFolder;
		void initializeAssetFolder();

		std::string originalAssetFolder()
		{
			boost::call_once(&initializeAssetFolder, assetFolderOnce);
			return assetFolder;
		}

		// Returns the full path of a file under the asset folder.
		std::string resolveMapPath(const char* path)
		{
			typedef std::string(__cdecl * Append)(const std::string&, const char*);
			Append append = &std::operator+ <char, std::char_traits<char>, std::allocator<char> >;
			return static_cast<const std::string&>(append(originalAssetFolder(), path));
		}
	}
}

// Requests content and calls back immediately if cached, otherwise once it arrives.
void RBX::ContentProvider::requestContent(
    const ContentId& id, boost::function<void(::RBX::RequestResult, std::istream&)> callback)
{
	CachedContent* content = loadContent(id, 1, &callback);
	if (content)
	{
		if (content->data)
		{
			callback((::RBX::RequestResult)1,
			    static_cast<std::istream&>(std::istringstream(*content->data, std::ios_base::in)));
		}
		else
		{
			callback((::RBX::RequestResult)1,
			    static_cast<std::istream&>(
			        std::ifstream(content->filename->c_str(), std::ios_base::in | std::ios_base::binary, _SH_DENYNO)));
		}
	}
}

// True for strings starting with http or https.
bool RBX::ContentProvider::isUrl(const std::string& value)
{
	if (value.find("http://") == 0)
		return true;
	bool https = value.find("https://") == 0;
	return https;
}

namespace RBX
{
	// Converts an MD5 hex string to the old form that drops leading zeros in each byte.
	std::string MD5Hasher::convertToLegacyHash(std::string hash)
	{
		std::string result;
		for (int i = 0; i < 32; i += 2)
		{
			if (hash[i] != '0')
				result += hash[i];
			result += hash[i + 1];
		}
		return result;
	}

	// Returns a stream over the content, from memory or from its cached file.
	std::auto_ptr<std::istream> ContentProvider::getContent(ContentId id)
	{
		CachedContent* content = loadContent(id, 2, 0);
		if (!content)
			throw std::runtime_error(G3D::format("Unable to load %s", id.c_str()));
		if (content->data)
			return std::auto_ptr<std::istream>(new std::istringstream(*content->data, std::ios::in));
		return std::auto_ptr<std::istream>(
		    new std::ifstream(content->filename->c_str(), std::ios::in | std::ios::binary));
	}

	ContentId ContentId::fromAssets(const std::string& filePath)
	{
		return fromAssets(filePath.c_str());
	}

	namespace LDraw2Lua
	{
		std::auto_ptr<LDraw2RobloxMapRoot> currentMap;
		boost::once_flag assetFolderOnce = BOOST_ONCE_INIT;
		std::string assetFolder;

		// Sets the asset folder to Roblox content under the common application data path.
		void initializeAssetFolder()
		{
			char path[MAX_PATH];
			if (SHGetFolderPathAndSubDirA(NULL, CSIDL_COMMON_APPDATA, NULL, 0, "Roblox\\content\\", path) == S_OK)
				assetFolder = path;
			else
				StandardOut::singleton()->print(MESSAGE_WARNING, "Failed to get asset folder from registry");
		}
	}

	// Looks up content in the cache, or loads it from asset, file or web as the mode asks.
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
				case 1:
				{
					boost::mutex::scoped_lock lock(requestSync);
					if (!isUrlBad(id.c_str()))
					{
						std::list<ContentRequest>::iterator found =
						    std::find(requestQueue.begin(), requestQueue.end(), id);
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
				case 2:
				{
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

	// Returns the cache directory, optionally creating it.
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

	// Reads embedded content from a stream into the cache file, skipping it if already present.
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

	// Opens a Windows crypto provider and creates an MD5 hash.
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

	// Adds a byte buffer to the hash.
	void MD5HasherImpl::addData(const char* data, size_t nBytes)
	{
		if (!CryptHashData(hHash, (const BYTE*)data, (DWORD)nBytes, 0))
		{
			StandardOut::singleton()->print(
			    MESSAGE_ERROR, "Error during CryptHashData. GetLastError = %d", GetLastError());
		}
	}

	// Adds a string's bytes to the hash.
	void MD5HasherImpl::addData(const std::string& data)
	{
		if (!CryptHashData(hHash, (const BYTE*)data.c_str(), (DWORD)data.length(), 0))
		{
			StandardOut::singleton()->print(
			    MESSAGE_ERROR, "Error during CryptHashData. GetLastError = %d", GetLastError());
		}
	}

	// Hashes a whole stream from the start in 1 KB blocks.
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

	// Finishes the hash and returns it as a hex string, computed once.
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

	ContentRequest::ContentRequest(const ContentRequest& other) : id(other.id), callbacks(other.callbacks) {}

	ContentRequest::ContentRequest() {}

	ContentRequest::~ContentRequest() {}

	// Deletes the files in the local content cache folder.
	// INFERRED: name after the 2007 client ContentProvider::clearFileCache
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

	// Stores image data in the cache under its MD5 hash and returns that content id.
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

	// Returns the cached file path for a content id, or empty if missing.
	std::string findHashFile(ContentId contentId)
	{
		ATL::CPath cachePath = getLocalCachePath(true);
		ATL::CPath filePath = cachePath;
		filePath.Append(contentId.c_str());
		if (!filePath.FileExists())
			return "";
		return std::string(filePath);
	}

	// Returns the asset-folder path for an asset id, or empty if missing.
	std::string findAsset(ContentId contentId)
	{
		const char* suffix = contentId.c_str();
		suffix += 11;
		ATL::CPath path((LDraw2Lua::originalAssetFolder() + suffix).c_str());
		if (!path.FileExists())
			return "";
		return std::string(path);
	}

	typedef std::vector<boost::shared_ptr<Instance> > LoadedInstances;
	typedef boost::function<void(ContentProvider::RequestResult, boost::shared_ptr<LoadedInstances>)> LoadedCallback;

	// Parses downloaded XML into instances and passes them with the result to the callback.
	static void loadInstances(::RBX::RequestResult result, std::istream& stream, LoadedCallback callback)
	{
		boost::shared_ptr<LoadedInstances> instances(new LoadedInstances());
		if (result == Succeeded)
		{
			TextXmlParser machine(stream.rdbuf());
			boost::scoped_ptr<XmlElement> root(machine.parse());
			SerializerV2().loadInstances(root.get(), *instances);
		}
		callback(static_cast<ContentProvider::RequestResult>(result), instances);
	}

	void ContentProvider::load(const ContentId& id, LoadedCallback callback)
	{
		requestContent(id, boost::bind(&loadInstances, _1, _2, callback));
	}

	// Changes the asset folder, rejecting relative or missing paths.
	void ContentProvider::setAssetFolder(const char* sPath)
	{
		LDraw2Lua::originalAssetFolder();
		StandardOut::singleton()->print(MESSAGE_INFO, "setAssetFolder %s", sPath);
		ATL::CPath path(sPath);
		if (PathIsRelative(path))
			throw std::runtime_error(G3D::format("The path '%s' is a relative path", (const char*)path));
		if (!PathIsDirectory(path))
			throw std::runtime_error(G3D::format("The path '%s' does not exist", (const char*)path));
		path.AddBackslash();
		LDraw2Lua::assetFolder = path;
	}

	std::string ContentProvider::assetFolder() const
	{
		return LDraw2Lua::assetFolder;
	}

	bool operator!=(const ContentId& a, const ContentId& b)
	{
		return a.toString() != b.toString();
	}

	// INFERRED: operator== has no out-of-line copy in the exe (< 0055bd50 and != 0055bd60 do)
	bool operator==(const ContentId& a, const ContentId& b)
	{
		return a.toString() == b.toString();
	}

	char sContentProvider[] = "ContentProvider";
}

#include "util/Profiling.h"
#include "ProfiledRakPeer.h"
#include "GlobalSettingsValues.h"
#include <boost/thread/tss.hpp>

bool ProfiledRakPeer::RunUpdateCycle()
{
	RBX::Profiling::Mark mark(*profiler, false);
	return RakPeer::RunUpdateCycle();
}

namespace RBX
{
	// INFERRED name; double at 0094f638, initial 0.01.

	namespace Profiling
	{
		DWORD Mark::markTlsIndex = NULL;

		void init(bool enabled)
		{
			if (enabled)
				Mark::markTlsIndex = TlsAlloc();
		}

		Bucket::Bucket() : sampleTimeSpan(0), wallTimeSpan(0), frames(0) {}

		// Adds another bucket's times and frame count into this one.
		Bucket& Bucket::operator+=(const Bucket& other)
		{
			sampleTimeSpan += other.sampleTimeSpan;
			wallTimeSpan += other.wallTimeSpan;
			frames += other.frames;

			return *this;
		}

		// The bucket span is read from a setting, not a literal.
		Profiler::Profiler(const char* name)
		    : bucketTimeSpan(profilerBucketTimeSpan),
		      currentBucket(0),
		      lastSampleTime(G3D::System::getTick()),
		      name(name)
		{
		}

		CodeProfiler::CodeProfiler(const char* name) : Profiler(name), parent(NULL) {}

		CountProfiler::CountProfiler(const char* name) : Profiler(name), lastCount(0) {}

		// Records a counter sample, starting a new bucket when the current one is full.
		void CountProfiler::sample(unsigned int count)
		{
			double time = G3D::System::getTick();
			double elapsed = time - lastSampleTime;
			if (elapsed >= bucketTimeSpan)
			{
				currentBucket = (currentBucket + 1) & 2047;
				buckets[currentBucket].wallTimeSpan = count - lastCount;
				buckets[currentBucket].sampleTimeSpan = elapsed;
			}
			else
			{
				buckets[currentBucket].wallTimeSpan += count - lastCount;
				buckets[currentBucket].sampleTimeSpan += elapsed;
			}
			lastCount = count;
			lastSampleTime = time;
		}

		// Logs a timed code sample into the current or a new time bucket.
		void CodeProfiler::log(bool frameTick, double wallTimeElapsed)
		{
			double time = G3D::System::getTick();
			double elapsed = time - lastSampleTime;
			if (elapsed >= bucketTimeSpan)
			{
				currentBucket = (currentBucket + 1) & 2047;
				buckets[currentBucket].frames = frameTick ? 1 : 0;
				buckets[currentBucket].sampleTimeSpan = elapsed;
				buckets[currentBucket].wallTimeSpan = wallTimeElapsed;
			}
			else
			{
				if (frameTick)
					++buckets[currentBucket].frames;
				buckets[currentBucket].sampleTimeSpan += elapsed;
				buckets[currentBucket].wallTimeSpan += wallTimeElapsed;
			}
			lastSampleTime = time;
		}

		// Sums the buckets covering the most recent time window.
		Bucket Profiler::getData(double window) const
		{
			Bucket bucket;

			if (Mark::markTlsIndex != 0)
			{
				const int firstBucket = currentBucket + 2047;
				const size_t count = std::min((size_t)std::max((int)(window / bucketTimeSpan), 1), (size_t)2046);
				for (size_t i = 0; i < count; ++i)
				{
					bucket += buckets[(firstBucket - i) % 2048];
					if (bucket.sampleTimeSpan >= window)
						break;
				}
			}

			return bucket;
		}

		double Bucket::getActualFPS() const
		{
			return sampleTimeSpan > 0.0 ? frames / sampleTimeSpan : 0.0;
		}

		double Bucket::getNominalFPS() const
		{
			return wallTimeSpan > 0.0 ? frames / wallTimeSpan : 0.0;
		}

		double Bucket::getFrameTime() const
		{
			return frames > 0 ? wallTimeSpan / frames : 0.0;
		}
	}
}

// Copyright (C) 2001-2003 William E. Kempf
// Copyright (C) 2006 Roland Schwarz
//
//  Distributed under the Boost Software License, Version 1.0. (See accompanying
//  file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)

#ifndef BOOST_THREAD_NO_TSS_CLEANUP

#include <boost/thread/once.hpp>
#include <boost/thread/mutex.hpp>
#include <vector>

#if defined(BOOST_HAS_WINTHREADS)
#include <boost/thread/detail/tss_hooks.hpp>
#endif

namespace
{
	typedef std::vector<void*> tss_slots;
	typedef std::vector<boost::function1<void, void*>*> tss_data_cleanup_handlers_type;

	boost::once_flag tss_data_once = BOOST_ONCE_INIT;
	boost::mutex* tss_data_mutex = 0;
	tss_data_cleanup_handlers_type* tss_data_cleanup_handlers = 0;
#if defined(BOOST_HAS_WINTHREADS)
	DWORD tss_data_native_key = TLS_OUT_OF_INDEXES;
#elif defined(BOOST_HAS_PTHREADS)
#elif defined(BOOST_HAS_MPTASKS)
#endif
	int tss_data_use = 0;

	void tss_data_inc_use(boost::mutex::scoped_lock& lk)
	{
		++tss_data_use;
	}

	// Drops a use of thread-local data and frees it when the last user is gone.
	void tss_data_dec_use(boost::mutex::scoped_lock& lk)
	{
		if (0 == --tss_data_use)
		{
			tss_data_cleanup_handlers_type::size_type i;
			for (i = 0; i < tss_data_cleanup_handlers->size(); ++i)
			{
				delete (*tss_data_cleanup_handlers)[i];
			}
			delete tss_data_cleanup_handlers;
			tss_data_cleanup_handlers = 0;
			lk.unlock();
			delete tss_data_mutex;
			tss_data_mutex = 0;
#if defined(BOOST_HAS_WINTHREADS)
			TlsFree(tss_data_native_key);
			tss_data_native_key = TLS_OUT_OF_INDEXES;
#elif defined(BOOST_HAS_PTHREADS)
			pthread_key_delete(tss_data_native_key);
#elif defined(BOOST_HAS_MPTASKS)
			// Don't know what to put here.
			// But MPTASKS isn't currently maintained anyways...
#endif
		}
	}

	// Runs each thread-local cleanup handler when a thread's slots are destroyed.
	extern "C" void cleanup_slots(void* p)
	{
		tss_slots* slots = static_cast<tss_slots*>(p);
		boost::mutex::scoped_lock lock(*tss_data_mutex);
		for (tss_slots::size_type i = 0; i < slots->size(); ++i)
		{
			(*(*tss_data_cleanup_handlers)[i])((*slots)[i]);
			(*slots)[i] = 0;
		}
#if defined(BOOST_HAS_WINTHREADS)
		TlsSetValue(tss_data_native_key, 0);
#endif
		tss_data_dec_use(lock);
		delete slots;
	}

	// Creates the thread-local handler list, mutex and Windows TLS slot.
	void init_tss_data()
	{
		std::auto_ptr<tss_data_cleanup_handlers_type> temp(new tss_data_cleanup_handlers_type);

		std::auto_ptr<boost::mutex> temp_mutex(new boost::mutex);
		if (temp_mutex.get() == 0)
			throw boost::thread_resource_error();

#if defined(BOOST_HAS_WINTHREADS)
		//Force the cleanup implementation library to be linked in
		tss_cleanup_implemented();

		//Allocate tls slot
		tss_data_native_key = TlsAlloc();
		if (tss_data_native_key == TLS_OUT_OF_INDEXES)
			return;
#elif defined(BOOST_HAS_PTHREADS)
		int res = pthread_key_create(&tss_data_native_key, &cleanup_slots);
		if (res != 0)
			return;
#elif defined(BOOST_HAS_MPTASKS)
		OSStatus status = MPAllocateTaskStorageIndex(&tss_data_native_key);
		if (status != noErr)
			return;
#endif

		// The life time of cleanup handlers and mutex is beeing
		// managed by a reference counting technique.
		// This avoids a memory leak by releasing the global data
		// after last use only, since the execution order of cleanup
		// handlers is unspecified on any platform with regards to
		// C++ destructor ordering rules.
		tss_data_cleanup_handlers = temp.release();
		tss_data_mutex = temp_mutex.release();
	}

#if defined(BOOST_HAS_WINTHREADS)
	tss_slots* get_slots(bool alloc);

	// Cleans up the current thread's slots as it exits.
	void __cdecl tss_thread_exit()
	{
		tss_slots* slots = get_slots(false);
		if (slots)
			cleanup_slots(slots);
	}
#endif

	// Returns this thread's slot array, optionally creating it.
	tss_slots* get_slots(bool alloc)
	{
		tss_slots* slots = 0;

#if defined(BOOST_HAS_WINTHREADS)
		slots = static_cast<tss_slots*>(TlsGetValue(tss_data_native_key));
#elif defined(BOOST_HAS_PTHREADS)
		slots = static_cast<tss_slots*>(pthread_getspecific(tss_data_native_key));
#elif defined(BOOST_HAS_MPTASKS)
		slots = static_cast<tss_slots*>(MPGetTaskStorageValue(tss_data_native_key));
#endif

		if (slots == 0 && alloc)
		{
			std::auto_ptr<tss_slots> temp(new tss_slots);

#if defined(BOOST_HAS_WINTHREADS)
			if (at_thread_exit(&tss_thread_exit) == -1)
				return 0;
			if (!TlsSetValue(tss_data_native_key, temp.get()))
				return 0;
#elif defined(BOOST_HAS_PTHREADS)
			if (pthread_setspecific(tss_data_native_key, temp.get()) != 0)
				return 0;
#elif defined(BOOST_HAS_MPTASKS)
			if (MPSetTaskStorageValue(tss_data_native_key, temp.get()) != noErr)
				return 0;
#endif
			{
				boost::mutex::scoped_lock lock(*tss_data_mutex);
				tss_data_inc_use(lock);
			}
			slots = temp.release();
		}

		return slots;
	}
} // namespace

namespace boost
{
	namespace detail
	{
		// Reserves a new thread-local slot with its cleanup handler.
		void tss::init(boost::function1<void, void*>* pcleanup)
		{
			boost::call_once(&init_tss_data, tss_data_once);
			if (tss_data_cleanup_handlers == 0)
				throw thread_resource_error();
			boost::mutex::scoped_lock lock(*tss_data_mutex);
			try
			{
				tss_data_cleanup_handlers->push_back(pcleanup);
				m_slot = tss_data_cleanup_handlers->size() - 1;
				tss_data_inc_use(lock);
			}
			catch (...)
			{
				throw thread_resource_error();
			}
		}

		tss::~tss()
		{
			boost::mutex::scoped_lock lock(*tss_data_mutex);
			tss_data_dec_use(lock);
		}

		// Returns this thread's value in the slot, or null.
		void* tss::get() const
		{
			tss_slots* slots = get_slots(false);

			if (!slots)
				return 0;

			if (m_slot >= slots->size())
				return 0;

			return (*slots)[m_slot];
		}

		// Stores this thread's value in the slot, growing the array if needed.
		void tss::set(void* value)
		{
			tss_slots* slots = get_slots(true);

			if (!slots)
				throw boost::thread_resource_error();

			if (m_slot >= slots->size())
			{
				try
				{
					slots->resize(m_slot + 1);
				}
				catch (...)
				{
					throw boost::thread_resource_error();
				}
			}

			(*slots)[m_slot] = value;
		}

		void tss::cleanup(void* value)
		{
			boost::mutex::scoped_lock lock(*tss_data_mutex);
			(*(*tss_data_cleanup_handlers)[m_slot])(value);
		}
	} // namespace detail
} // namespace boost

#endif //BOOST_THREAD_NO_TSS_CLEANUP

void initProfiling(bool enabled)
{
	if (enabled)
		RBX::Profiling::Mark::markTlsIndex = TlsAlloc();
}

namespace RBX
{
	// Returns the high-resolution timer in seconds.
	double getRealTime()
	{
		LARGE_INTEGER counter;
		LARGE_INTEGER frequency;
		QueryPerformanceCounter(&counter);
		QueryPerformanceFrequency(&frequency);
		return (double)counter.QuadPart / (double)frequency.QuadPart;
	}
}

#include <windows.h>
#include <atlutil.h>
#include <wininet.h>
#include <boost/iostreams/filtering_stream.hpp>
#include <boost/iostreams/filter/gzip.hpp>
// winhttp.h redefines wininet.h types, so its declarations get their own namespace.
namespace WinHttp
{
#include <winhttp.h>
}
using WinHttp::WinHttpAddRequestHeaders;
using WinHttp::WinHttpCloseHandle;
using WinHttp::WinHttpConnect;
using WinHttp::WinHttpOpen;
using WinHttp::WinHttpOpenRequest;
using WinHttp::WinHttpQueryDataAvailable;
using WinHttp::WinHttpQueryHeaders;
using WinHttp::WinHttpReadData;
using WinHttp::WinHttpReceiveResponse;
using WinHttp::WinHttpSendRequest;

// Device class names come from the RTTI of their boost.iostreams buffers.
class WiniInetRequest_source : public boost::iostreams::device<boost::iostreams::input>
{
private:
	HINTERNET request;

public:
	WiniInetRequest_source(HINTERNET request) : request(request) {}

public:
	// Stream read from a WinInet request, returning end of stream when no data is left.
	int read(char* s, int n)
	{
		DWORD numBytes;
		DWORD bytesRead;
		if (!InternetQueryDataAvailable(request, &numBytes, 0, NULL))
			goto fail;
		if (numBytes == 0)
			goto fail;
		if (!InternetReadFile(request, s, n, &bytesRead))
		{
			std::string message("InternetReadFile failed");
			throw std::runtime_error(message);
		}
		return bytesRead;
	fail:
		return -1;
	}
};

struct String_sink : public boost::iostreams::device<boost::iostreams::output>
{
public:
	std::string& s;

public:
	String_sink(std::string& s) : s(s) {}

public:
	int write(const char* c, int n)
	{
		s.append(c, n);
		return n;
	}
};

class WinHttpRequest_source : public boost::iostreams::device<boost::iostreams::input>
{
private:
	void* request;

public:
	WinHttpRequest_source(void* request) : request(request) {}

public:
	// Stream read from a WinHTTP request, returning end of stream when no data is left.
	int read(char* s, int n)
	{
		DWORD numBytes;
		if (!WinHttpQueryDataAvailable(request, &numBytes))
			goto fail;
		if (numBytes == 0)
			goto fail;

		DWORD bytesRead;
		if (!WinHttpReadData(request, s, n, &bytesRead))
			throw std::runtime_error("InternetReadFile failed");

		return bytesRead;

	fail:
		return -1;
	}
};

namespace RBX
{
	class WinInetHandle
	{
		HINTERNET handle;

	public:
		WinInetHandle(HINTERNET handle) : handle(handle) {}

		~WinInetHandle()
		{
			InternetCloseHandle(handle);
		}

		operator HINTERNET() const
		{
			return handle;
		}
	};

	// Performs a WinINet GET or POST to a trusted URL and returns the response body.
	void Http::httpGetPostWinInet(
	    bool isPost, std::istream& data, bool compressData, const char* additionalHeaders, std::string& response)
	{
		int status;
		if (url.size() == 0)
			throw std::runtime_error("empty url");
		if (!Http::trustCheck(url.c_str()))
			throw std::runtime_error(G3D::format("trust check failed for %s", url.c_str()));
		ATL::CUrl crack;
		crack.CrackUrl(url.c_str());
		if (crack.GetHostNameLength() == 0)
			throw std::runtime_error(G3D::format("'%s' is missing a hostName", url.c_str()));
		WinInetHandle session = InternetOpenA("Roblox/WinInet", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
		WinInetHandle connection = InternetConnectA(session, crack.GetHostName(), crack.GetPortNumber(),
		    crack.GetUserNameA(), crack.GetPassword(), INTERNET_SERVICE_HTTP, 0, TRUE);
		ATL::CStringA path = crack.GetUrlPath();
		path += crack.GetExtraInfo();
		WinInetHandle request =
		    HttpOpenRequestA(connection, isPost ? "POST" : "GET", path.GetString(), NULL, NULL, NULL,
		        INTERNET_FLAG_EXISTING_CONNECT | INTERNET_FLAG_KEEP_CONNECTION | INTERNET_FLAG_NEED_FILE, TRUE);
		if (!request)
			throw std::runtime_error(G3D::format("HttpOpenRequest failed for %s", url.c_str()));
		if (additionalHeaders)
			checkHttpResult(HttpAddRequestHeadersA(request, additionalHeaders,
			                    (int)strlen(additionalHeaders), HTTP_ADDREQ_FLAG_ADD) == TRUE,
			    "HttpAddRequestHeaders failed");
		const char* acceptGzipHeader = "Accept-Encoding: gzip\r\n";
		checkHttpResult(HttpAddRequestHeadersA(request, acceptGzipHeader,
		                    (int)strlen(acceptGzipHeader), HTTP_ADDREQ_FLAG_ADD) == TRUE,
		    "HttpAddRequestHeaders failed");
		boost::iostreams::gzip_params gzipParams(boost::iostreams::zlib::default_compression);
		if (!isPost)
			checkHttpResult(HttpSendRequestA(request, NULL, 0, NULL, 0) == TRUE, "HttpSendRequest failed");
		else
		{
			std::string uploadData;
			try
			{
				boost::iostreams::filtering_stream<boost::iostreams::output> out;
				if (compressData)
				{
					std::string contentEncodingHeader = "Content-Encoding: gzip\r\n";
					checkHttpResult(HttpAddRequestHeadersA(request, contentEncodingHeader.c_str(),
					                    (int)contentEncodingHeader.size(), HTTP_ADDREQ_FLAG_ADD) == TRUE,
					    "HttpAddRequestHeaders failed");
					out.push(boost::iostreams::basic_gzip_compressor<>(gzipParams));
				}
				out.push(String_sink(uploadData));
				boost::iostreams::copy(data, out);
			}
			catch (boost::iostreams::gzip_error& e)
			{
				int error = e.error();
				int zlibError = e.zlib_error_code();
				throw std::runtime_error(G3D::format(
				    "Upload GZip error %d, ZLib error %d, \"%s\"", error, zlibError, url.c_str()));
			}
			size_t length = uploadData.size();
			if (length > 10000)
			{
				std::string sizeHeader = G3D::format("Roblox-Content-Size: %d\r\n", length);
				checkHttpResult(HttpAddRequestHeadersA(request, sizeHeader.c_str(), (int)sizeHeader.size(),
				                    HTTP_ADDREQ_FLAG_ADD) == TRUE,
				    "HttpAddRequestHeaders failed");
				std::string firstHeader = G3D::format("Roblox-Content-First: %d\r\n", uploadData[0]);
				checkHttpResult(HttpAddRequestHeadersA(request, firstHeader.c_str(),
				                    (int)firstHeader.size(), HTTP_ADDREQ_FLAG_ADD) == TRUE,
				    "HttpAddRequestHeaders failed");
				std::string lastHeader =
				    G3D::format("Roblox-Content-Last: %d\r\n", uploadData.c_str()[length - 1]);
				checkHttpResult(HttpAddRequestHeadersA(request, lastHeader.c_str(), (int)lastHeader.size(),
				                    HTTP_ADDREQ_FLAG_ADD) == TRUE,
				    "HttpAddRequestHeaders failed");
				boost::scoped_ptr<MD5Hasher> hasher(MD5Hasher::create());
				hasher->addData(uploadData);
				std::string hashHeader = G3D::format("Roblox-Content-Hash: %s\r\n", hasher->c_str());
				checkHttpResult(HttpAddRequestHeadersA(request, hashHeader.c_str(), (int)hashHeader.size(),
				                    HTTP_ADDREQ_FLAG_ADD) == TRUE,
				    "HttpAddRequestHeaders failed");
			}
			{
				INTERNET_BUFFERSA buffers;
				memset(&buffers, 0, sizeof(buffers));
				buffers.dwStructSize = sizeof(buffers);
				buffers.dwBufferTotal = length;
				if (!HttpSendRequestExA(request, &buffers, NULL, 0, 0))
					throw std::runtime_error("HttpSendRequestEx failed");
			}
			try
			{
				DWORD written;
				checkHttpResult(InternetWriteFile(request, uploadData.c_str(), length, &written) == TRUE,
				    "InternetWriteFile failed");
				if (written != length)
					throw std::runtime_error("Failed to upload content");
			}
			catch (std::exception&)
			{
				HttpEndRequestA(request, NULL, 0, 0);
				throw;
			}
			checkHttpResult(HttpEndRequestA(request, NULL, 0, 0) == TRUE, "HttpEndRequest failed");
		}
		{
			DWORD length = sizeof(status);
			checkHttpResult(HttpQueryInfoA(request, HTTP_QUERY_STATUS_CODE | HTTP_QUERY_FLAG_NUMBER,
			                    &status, &length, NULL) == TRUE,
			    "HttpQueryInfo failed");
		}
		try
		{
			boost::iostreams::filtering_stream<boost::iostreams::input> in;
			char buffer[256];
			DWORD length = sizeof(buffer);
			if (HttpQueryInfoA(request, HTTP_QUERY_CONTENT_ENCODING, buffer, &length, NULL))
				if (std::string(buffer) == "gzip")
					in.push(boost::iostreams::basic_gzip_decompressor<>());
			in.push(WiniInetRequest_source(request));
			boost::iostreams::copy(in, String_sink(response));
		}
		catch (boost::iostreams::gzip_error& e)
		{
			int error = e.error();
			int zlibError = e.zlib_error_code();
			throw std::runtime_error(
			    G3D::format("GZip error %d, ZLib error %d, \"%s\"", error, zlibError, url.c_str()));
		}
		catch (boost::iostreams::zlib_error& e)
		{
			int error = e.error();
			throw std::runtime_error(G3D::format("ZLib error %d, \"%s\"", error, url.c_str()));
		}
		if (status != 200)
		{
			char buffer[512];
			DWORD length = sizeof(buffer);
			if (HttpQueryInfoA(request, HTTP_QUERY_STATUS_TEXT, buffer, &length, NULL))
				throw std::runtime_error(buffer);
			else
				throw std::runtime_error(G3D::format("statusCode = %d", status));
		}
	}

	int httpTransportMode = -1;

	void setHttpTransportMode(int mode)
	{
		httpTransportMode = mode;
	}

	bool skipTrustCheck;
	boost::once_flag trustCheckOnce = BOOST_ONCE_INIT;

	// Reads the registry setting that disables the URL trust check.
	void initializeTrustCheck()
	{
		DWORD value = 0;
		ATL::CRegKey key;
		if (key.Open(HKEY_CURRENT_USER, "Software\\ROBLOX Corporation\\Roblox", KEY_READ) == ERROR_SUCCESS)
			key.QueryDWORDValue("SkipTrustCheck", value);
		else if (key.Open(HKEY_LOCAL_MACHINE, "Software\\Roblox", KEY_READ) == ERROR_SUCCESS)
			key.QueryDWORDValue("SkipTrustCheck", value);
		skipTrustCheck = value != 0;
	}

	extern char acceptGzipHeader[];

	struct InternetHandle
	{
		HINTERNET value;

		InternetHandle(HINTERNET v) : value(v) {}

		~InternetHandle()
		{
			InternetCloseHandle(value);
		}

		operator HINTERNET() const
		{
			return value;
		}
	};

	// Performs a WinInet request, optionally compressing the upload, and reads the reply.
	void Http::httpRequest(
	    bool isPost, std::istream& data, bool compressData, const char* additionalHeaders, std::string& response)
	{
		int status;
		if (url.size() == 0)
			throw std::runtime_error("empty url");
		if (!Http::trustCheck(url.c_str()))
			throw std::runtime_error(G3D::format("trust check failed for %s", url.c_str()));
		ATL::CUrl crack;
		crack.CrackUrl(url.c_str());
		if (crack.GetHostNameLength() == 0)
			throw std::runtime_error(G3D::format("'%s' is missing a hostName", url.c_str()));
		InternetHandle session = InternetOpenA("Roblox/WinInet", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
		InternetHandle connection = InternetConnectA(session, crack.GetHostName(), crack.GetPortNumber(),
		    crack.GetUserNameA(), crack.GetPassword(), INTERNET_SERVICE_HTTP, 0, TRUE);
		ATL::CStringA path = crack.GetUrlPath();
		path += crack.GetExtraInfo();
		InternetHandle request =
		    HttpOpenRequestA(connection, isPost ? "POST" : "GET", path.GetString(), NULL, NULL, NULL,
		        INTERNET_FLAG_EXISTING_CONNECT | INTERNET_FLAG_KEEP_CONNECTION | INTERNET_FLAG_NEED_FILE, TRUE);
		if (!request)
			throw std::runtime_error(G3D::format("HttpOpenRequest failed for %s", url.c_str()));
		if (additionalHeaders)
			checkHttpResult(HttpAddRequestHeadersA(request, additionalHeaders,
			                    (int)strlen(additionalHeaders), HTTP_ADDREQ_FLAG_ADD) == TRUE,
			    "HttpAddRequestHeaders failed");
		checkHttpResult(HttpAddRequestHeadersA(request, acceptGzipHeader,
		                    (int)strlen(acceptGzipHeader), HTTP_ADDREQ_FLAG_ADD) == TRUE,
		    "HttpAddRequestHeaders failed");
		boost::iostreams::gzip_params gzipParams(boost::iostreams::zlib::default_compression);
		if (!isPost)
			checkHttpResult(HttpSendRequestA(request, NULL, 0, NULL, 0) == TRUE, "HttpSendRequest failed");
		else
		{
			std::string uploadData;
			try
			{
				boost::iostreams::filtering_stream<boost::iostreams::output> out;
				if (compressData)
				{
					std::string contentEncodingHeader = "Content-Encoding: gzip\r\n";
					checkHttpResult(HttpAddRequestHeadersA(request, contentEncodingHeader.c_str(),
					                    (int)contentEncodingHeader.size(), HTTP_ADDREQ_FLAG_ADD) == TRUE,
					    "HttpAddRequestHeaders failed");
					out.push(boost::iostreams::basic_gzip_compressor<>(gzipParams));
				}
				out.push(String_sink(uploadData));
				boost::iostreams::copy(data, out);
			}
			catch (boost::iostreams::gzip_error& e)
			{
				int error = e.error();
				int zlibError = e.zlib_error_code();
				throw std::runtime_error(G3D::format(
				    "Upload GZip error %d, ZLib error %d, \"%s\"", error, zlibError, url.c_str()));
			}
			size_t length = uploadData.size();
			if (length > 10000)
			{
				std::string sizeHeader = G3D::format("Roblox-Content-Size: %d\r\n", length);
				checkHttpResult(HttpAddRequestHeadersA(request, sizeHeader.c_str(), (int)sizeHeader.size(),
				                    HTTP_ADDREQ_FLAG_ADD) == TRUE,
				    "HttpAddRequestHeaders failed");
				std::string firstHeader = G3D::format("Roblox-Content-First: %d\r\n", uploadData[0]);
				checkHttpResult(HttpAddRequestHeadersA(request, firstHeader.c_str(),
				                    (int)firstHeader.size(), HTTP_ADDREQ_FLAG_ADD) == TRUE,
				    "HttpAddRequestHeaders failed");
				std::string lastHeader =
				    G3D::format("Roblox-Content-Last: %d\r\n", uploadData.c_str()[length - 1]);
				checkHttpResult(HttpAddRequestHeadersA(request, lastHeader.c_str(), (int)lastHeader.size(),
				                    HTTP_ADDREQ_FLAG_ADD) == TRUE,
				    "HttpAddRequestHeaders failed");
				boost::scoped_ptr<MD5Hasher> hasher(MD5Hasher::create());
				hasher->addData(uploadData);
				std::string hashHeader = G3D::format("Roblox-Content-Hash: %s\r\n", hasher->c_str());
				checkHttpResult(HttpAddRequestHeadersA(request, hashHeader.c_str(), (int)hashHeader.size(),
				                    HTTP_ADDREQ_FLAG_ADD) == TRUE,
				    "HttpAddRequestHeaders failed");
			}
			{
				INTERNET_BUFFERSA buffers;
				memset(&buffers, 0, sizeof(buffers));
				buffers.dwStructSize = sizeof(buffers);
				buffers.dwBufferTotal = length;
				if (!HttpSendRequestExA(request, &buffers, NULL, 0, 0))
					throw std::runtime_error("HttpSendRequestEx failed");
			}
			try
			{
				DWORD written;
				checkHttpResult(InternetWriteFile(request, uploadData.c_str(), length, &written) == TRUE,
				    "InternetWriteFile failed");
				if (written != length)
					throw std::runtime_error("Failed to upload content");
			}
			catch (std::exception&)
			{
				HttpEndRequestA(request, NULL, 0, 0);
				throw;
			}
			checkHttpResult(HttpEndRequestA(request, NULL, 0, 0) == TRUE, "HttpEndRequest failed");
		}
		{
			DWORD length = sizeof(status);
			checkHttpResult(HttpQueryInfoA(request, HTTP_QUERY_STATUS_CODE | HTTP_QUERY_FLAG_NUMBER,
			                    &status, &length, NULL) == TRUE,
			    "HttpQueryInfo failed");
		}
		try
		{
			boost::iostreams::filtering_stream<boost::iostreams::input> in;
			char buffer[256];
			DWORD length = sizeof(buffer);
			if (HttpQueryInfoA(request, HTTP_QUERY_CONTENT_ENCODING, buffer, &length, NULL))
				if (std::string(buffer) == "gzip")
					in.push(boost::iostreams::basic_gzip_decompressor<>());
			in.push(WiniInetRequest_source(request));
			boost::iostreams::copy(in, String_sink(response));
		}
		catch (boost::iostreams::gzip_error& e)
		{
			int error = e.error();
			int zlibError = e.zlib_error_code();
			throw std::runtime_error(
			    G3D::format("GZip error %d, ZLib error %d, \"%s\"", error, zlibError, url.c_str()));
		}
		catch (boost::iostreams::zlib_error& e)
		{
			int error = e.error();
			throw std::runtime_error(G3D::format("ZLib error %d, \"%s\"", error, url.c_str()));
		}
		if (status != 200)
		{
			char buffer[512];
			DWORD length = sizeof(buffer);
			if (HttpQueryInfoA(request, HTTP_QUERY_STATUS_TEXT, buffer, &length, NULL))
				throw std::runtime_error(buffer);
			else
				throw std::runtime_error(G3D::format("statusCode = %d", status));
		}
	}

	char acceptGzipHeader[] = "Accept-Encoding: gzip\r\n";

	// Reports whether a URL points at a roblox.com host.
	bool Http::isRobloxSite(const char* url)
	{
		ATL::CUrl parsed;
		parsed.CrackUrl(url);
		ATL::ATL_URL_SCHEME scheme = parsed.GetScheme();
		if (scheme != ATL::ATL_URL_SCHEME_FTP &&
		    (scheme <= ATL::ATL_URL_SCHEME_GOPHER || scheme > ATL::ATL_URL_SCHEME_HTTPS))
			return false;
		ATL::CString host(parsed.GetHostName());
		host.MakeLower();
		if (host.Right(10) == "roblox.com")
			return true;
		return false;
	}

	// Throws an error with the URL and Windows error text if a call failed.
	void Http::checkHttpResult(bool success, const char* message)
	{
		if (!success)
		{
			DWORD error = GetLastError();
			char text[256];
			if (!FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM, NULL, error, MAKELANGID(LANG_NEUTRAL, SUBLANG_SYS_DEFAULT),
			        text, sizeof(text), NULL))
				throw std::runtime_error(G3D::format("%s: %s, err=0x%X", url.c_str(), message, error));
			throw std::runtime_error(G3D::format("%s: %s, %s", url.c_str(), message, text));
		}
	}

	// Reports whether a non-web URL is a javascript or similar script link.
	bool Http::isScript(const char* url)
	{
		ATL::CUrl parsed;
		parsed.CrackUrl(url);
		ATL::ATL_URL_SCHEME scheme = parsed.GetScheme();
		if (scheme == ATL::ATL_URL_SCHEME_FTP ||
		    (scheme > ATL::ATL_URL_SCHEME_GOPHER && scheme <= ATL::ATL_URL_SCHEME_HTTPS))
			return false;
		ATL::CString text(url);
		if (text.Find("javascript:") == 0)
			return true;
		if (text.Find("jscript:") == 0)
			return true;
		return false;
	}

	// Posts data through the selected transport, adding any extra headers.
	void Http::post(std::istream& input, bool compress, std::string& response)
	{
		if (additionalHeaders.empty())
		{
			if (httpTransportMode == 0)
				httpRequest(true, input, compress, NULL, response);
			else if (httpTransportMode == 1)
				httpRequestAlternate(true, input, compress, NULL, response);
		}
		else
		{
			const char* headers = additionalHeaders.c_str();
			if (httpTransportMode == 0)
				httpRequest(true, input, compress, headers, response);
			else if (httpTransportMode == 1)
				httpRequestAlternate(true, input, compress, headers, response);
		}
	}

	// Fetches the URL through the selected transport.
	void Http::get(std::string& response)
	{
		const char* headers = NULL;
		if (!additionalHeaders.empty())
			headers = additionalHeaders.c_str();
		std::istringstream input;
		try
		{
			if (httpTransportMode == 0)
				httpRequest(false, input, false, headers, response);
			else if (httpTransportMode == 1)
				httpRequestAlternate(false, input, false, headers, response);
		}
		catch (...)
		{
			if (httpTransportMode == 0)
				httpRequest(false, input, false, headers, response);
			else if (httpTransportMode == 1)
				httpRequestAlternate(false, input, false, headers, response);
		}
	}

	// Allows only blank, Roblox and script URLs unless the trust check is disabled.
	bool Http::trustCheck(const char* url)
	{
		boost::call_once(&initializeTrustCheck, trustCheckOnce);
		if (skipTrustCheck)
			return true;

		if (ATL::CString("about:blank") == url)
			return true;

		if (isRobloxSite(url))
			return true;

		if (isScript(url))
			return true;

		ATL::CUrl crack;
		crack.CrackUrl(url);
		switch (crack.GetScheme())
		{
			case ATL_URL_SCHEME_FTP:
			case ATL_URL_SCHEME_HTTP:
			case ATL_URL_SCHEME_HTTPS:
				return false;
			default:
			{
				ATL::CString sUrl = url;
				sUrl.Replace("%20", " ");
				if (sUrl.Find("res://") == 0)
				{
					if (sUrl.Find("res://mshtml.dll") == 0)
						return true;
					if (sUrl.Find("res://ieframe.dll") == 0)
						return true;
					if (sUrl.Find("res://shdoclc.dll") == 0)
						return true;
					TCHAR module[_MAX_PATH];
					if (GetModuleFileName(NULL, module, _MAX_PATH))
					{
						ATL::CString strResourceURL;
						strResourceURL.Format(_T("res://%s"), module);
						if (sUrl.Find(strResourceURL) == 0)
							return true;
					}
				}
				return false;
			}
		}
	}

	struct WinHttpHandle
	{
		HINTERNET value;

		WinHttpHandle(HINTERNET v) : value(v) {}

		~WinHttpHandle()
		{
			WinHttpCloseHandle(value);
		}

		operator HINTERNET() const
		{
			return value;
		}
	};

	// Performs the same request through WinHTTP.
	void Http::httpRequestAlternate(
	    bool isPost, std::istream& data, bool compressData, const char* additionalHeaders, std::string& response)
	{
		if (url.size() == 0)
			throw std::runtime_error("empty url");
		if (!Http::trustCheck(url.c_str()))
			throw std::runtime_error(G3D::format("trust check failed for %s", url.c_str()));
		ATL::CUrl crack;
		crack.CrackUrl(url.c_str());
		if (crack.GetHostNameLength() == 0)
			throw std::runtime_error(G3D::format("'%s' is missing a hostName", url.c_str()));
		WinHttpHandle session = WinHttpOpen(L"Roblox/WinHttp", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, NULL, NULL, 0);
		checkHttpResult(session != NULL, "WinHttpOpen");
		bool secure = crack.GetScheme() == ATL_URL_SCHEME_HTTPS;
		WinHttpHandle connection =
		    WinHttpConnect(session, ATL::CComBSTR(ATL::CStringA(crack.GetHostName())), crack.GetPortNumber(), 0);
		checkHttpResult(connection != NULL, "WinHttpConnect");
		std::string path = crack.GetUrlPath();
		path += crack.GetExtraInfo();
		WinHttpHandle request = WinHttpOpenRequest(connection, isPost ? L"POST" : L"GET",
		    ATL::CComBSTR(path.c_str()), NULL, NULL, NULL, secure ? WINHTTP_FLAG_SECURE : 0);

		checkHttpResult(request != NULL, "WinHttpOpenRequest");
		if (additionalHeaders)
			checkHttpResult(WinHttpAddRequestHeaders(
			                    request, ATL::CComBSTR(additionalHeaders), -1, WINHTTP_ADDREQ_FLAG_ADD) == TRUE,
			    "WinHttpAddRequestHeaders");
		checkHttpResult(WinHttpAddRequestHeaders(
		                    request, L"Accept-Encoding: gzip\r\n", -1, WINHTTP_ADDREQ_FLAG_ADD) == TRUE,
		    "WinHttpAddRequestHeaders failed");
		boost::iostreams::gzip_params gzipParams(boost::iostreams::zlib::default_compression);
		if (!isPost)
			checkHttpResult(
			    WinHttpSendRequest(request, NULL, 0, NULL, 0, 0, 0) == TRUE, "WinHttpSendRequest failed");
		else
		{
			std::string uploadData;
			try
			{
				boost::iostreams::filtering_stream<boost::iostreams::output> out;
				if (compressData)
				{
					checkHttpResult(WinHttpAddRequestHeaders(request, L"Content-Encoding: gzip\r\n", -1,
					                    WINHTTP_ADDREQ_FLAG_ADD) == TRUE,
					    "HttpAddRequestHeaders failed");
					out.push(boost::iostreams::basic_gzip_compressor<>(gzipParams));
				}
				out.push(String_sink(uploadData));
				boost::iostreams::copy(data, out);
			}
			catch (boost::iostreams::gzip_error& e)
			{
				int err = e.error();
				int zerr = e.zlib_error_code();
				throw std::runtime_error(
				    G3D::format("Upload GZip error %d, ZLib error %d, \"%s\"", err, zerr, url.c_str()));
			}
			std::string::size_type length = uploadData.size();
			if (length > 10000)
			{
				std::string sizeHeader = G3D::format("Roblox-Content-Size: %d\r\n", length);
				checkHttpResult(WinHttpAddRequestHeaders(request, ATL::CComBSTR(sizeHeader.c_str()), -1,
				                    WINHTTP_ADDREQ_FLAG_ADD) == TRUE,
				    "WinHttpAddRequestHeaders failed");
				boost::scoped_ptr<MD5Hasher> hasher(MD5Hasher::create());
				hasher->addData(uploadData);
				std::string hashHeader = G3D::format("Roblox-Content-Hash: %s\r\n", hasher->c_str());
				checkHttpResult(WinHttpAddRequestHeaders(request, ATL::CComBSTR(hashHeader.c_str()), -1,
				                    WINHTTP_ADDREQ_FLAG_ADD) == TRUE,
				    "WinHttpAddRequestHeaders failed");
			}
			checkHttpResult(
			    WinHttpSendRequest(request, NULL, 0, (void*)uploadData.c_str(), length, length, 0) == TRUE,
			    "WinHttpSendRequest failed");
		}
		checkHttpResult(WinHttpReceiveResponse(request, NULL) == TRUE, "WinHttpReceiveResponse");
		try
		{
			boost::iostreams::filtering_stream<boost::iostreams::input> in;
			WCHAR buffer[256];
			DWORD length = 256;
			if (WinHttpQueryHeaders(request, WINHTTP_QUERY_CONTENT_ENCODING, NULL, buffer, &length, NULL))
				if (ATL::CStringA(buffer) == "gzip")
					in.push(boost::iostreams::basic_gzip_decompressor<>());
			in.push(WinHttpRequest_source(request));
			boost::iostreams::copy(in, String_sink(response));
		}
		catch (boost::iostreams::gzip_error& e)
		{
			int err = e.error();
			int zerr = e.zlib_error_code();
			throw std::runtime_error(
			    G3D::format("GZip error %d, ZLib error %d, \"%s\"", err, zerr, url.c_str()));
		}
		catch (boost::iostreams::zlib_error& e)
		{
			int err = e.error();
			throw std::runtime_error(G3D::format("ZLib error %d, \"%s\"", err, url.c_str()));
		}
		int status = -1;
		{
			DWORD length = sizeof(status);
			checkHttpResult(WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
			                    NULL, &status, &length, NULL) == TRUE,
			    "WinHttpQueryHeaders");
		}
		if (status != 200)
		{
			WCHAR buffer[512];
			DWORD length = 512;
			if (WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_TEXT, NULL, buffer, &length, NULL))
				throw std::runtime_error(ATL::CStringA(buffer).GetString());
			else
				throw std::runtime_error(G3D::format("statusCode = %d", status));
		}
	}
}

#include "reflection/property.h"
#include "util/Log.h"
#include <G3D/format.h>

// Returns the local time of day in seconds.
double getLocalTimeOfDay()
{
	SYSTEMTIME time;
	GetLocalTime(&time);
	return (time.wHour * 60 + time.wMinute) * 60 + time.wMilliseconds * 0.001f;
}

// INFERRED: name is cdecl and takes ConstProperty by value.
void logProperty(RBX::Reflection::ConstProperty property)
{
	if (property.getDescriptor().hasStringValue())
	{
		RBX::Log::current()->writeEntry(
		    RBX::Log::Information, G3D::format("\t\t%s.%s: %s", property.getDescriptor().category.name.c_str(),
		                               property.getDescriptor().name.name.c_str(), property.getStringValue().c_str())
		                               .c_str());
	}
}

// the timestamp format strings.
static void timeStamp(std::ofstream& stream, bool includeDate)
{
	char buffer[256];

	SYSTEMTIME systemTime;
	GetLocalTime(&systemTime);

	if (includeDate)
	{
		sprintf(buffer, "%02u.%02u.%u ", systemTime.wDay, systemTime.wMonth, systemTime.wYear);
		stream << buffer;
	}

	sprintf(buffer, "%02u:%02u:%02u.%03u ", systemTime.wHour, systemTime.wMinute, systemTime.wSecond,
	    systemTime.wMilliseconds);
	stream << buffer;

	stream.flush();
}

namespace RBX
{
	// Log::provider (setLogProvider 005a6bb0 stores it; the registry labels that address G3D::_internal::_debugHook)
	ILogProvider* Log::provider;

	void Log::setLogProvider(ILogProvider* provider)
	{
		Log::provider = provider;
	}

	// Formats a byte count as B, KB, MB or GB.
	std::string Log::formatMem(unsigned bytes)
	{
		char buffer[64];
		if (bytes < 1000)
			sprintf(buffer, "%dB", bytes);
		else if (bytes < 1000 * 1000)
			sprintf(buffer, "%dKB", bytes / 1000);
		else if (bytes < 1000 * 1000 * 1000)
			sprintf(buffer, "%dMB", bytes / (1000 * 1000));
		else
			sprintf(buffer, "%dGB", bytes / (1000 * 1000 * 1000));

		return buffer;
	}

	// Formats a duration in seconds or milliseconds.
	std::string Log::formatTime(double time)
	{
		char buffer[64];
		if (time == 0.0)
			sprintf(buffer, "0s");

		if (time < 0.0)
			sprintf(buffer, "%.3gs", time);
		else if (time >= 0.1)
			sprintf(buffer, "%.3gs", time);
		else
			sprintf(buffer, "%.3gms", time * 1000.0);

		return buffer;
	}

	static const char* information = "          ";
	static const char* warning = " Warning: ";
	static const char* error = " Error:   ";

	// the 2008 entry writes to its own stream and each severity prints one prefix (no fall-through).
	void Log::writeEntry(Severity severity, const char* message)
	{
		::timeStamp(stream, false);

		switch (severity)
		{
		case Information:
			stream << information;
			break;
		case Warning:
			stream << warning;
			break;
		case Error:
			stream << error;
			break;
		}

		stream << message;
		stream << '\n';
		stream.flush();
	}

	// Opens the log file and writes a timestamped header with the log's name.
	Log::Log(const char* logFile, const char* name)
	    : name(name),
	      worstSeverity(Information),
	      logFile(logFile),
	      stream(logFile, 2, 64)
	{
		::timeStamp(stream, true);
		stream << "Log \"" << name << "\"\n";
		stream.flush();
	}

	Log::~Log()
	{
		::timeStamp(stream, true);
		stream << "End Log\n";
	}
}

#include "util/NormalId.h"

using G3D::Matrix3;
using G3D::Vector3;

namespace RBX
{
	// Returns the face on the other side of the same axis.
	NormalId normalIdOpposite(NormalId normalId)
	{
		return (NormalId)((normalId + NORM_X_NEG) % NORM_UNDEFINED);
	}

	// Per-face uvw -> object transforms.
	template <>
	Vector3 uvwToObject<NORM_X>(const Vector3& v)
	{
		return Vector3(v.z, v.y, -v.x);
	}

	template <>
	Vector3 uvwToObject<NORM_Y>(const Vector3& v)
	{
		return Vector3(-v.x, v.z, v.y);
	}

	template <>
	Vector3 uvwToObject<NORM_Z>(const Vector3& v)
	{
		return v;
	}

	template <>
	Vector3 uvwToObject<NORM_X_NEG>(const Vector3& v)
	{
		return Vector3(-v.z, v.y, v.x);
	}

	template <>
	Vector3 uvwToObject<NORM_Y_NEG>(const Vector3& v)
	{
		return Vector3(v.x, -v.z, v.y);
	}

	template <>
	Vector3 uvwToObject<NORM_Z_NEG>(const Vector3& v)
	{
		return Vector3(-v.x, v.y, -v.z);
	}

	// Builds the unit vector pointing along a face normal.
	Vector3 normalIdToVector3Internal(NormalId normalId)
	{
		Vector3 answer;
		answer.x = 0.0f;
		answer.y = 0.0f;
		answer.z = 0.0f;
		int axis = normalId % 3;
		if (normalId < NORM_X_NEG)
			answer[axis] = 1.0f;
		else
			answer[axis] = -1.0f;
		return answer;
	}

	// Maps an axis unit vector back to its face normal id.
	NormalId Vector3ToNormalId(const Vector3& v)
	{
		if (v.x == 1.0f)
			return NORM_X;
		if (v.y == 1.0f)
			return NORM_Y;
		if (v.z == 1.0f)
			return NORM_Z;
		if (v.x == -1.0f)
			return NORM_X_NEG;
		if (v.y == -1.0f)
			return NORM_Y_NEG;
		return v.z == -1.0f ? NORM_Z_NEG : NORM_UNDEFINED;
	}

	NormalId Matrix3ToNormalId(const Matrix3& m)
	{
		return Vector3ToNormalId(m.getColumn(2));
	}

	// Converts face-local UVW coordinates to object space for the given face.
	Vector3 uvwToObject(const Vector3& uvwPt, NormalId faceId)
	{
		switch (faceId)
		{
			case NORM_X:
				return uvwToObject<NORM_X>(uvwPt);
			case NORM_Y:
				return uvwToObject<NORM_Y>(uvwPt);
			case NORM_Z:
				return uvwToObject<NORM_Z>(uvwPt);
			case NORM_X_NEG:
				return uvwToObject<NORM_X_NEG>(uvwPt);
			case NORM_Y_NEG:
				return uvwToObject<NORM_Y_NEG>(uvwPt);
			case NORM_Z_NEG:
				return uvwToObject<NORM_Z_NEG>(uvwPt);
		}
		return Vector3::unitX();
	}

	// Converts object-space coordinates to face-local UVW for the given face.
	Vector3 objectToUvw(const Vector3& objectPt, NormalId faceId)
	{
		switch (faceId)
		{
			case NORM_X:
				return Vector3(-objectPt.z, objectPt.y, objectPt.x);
			case NORM_Y:
				return Vector3(-objectPt.x, objectPt.z, objectPt.y);
			case NORM_Z:
				return objectPt;
			case NORM_X_NEG:
				return Vector3(objectPt.z, objectPt.y, -objectPt.x);
			case NORM_Y_NEG:
				return Vector3(objectPt.x, objectPt.z, -objectPt.y);
			case NORM_Z_NEG:
				return Vector3(-objectPt.x, objectPt.y, -objectPt.z);
		}
		return Vector3::unitX();
	}

	// Returns the cached unit vector for a face normal.
	const Vector3& normalIdToVector3(NormalId normalId)
	{
		switch (normalId)
		{
			case NORM_X:
			{
				static const Vector3 x = normalIdToVector3Internal(NORM_X);
				return x;
			}
			case NORM_Y:
			{
				static const Vector3 y = normalIdToVector3Internal(NORM_Y);
				return y;
			}
			case NORM_Z:
			{
				static const Vector3 z = normalIdToVector3Internal(NORM_Z);
				return z;
			}
			case NORM_X_NEG:
			{
				static const Vector3 xn = normalIdToVector3Internal(NORM_X_NEG);
				return xn;
			}
			case NORM_Y_NEG:
			{
				static const Vector3 yn = normalIdToVector3Internal(NORM_Y_NEG);
				return yn;
			}
			case NORM_Z_NEG:
			{
				static const Vector3 zn = normalIdToVector3Internal(NORM_Z_NEG);
				return zn;
			}
		}
		return Vector3::zero();
	}

	Matrix3 normalIdToMatrix3Internal(NormalId normalId)
	{
		const Vector3 uInObject = uvwToObject(Vector3::unitX(), normalId);
		const Vector3 vInObject = uvwToObject(Vector3::unitY(), normalId);
		const Vector3 wInObject = uvwToObject(Vector3::unitZ(), normalId);
		return Matrix3(uInObject.x, vInObject.x, wInObject.x, uInObject.y, vInObject.y, wInObject.y, uInObject.z,
		    vInObject.z, wInObject.z);
	}

	// Returns the cached rotation matrix for a face normal.
	const Matrix3& normalIdToMatrix3(NormalId normalId)
	{
		switch (normalId)
		{
			case NORM_X:
			{
				static const Matrix3 x = normalIdToMatrix3Internal(NORM_X);
				return x;
			}
			case NORM_Y:
			{
				static const Matrix3 y = normalIdToMatrix3Internal(NORM_Y);
				return y;
			}
			case NORM_Z:
			{
				static const Matrix3 z = normalIdToMatrix3Internal(NORM_Z);
				return z;
			}
			case NORM_X_NEG:
			{
				static const Matrix3 xn = normalIdToMatrix3Internal(NORM_X_NEG);
				return xn;
			}
			case NORM_Y_NEG:
			{
				static const Matrix3 yn = normalIdToMatrix3Internal(NORM_Y_NEG);
				return yn;
			}
			case NORM_Z_NEG:
			{
				static const Matrix3 zn = normalIdToMatrix3Internal(NORM_Z_NEG);
				return zn;
			}
		}
		return Matrix3::identity();
	}

	Vector3 mapToUvw_Legacy(const Vector3& ptInObject, NormalId faceId)
	{
		return uvwToObject(ptInObject, faceId);
	}

	NormalId intToNormalId(int value)
	{
		return static_cast<NormalId>(value);
	}
}
