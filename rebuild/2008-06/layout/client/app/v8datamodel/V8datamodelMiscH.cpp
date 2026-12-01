// 004b3750: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/Backpack.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sBackpack>();

// ErrorUploader (2008 ctor 0044d610, dtor 0044a830; header rebuild/2008-06/native-headers/CRobloxApp.h).
// Body ported from the Dec 2007 client decomp (OpenRBX Client/win/ErrorUploader.{h,cpp}, ROBLOX 0x004520c0 /
// 0x0041e020), same 0x1c object layout (shared state + worker_thread). The 2008 state is 72 bytes vs 0x3c in
// 2007; the private fields below are the 2007 ones (behavioural, not byte-verified).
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

ErrorUploader::~ErrorUploader()
{
}

// 2007: ErrorUploader::run (ROBLOX 0x0041e020)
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
