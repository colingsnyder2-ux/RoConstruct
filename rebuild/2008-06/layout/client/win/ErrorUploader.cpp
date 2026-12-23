// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "ErrorUploaderState.h"
#include "util/Http.h"
#include "util/standardout.h"
#include <boost/bind.hpp>
#include <boost/thread/recursive_mutex.hpp>
#include <fstream>
#include <queue>
#include <sstream>

ErrorUploader::ErrorUploader()
	: state(new data()), thread(boost::bind(&ErrorUploader::upload, state), "rbx_erroruploader")
{
}

inline ErrorUploader::~ErrorUploader()
{
}

RBX::worker_thread::work_result ErrorUploader::data::uploadNext(boost::shared_ptr<data> state)
{
	{
		std::string file;
		{
			boost::recursive_mutex::scoped_lock lock(state->sync);
			if (state->files.empty())
				return RBX::worker_thread::done;
			file = state->files.front();
		}
		try
		{
			std::string url = state->url + "?filename=" + file;
			std::fstream data(file.c_str(), std::ios_base::in | std::ios_base::binary);
			std::string response;
			RBX::Http(url).post(data, true, response);
		}
		catch (std::exception& e)
		{
			RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e);
		}
		{
			boost::recursive_mutex::scoped_lock lock(state->sync);
			state->files.pop();
		}
		return RBX::worker_thread::more;
	}
}
