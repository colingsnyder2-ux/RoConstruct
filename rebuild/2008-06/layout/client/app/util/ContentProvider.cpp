// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Object.inl"
#include "v8tree/Service.inl"
namespace RBX { extern char sContentProvider[]; }
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

// INFERRED: out-of-line placement from the binary (addresses beside fromAssets 0055bd80 in the ContentId unit).
#define isAsset isAsset() const; bool unitInlineIsAsset
#define isHttp isHttp() const; bool unitInlineIsHttp
#include "util/NativeContentProvider.h"
#include "util/Http.h"
#include <G3D/format.h>
#include "v8xml/SerializerV2.h"
#include "util/ImageContent.h"
#include <boost/iostreams/copy.hpp>
#include <shlobj.h>
#include <boost/thread/once.hpp>
#include "util/StandardOut.h"
#include "util/LDrawMapRoot.h"
#include <atlpath.h>
#include "util/FileSystem.h"
#include "util/MD5Hasher2008.h"
#include "util/ContentProvider.h"
#include "AppUnit55CContentTemplates.impl.h"
#undef isAsset
#undef isHttp

// INFERRED: RBX::ContentProvider::sub_00562730 (placeholder name for 00562730 from the identity tier; body from assembly)

namespace RBX
{
	// INFERRED: 0055f4f0 is an out-of-line stream copy helper (istream, ostream, chunk size); a boost iostreams copy, not recovered here
	void __cdecl copyStream(std::istream& in, std::ostream& out, int chunk);

	boost::shared_ptr<const std::string> ContentProvider::sub_00562730(const ContentId& id)
	{
		CachedContent* content = loadContent(id, 1, NULL);
		if (!content)
			return boost::shared_ptr<const std::string>();
		boost::mutex::scoped_lock lock(contentCacheMutex);
		if (!content->data) {
			std::ifstream file(content->filename->c_str(), std::ios::in | std::ios::binary, _SH_DENYNO);
			std::ostringstream data(std::ios::out);
			copyStream(file, data, 0x1000);
			content->data.reset(new std::string(data.str()));
		}
		return content->data;
	}
}

namespace RBX
{
	bool ContentProvider::hasContent(ContentId id)
	{
		return loadContent(id, 0, 0) != 0;
	}

	// 00562670: original name from the requestContentFile alias another unit calls through (identity: iOS 2013 ContentProvider::requestContentFile); body from assembly

	void ContentProvider::requestContentFile(const ContentId& id, ::RBX::RequestResult& result, std::string& filename)
	{
		CachedContent* content = loadContent(id, 1, NULL);
		if (!content) {
			if (id.isHttp() && !isUrlBad(id.c_str())) {
				result = (::RBX::RequestResult)0;
				return;
			}
			result = (::RBX::RequestResult)2;
			return;
		}
		if (!registerFile(content)) {
			result = (::RBX::RequestResult)2;
			return;
		}
		filename = *content->filename;
		result = (::RBX::RequestResult)1;
	}

	ContentId ContentId::fromAssets(const char* path) {
		std::string prefix("rbxasset://");
		return ContentId(prefix + path);
	}
}

namespace RBX
{
	void readContent(RequestCallback, RequestResult, boost::shared_ptr<const std::string>);
	worker_thread::work_result ContentProvider::processRequests()
	{
		ContentRequest request;
		{
			boost::mutex::scoped_lock lock(requestSync);
			if (requestQueue.empty()) return worker_thread::done;
			request = requestQueue.front();
		}
		boost::shared_ptr<std::string> text(new std::string);
		::RBX::RequestResult result;
		try {
			try {
				Http(request.id.toString()).get(*text);
				result = Succeeded;
			} catch (std::exception&) {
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
		} catch (std::exception& error) {
			StandardOut::singleton()->print(MESSAGE_ERROR, "Content failed for %s because %s", request.id.c_str(), error.what());
		}
		std::for_each(request.callbacks.begin(), request.callbacks.end(), boost::bind(&::RBX::readContent, _1, result, text));
		{
			boost::mutex::scoped_lock lock(requestSync);
			requestQueue.erase(requestQueue.begin());
		}
		return worker_thread::more;
	}
	template<> Reflection::ClassDescriptor& Reflection::Described<ContentProvider, sContentProvider,
		NonFactoryProduct<Instance, sContentProvider> >::classDescriptor() {
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), RBX::sContentProvider);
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
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.

namespace RBX
{
	ContentProvider::FailedUrl::FailedUrl(const char* value)
		: url(value), expiration(boost::posix_time::second_clock::local_time() + boost::posix_time::minutes(5))
	{
	}

	bool ContentProvider::isUrlBad(const char* url)
	{
		boost::mutex::scoped_lock lock(requestSync);
		std::list<FailedUrl>::iterator end = failedUrls.end();
		std::list<FailedUrl>::iterator iter = failedUrls.begin();
		for (; iter != end; iter++) {
			if (boost::posix_time::second_clock::local_time() >= iter->expiration) {
				failedUrls.erase(iter, end);
				return false;
			} else if (iter->url == url) {
				return true;
			}
		}
		return false;
	}
}

namespace RBX
{
	// dd: definition dropped, defined in Fn_00561f20.obj: std::auto_ptr<std::istream> ContentProvider::getContent(ContentId id)

	std::string ContentProvider::getFile(ContentId ticket)
	{
		CachedContent* content = loadContent(ticket, /* SyncHttpRequest */ 2, 0);
		if (content && registerFile(content))
			return *content->filename;
		throw std::runtime_error(G3D::format("Unable to load %s", ticket.c_str()));
	}
}

namespace RBX
{
	void ContentProvider::load(ContentId id, std::vector<boost::shared_ptr<Instance> >& instances)
	{
		boost::scoped_ptr<std::istream> stream(getContent(id));
		TextXmlParser machine(stream->rdbuf());
		boost::scoped_ptr<XmlElement> root(machine.parse());
		SerializerV2().loadInstances(root.get(), instances);
	}
}

namespace RBX
{
	bool ContentProvider::registerFile(CachedContent* item)
	{
		CachedContent temp;
		{
			boost::mutex::scoped_lock lock(contentCacheMutex);
			temp = *item;
		}
		if (!temp.filename) {
			std::istringstream stream(*temp.data);
			ContentId hash = registerImageContent(stream, Name::getNullName());
			std::string filename = findHashFile(hash);
			if (filename.empty()) return false;
			temp.filename.reset(new std::string(filename));
			boost::mutex::scoped_lock lock(contentCacheMutex);
			*item = temp;
		}
		return true;
	}
}

namespace RBX
{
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

namespace RBX
{
	void readContent(RequestCallback callback, RequestResult result, boost::shared_ptr<const std::string> text)
	{
		try {
			std::istringstream input(*text);
			callback(result, input);
		} catch (std::exception& error) {
			StandardOut::singleton()->print(MESSAGE_ERROR, "ContentProvider callback exception: %s", error.what());
		}
	}
}

namespace RBX { namespace LDraw2Lua {
		extern boost::once_flag assetFolderOnce;
		extern std::string assetFolder;
		void initializeAssetFolder();

		std::string originalAssetFolder()
		{
			boost::call_once(&initializeAssetFolder, assetFolderOnce);
			return assetFolder;
		}

		std::string resolveMapPath(const char* path)
		{
			typedef std::string (__cdecl *Append)(const std::string&, const char*);
			Append append = &std::operator+<char, std::char_traits<char>, std::allocator<char> >;
			return static_cast<const std::string&>(append(originalAssetFolder(), path));
		}
	} }

// INFERRED: this is a boost::function small-object functor manager
// (clone / destroy / check-type). The 16-byte buffer is copied on clone.
struct fn_buffer_0055cfa0 {
	union {
		const std::type_info* type;
		void* obj_ptr;
	};
	unsigned int d1;
	unsigned int d2;
	unsigned int d3;
};

// INFERRED: stand-in for the functor type whose type_info lives at 0x944328.
struct fn_functor_0055cfa0 {
	int unused[4];
};

extern "C" void fn_0055cfa0(const fn_buffer_0055cfa0* in, fn_buffer_0055cfa0* out, int op)
{
	if (op == 0) {
		// clone
		if (out) {
			out->obj_ptr = in->obj_ptr;
			out->d1 = in->d1;
			out->d2 = in->d2;
			out->d3 = in->d3;
		}
		return;
	}
	if (op == 1) {
		// destroy: trivial functor, nothing to do
		return;
	}
	// check_functor_type
	if (*out->type == typeid(fn_functor_0055cfa0))
		out->obj_ptr = (void*)in;
	else
		out->obj_ptr = 0;
}

void RBX::ContentProvider::sub_00562530(const ContentId& id, boost::function<void(::RBX::RequestResult, std::istream&)> callback)
{
	CachedContent* content = loadContent(id, 1, &callback);
	if (content)
	{
		if (content->data)
		{
			callback((::RBX::RequestResult)1, static_cast<std::istream&>(std::istringstream(*content->data, std::ios_base::in)));
		}
		else
		{
			callback(
				(::RBX::RequestResult)1,
				static_cast<std::istream&>(std::ifstream(content->filename->c_str(), std::ios_base::in | std::ios_base::binary, _SH_DENYNO)));
		}
	}
}

template class boost::_bi::list1<boost::_bi::value<RBX::ContentProvider *> >;
template class boost::_bi::value<RBX::ContentProvider *>;
template class boost::_bi::value<boost::shared_ptr<std::string > >;
template class boost::_bi::value<enum RBX::RequestResult>;
template class boost::function2<void,enum RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &,std::allocator<void> >;
template class boost::function<void(enum RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &),std::allocator<void> >;
template class boost::shared_ptr<std::string >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::ContentProvider::FailedUrl> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::ContentRequest> >;
template class std::_Container_base_aux_alloc_real<std::allocator<boost::function<void(enum RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &),std::allocator<void> > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::ContentId const ,RBX::ContentProvider::CachedContent> > >;
template class std::_Tree<std::_Tmap_traits<RBX::ContentId,RBX::ContentProvider::CachedContent,std::less<RBX::ContentId>,std::allocator<std::pair<RBX::ContentId const ,RBX::ContentProvider::CachedContent> >,0> >;
template class std::_Vector_const_iterator<boost::function<void(enum RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &),std::allocator<void> >,std::allocator<boost::function<void(enum RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &),std::allocator<void> > > >;
template class std::_Vector_iterator<boost::function<void(enum RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &),std::allocator<void> >,std::allocator<boost::function<void(enum RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &),std::allocator<void> > > >;
template class std::allocator<RBX::ContentProvider::FailedUrl>;
template class std::allocator<RBX::ContentRequest>;
template class std::allocator<std::_List_nod<RBX::ContentProvider::FailedUrl,std::allocator<RBX::ContentProvider::FailedUrl> >::_Node *>;
template class std::allocator<std::_List_nod<RBX::ContentRequest,std::allocator<RBX::ContentRequest> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ContentId,RBX::ContentProvider::CachedContent,std::less<RBX::ContentId>,std::allocator<std::pair<RBX::ContentId const ,RBX::ContentProvider::CachedContent> >,0> >::_Node *>;
template class std::allocator<std::pair<RBX::ContentId const ,RBX::ContentProvider::CachedContent> >;
template class std::vector<boost::function<void(enum RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &),std::allocator<void> >,std::allocator<boost::function<void(enum RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &),std::allocator<void> > > >;
template class boost::date_time::base_time<boost::posix_time::ptime,boost::date_time::counted_time_system<boost::date_time::counted_time_rep<boost::posix_time::millisec_posix_time_system_config> > >;
template class boost::date_time::counted_time_system<boost::date_time::counted_time_rep<boost::posix_time::millisec_posix_time_system_config> >;
template class boost::date_time::date<boost::gregorian::date,boost::gregorian::gregorian_calendar,boost::date_time::date_duration<boost::date_time::duration_traits_adapted> >;
template class boost::date_time::gregorian_calendar_base<boost::date_time::year_month_day_base<boost::gregorian::greg_year,boost::gregorian::greg_month,boost::gregorian::greg_day>,unsigned long>;
template class boost::date_time::int_adapter<__int64>;
template class boost::scoped_ptr<XmlElement>;
template class boost::scoped_ptr<std::basic_istream<char,std::char_traits<char> > >;
template class std::auto_ptr<std::basic_istream<char,std::char_traits<char> > >;
template void RBX::ServiceProvider::callDoGetClassIndex<RBX::ContentProvider>();

bool RBX::ContentProvider::isUrl(const std::string& value)
{
	if (value.find("http://") == 0)
	return true;
	bool https = value.find("https://") == 0;
	return https;
}

namespace RBX
{
#if 1 // util/ContentProvider.h now declares MD5Hasher::convertToLegacyHash (INFERRED), so the body is enabled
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
#endif
}

namespace RBX
{
	std::auto_ptr<std::istream> ContentProvider::getContent(ContentId id)
	{
		CachedContent* content = loadContent(id, 2, 0);
		if (!content)
			throw std::runtime_error(G3D::format("Unable to load %s", id.c_str()));
		if (content->data)
			return std::auto_ptr<std::istream>(new std::istringstream(*content->data, std::ios::in));
		return std::auto_ptr<std::istream>(new std::ifstream(content->filename->c_str(), std::ios::in | std::ios::binary));
	}
}

namespace RBX
{
	ContentId ContentId::fromAssets(const std::string& filePath) {
		return fromAssets(filePath.c_str());
	}
}

namespace RBX
{
	template ContentProvider* ServiceProvider::create<ContentProvider>() const; // 0041eea0
}

namespace RBX
{
	template const Name& NonFactoryProduct<Instance, sContentProvider>::getClassName() const;
}

namespace RBX
{
	namespace LDraw2Lua
	{
		std::auto_ptr<LDraw2RobloxMapRoot> currentMap;
		boost::once_flag assetFolderOnce = BOOST_ONCE_INIT;
		std::string assetFolder;

		void initializeAssetFolder()
		{
			char path[MAX_PATH];
			if (SHGetFolderPathAndSubDirA(NULL, CSIDL_COMMON_APPDATA, NULL, 0, "Roblox\\content\\", path) == S_OK)
				assetFolder = path;
			else
				StandardOut::singleton()->print(MESSAGE_WARNING, "Failed to get asset folder from registry");
		}
	}
}

template class std::auto_ptr<RBX::LDraw2Lua::LDraw2RobloxMapRoot>;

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

namespace RBX
{
	typedef std::vector<boost::shared_ptr<Instance> > LoadedInstances;
	typedef boost::function<void(ContentProvider::RequestResult, boost::shared_ptr<LoadedInstances>)> LoadedCallback;

	// 00561530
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

	// 00562f70
	void ContentProvider::load(const ContentId& id, LoadedCallback callback)
	{
		sub_00562530(id, boost::bind(&loadInstances, _1, _2, callback));
	}
}

namespace RBX
{
	std::string nativeAssetFolderPath; // 009740f0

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
		nativeAssetFolderPath = path;
	}

	std::string ContentProvider::assetFolder() const
	{
		return nativeAssetFolderPath;
	}
}

struct __declspec(novtable) Thunk_00561320
    : std::_Tree<class std::_Tmap_traits<class RBX::ContentId, struct RBX::ContentProvider::CachedContent,
          struct std::less<class RBX::ContentId>,
          class std::allocator<
              struct std::pair<class RBX::ContentId const, struct RBX::ContentProvider::CachedContent> >,
          0> >
{
	~Thunk_00561320();
};

Thunk_00561320::~Thunk_00561320() {}

namespace RBX
{
	bool operator!=(const ContentId& a, const ContentId& b)
	{
		return a.toString() != b.toString();
	}

	// INFERRED: no exe function exists for ContentId operator== (the neighbours < 0055bd50 and != 0055bd60 are the only out-of-line
	bool operator==(const ContentId& a, const ContentId& b)
	{
		return a.toString() == b.toString();
	}
}

// ---- merged from FunctorManagerManagerManage.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: std::allocator<void> (boost default) over the byte-identical [('ctor', 'function', 'fb')]
#include "util/RunStateOwner.h"
#include "v8datamodel/ModelInstance.h"
#include "Network/Players.h"

typedef boost::_bi::bind_t<void,
    void (*)(boost::shared_ptr<RBX::Instance>, boost::shared_ptr<RBX::RunService>, RBX::ContentProvider::RequestResult,
        boost::shared_ptr<
            std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > >),
    boost::_bi::list4<boost::_bi::value<boost::shared_ptr<RBX::ModelInstance> >,
        boost::_bi::value<boost::shared_ptr<RBX::RunService> >, boost::arg<1>, boost::arg<2> > >
    F;
template boost::slot<boost::function<void(RBX::ContentProvider::RequestResult,
                                         boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>,
                                             std::allocator<boost::shared_ptr<RBX::Instance> > > >),
    std::allocator<void> > >::slot(const F&); // emits the function constructor at 00493210 as its callee

namespace boost
{
	template<class Target, class Source>
	Target polymorphic_cast(Source* x);

}

class XmlElement;

typedef boost::_bi::bind_t<void, void(__cdecl*)(const RBX::Network::AbuseReport::Message&, XmlElement*),
    boost::_bi::list2<boost::arg<1>, boost::_bi::value<XmlElement*> > >
    AbuseVisitFn;

typedef std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> > AbuseMsgList;

template AbuseVisitFn std::for_each<AbuseMsgList::_Iterator<1>, AbuseVisitFn>(
    AbuseMsgList::_Iterator<1> first, AbuseMsgList::_Iterator<1> last, AbuseVisitFn f);

typedef boost::shared_ptr<void> Shared;

namespace RBX
{
	void __cdecl makeGuidString(std::string& s);
}

struct S
{
	std::string first;
	std::string second;
	Shared owner;
	Shared empty;
	S(const char* text, Shared value);
};

S::S(const char* text, Shared value) : first(), second(text), owner(value), empty()
{
	RBX::makeGuidString(first);
}

template void std::list<RBX::Network::AbuseReport::Message,
    std::allocator<RBX::Network::AbuseReport::Message> >::_Incsize(std::list<RBX::Network::AbuseReport::Message,
    std::allocator<RBX::Network::AbuseReport::Message> >::size_type);

// ---- merged from ContentProviderUnlock.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

struct ContentProvider
{
	int value;
	unsigned char flag;
	int count;
	void f();
};

void ContentProvider::f()
{
	if (--count != 0)
		return;

	if (flag)
		ReleaseMutex((void*)value);
	else
		LeaveCriticalSection((LPCRITICAL_SECTION)value);
}

// ---- merged from ValueDtor.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
struct String_00562670
{
	unsigned int reserved;

	union {
		char buffer[16];
		char* pointer;
	} storage;

	unsigned int length;
	unsigned int capacity;
	__declspec(dllimport) String_00562670(const String_00562670&);
	__declspec(dllimport) ~String_00562670();
};

extern String_00562670*(__thiscall* copyString)(String_00562670*, const String_00562670&);
extern String_00562670*(__thiscall* assignString)(String_00562670*, const String_00562670&);

struct Value
{
	String_00562670 text;
	unsigned int tag;

	Value(const Value& other);
	bool valid() const;
};

inline Value::Value(const Value& other) : text(other.text)
{
	tag = other.tag;
}

struct Node_00562670
{
	unsigned int reserved[2];
	String_00562670* text;
};

struct S_00562670
{
	Node_00562670* find(Value value, int mode, int flags);
	bool fallback(const char* text);
	bool accept(Node_00562670* node);
	void f(const Value& value, int* result, String_00562670& output);
};

void S_00562670::f(const Value& value, int* result, String_00562670& output)
{
	Node_00562670* node = find(value, 1, 0);
	if (!node)
	{
		if (value.valid())
		{
			const char* text;
			if (value.text.capacity >= 16)
				text = value.text.storage.pointer;
			else
				text = value.text.storage.buffer;
			if (!fallback(text))
			{
				*result = 0;
				return;
			}
		}
		*result = 2;
		return;
	}

	if (!accept(node))
	{
		*result = 2;
		return;
	}

	assignString(&output, *node->text);
	*result = 1;
}

namespace boost
{
	template<>
	template<>
	function0<RBX::worker_thread::work_result, std::allocator<boost::function_base> >::function0(
	    ContentProviderBind target, int) throw()
	    : function_base()
	{
		this->assign_to(target);
	}
}

typedef char CallbackAbi32[sizeof(RBX::RequestCallback) == 32 ? 1 : -1];
typedef char Function0Abi32[sizeof(boost::function0<RBX::worker_thread::work_result>) == 32 ? 1 : -1];
typedef char BindingAbi16[sizeof(ContentProviderBind) == 16 ? 1 : -1];
typedef char FunctorOffset8[offsetof(boost::function_base, functor) == 8 ? 1 : -1];

template class boost::_mfi::mf0<enum RBX::worker_thread::work_result, RBX::ContentProvider>;
