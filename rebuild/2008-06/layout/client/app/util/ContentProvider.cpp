// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
namespace RBX { extern char sContentProvider[]; }
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

// INFERRED: out-of-line placement from the binary (addresses beside fromAssets 0055bd80 in the ContentId unit).
#define isAsset isAsset() const; bool unitInlineIsAsset
#define isHttp isHttp() const; bool unitInlineIsHttp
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
#include <string>
#include <typeinfo>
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
	template<class Class> size_t ServiceProvider::doGetClassIndex() { static size_t index = newIndex(); return index; }
	template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }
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
	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::className() { return Name::declare<N>(); }

	template<class Class> size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class Class> Class* ServiceProvider::find() const
	{
		size_t index = getClassIndex<Class>();
		Class* service;
		if (index + 1 > serviceArray.size())
		{
			serviceArray.resize(index + 1, boost::shared_ptr<Instance>());
			service = NULL;
		}
		else
		{
			service = static_cast<Class*>(serviceArray[index].get());
			if (service != NULL)
				return service;
		}
		boost::shared_ptr<Instance> item = findServiceByClassName(Class::className());
		if (!item)
			return NULL;
		service = static_cast<Class*>(item.get());
		serviceArray[index] = item;
		return service;
	}

	template<class Class> Class* ServiceProvider::create() const
	{
		Class* service = find<Class>();
		if (service == NULL)
		{
			boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
			service = value.get();
			size_t index = getClassIndex<Class>();
			serviceArray[index] = value;
			service->setParent(const_cast<ServiceProvider*>(this));
		}
		return service;
	}

	template ContentProvider* ServiceProvider::create<ContentProvider>() const; // 0041eea0
}
