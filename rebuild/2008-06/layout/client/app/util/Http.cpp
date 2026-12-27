// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define _SCL_SECURE_NO_DEPRECATE // required to disable a warning
#include "util/Http.h"
#include <windows.h>
#include <atlutil.h>
#include <wininet.h>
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
#include <G3D/format.h>
#include <boost/iostreams/filtering_stream.hpp>
#include <boost/iostreams/copy.hpp>
#include <boost/iostreams/filter/gzip.hpp>
#include "util/ContentProvider.h"
#include <boost/iostreams/stream_buffer.hpp>

// Device class names from the RTTI of their boost.iostreams buffers: .?AV?$indirect_streambuf@VWiniInetRequest_source@@ / .?AV?$stream_buffer@VWiniInetRequest_source@@ (sic) and
// .?AV?$stream_buffer@UString_sink@@. read() shares one failure block for both early exits (hence the goto) and
// throws through a named message string; the WinHttp source reuses the WinINet message text (string bytes in the image).
class WiniInetRequest_source : public boost::iostreams::device<boost::iostreams::input>
{
private:
	HINTERNET request;

public:
	WiniInetRequest_source(HINTERNET request) : request(request) {}

public:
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

		~WinInetHandle() { InternetCloseHandle(handle); }

		operator HINTERNET() const { return handle; }
	};

	// 005f9c30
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
		{
			WinInetHandle connection = InternetConnectA(session, crack.GetHostName(), crack.GetPortNumber(),
			    crack.GetUserNameA(), crack.GetPassword(), INTERNET_SERVICE_HTTP, 0, TRUE);
			{
				ATL::CStringA path = crack.GetUrlPath();
				path += crack.GetExtraInfo();
				WinInetHandle request =
				    HttpOpenRequestA(connection, isPost ? "POST" : "GET", path.GetString(), NULL, NULL, NULL,
				        INTERNET_FLAG_EXISTING_CONNECT | INTERNET_FLAG_KEEP_CONNECTION | INTERNET_FLAG_NEED_FILE, TRUE);
				{
					if (!request)
						throw std::runtime_error(G3D::format("HttpOpenRequest failed for %s", url.c_str()));
					if (additionalHeaders)
						checkHttpResult(HttpAddRequestHeadersA(request, additionalHeaders,
						                   (int)strlen(additionalHeaders), HTTP_ADDREQ_FLAG_ADD) == TRUE,
						    "HttpAddRequestHeaders failed");
					const char* acceptEncodingHeader = "Accept-Encoding: gzip\r\n";
					checkHttpResult(HttpAddRequestHeadersA(request, acceptEncodingHeader,
					                   (int)strlen(acceptEncodingHeader), HTTP_ADDREQ_FLAG_ADD) == TRUE,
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
							checkHttpResult(HttpAddRequestHeadersA(request, firstHeader.c_str(), (int)firstHeader.size(),
							                   HTTP_ADDREQ_FLAG_ADD) == TRUE,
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
						checkHttpResult(HttpQueryInfoA(request, HTTP_QUERY_STATUS_CODE | HTTP_QUERY_FLAG_NUMBER, &status,
						                   &length, NULL) == TRUE,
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
			}
		}
	}
}

// Authentic Boost 1.34.1 stream buffers used by the native HTTP transport.
// Original destructor ranges: 005f73e0 (compressor), 005f75b0 (decompressor).
// Source identity remains subject to original RTTI/reference verification.

template class boost::iostreams::stream_buffer<boost::iostreams::basic_gzip_compressor<std::allocator<char> >,
    std::char_traits<char>, std::allocator<char>, boost::iostreams::output>;
template class boost::iostreams::stream_buffer<boost::iostreams::basic_gzip_decompressor<std::allocator<char> >,
    std::char_traits<char>, std::allocator<char>, boost::iostreams::input>;

// Boost 1.34.1 filtering streams; pending source identity and ABI proof.
template class boost::iostreams::filtering_stream<boost::iostreams::output>;
template class boost::iostreams::filtering_stream<boost::iostreams::input>;

namespace RBX
{
	int httpTransportMode = -1;

	void setHttpTransportMode(int mode)
	{
		httpTransportMode = mode;
	}

	bool skipTrustCheck;
	boost::once_flag trustCheckOnce = BOOST_ONCE_INIT;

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
}

static __forceinline bool isVistaOrLater()
{
	OSVERSIONINFOA v;
	memset(&v.dwMajorVersion, 0, 0x90);
	v.dwOSVersionInfoSize = sizeof(v);
	GetVersionExA(&v);
	return v.dwMajorVersion >= 6;
}

struct HttpNegotiation
{
	std::string token;
	std::string negotiate(const char* address, const char* suggestion);
};

std::string HttpNegotiation::negotiate(const char* address, const char* suggestion)
{
	try
	{
		static bool vista = isVistaOrLater();
		if (!vista)
			return std::string("");
		std::string result;
		std::string url(address);
		{
			if (suggestion)
			{
				url += "?suggest=";
				url += suggestion;
			}
			RBX::Http http(url.c_str());
			http.additionalHeaders = "RBXAuthenticationNegotiation:";
			http.additionalHeaders += token;
			http.additionalHeaders += "\r\n";
			http.get(result);
		}
		return result;
	}
	catch (...)
	{
		return std::string("");
	}
}

// Request and read bodies match; other stream helpers and runtime ABI remain unverified.

namespace RBX
{
	extern char nativeAcceptEncodingHeader[];

	struct NativeInternetHandle
	{
		HINTERNET value;

		NativeInternetHandle(HINTERNET v) : value(v) {}

		~NativeInternetHandle() { InternetCloseHandle(value); }

		operator HINTERNET() const { return value; }
	};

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
		NativeInternetHandle session = InternetOpenA("Roblox/WinInet", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
		{
			NativeInternetHandle connection = InternetConnectA(session, crack.GetHostName(), crack.GetPortNumber(),
			    crack.GetUserNameA(), crack.GetPassword(), INTERNET_SERVICE_HTTP, 0, TRUE);
			{
				ATL::CStringA path = crack.GetUrlPath();
				path += crack.GetExtraInfo();
				NativeInternetHandle request =
				    HttpOpenRequestA(connection, isPost ? "POST" : "GET", path.GetString(), NULL, NULL, NULL,
				        INTERNET_FLAG_EXISTING_CONNECT | INTERNET_FLAG_KEEP_CONNECTION | INTERNET_FLAG_NEED_FILE, TRUE);
				{
					if (!request)
						throw std::runtime_error(G3D::format("HttpOpenRequest failed for %s", url.c_str()));
					if (additionalHeaders)
						checkHttpResult(HttpAddRequestHeadersA(request, additionalHeaders,
						                    (int)strlen(additionalHeaders), HTTP_ADDREQ_FLAG_ADD) == TRUE,
						    "HttpAddRequestHeaders failed");
					checkHttpResult(HttpAddRequestHeadersA(request, nativeAcceptEncodingHeader,
					                    (int)strlen(nativeAcceptEncodingHeader), HTTP_ADDREQ_FLAG_ADD) == TRUE,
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
			}
		}
	}

	char nativeAcceptEncodingHeader[] = "Accept-Encoding: gzip\r\n";
}

bool RBX::Http::isRobloxSite(const char* url)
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

void RBX::Http::checkHttpResult(bool success, const char* message)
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

bool RBX::Http::isScript(const char* url)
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

namespace RBX
{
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

	void initializeTrustCheck();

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
		default: {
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

		~WinHttpHandle() { WinHttpCloseHandle(value); }

		operator HINTERNET() const { return value; }
	};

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
		{
			checkHttpResult(session != NULL, "WinHttpOpen");
			bool secure = crack.GetScheme() == ATL_URL_SCHEME_HTTPS;
			WinHttpHandle connection =
			    WinHttpConnect(session, ATL::CComBSTR(ATL::CStringA(crack.GetHostName())), crack.GetPortNumber(), 0);
			{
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
	}
}

template class boost::iostreams::stream_buffer<boost::iostreams::basic_null_device<char, boost::iostreams::output>,
    std::char_traits<char>, std::allocator<char>, boost::iostreams::output>;
template class boost::iostreams::stream_buffer<boost::iostreams::basic_null_device<char, boost::iostreams::input>,
    std::char_traits<char>, std::allocator<char>, boost::iostreams::input>;
