// =============================================================================
// Players__ErrorUploaderUpload.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/Players__ErrorUploaderUpload.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "ErrorUploaderState.h"
#include <algorithm>
#include "util/Http.h"
#include "util/standardout.h"
#include <fstream>
#include <sstream>

void ErrorUploader::Upload(std::string url, bool synchronous)
{
	std::vector<std::string> files = LogManager::getMainLogManger()->archiveCrashLogs();
	{
		boost::recursive_mutex::scoped_lock lock(state->sync);
		state->url = url;
		for (unsigned int i = std::max<int>(0, files.size() - 12); i < files.size(); ++i)
			state->files.push(files[i]);
	}
	if (!synchronous)
		thread.wake();
	else
		while (upload(state) != RBX::worker_thread::done) {}
}

RBX::worker_thread::work_result ErrorUploader::upload(boost::shared_ptr<data> state)
{
	std::string file;
	{
		boost::recursive_mutex::scoped_lock lock(state->sync);
		if (state->files.empty()) {
			return RBX::worker_thread::done;
		}
		file = state->files.front();
	}

	try {
		std::string url = state->url;
		url += "?filename=";
		url += file;

		std::fstream data(file.c_str(), std::ios_base::in | std::ios_base::binary);
		unsigned int begin = data.tellg();
		data.seekg(0, std::ios_base::end);
		unsigned int end = data.tellg();
		if (end > begin) {
			data.seekg(0, std::ios_base::beg);
			std::string response;
			RBX::Http(url).post(data, true, response);
		}
		else {
			std::stringstream data("Empty!!!");
			std::string response;
			RBX::Http(url).post(data, true, response);
		}
	}
	catch (std::exception& e) {
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e);
	}

	{
		boost::recursive_mutex::scoped_lock lock(state->sync);
		state->files.pop();
	}

	return RBX::worker_thread::more;
}
