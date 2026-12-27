// ProfanityFilter.cpp
// Loads a word blacklist from file and checks whether text contains any blacklisted word.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "gui/ProfanityFilter.h"
#include <boost/algorithm/string.hpp>
#include <fstream>
#include "Network/Server2008.h"

namespace RBX
{
	namespace LDraw2Lua
	{
		std::string resolveMapPath(const char*);
	}

	bool WordList::ContainsProfanity(std::string word)
	{
		boost::algorithm::to_lower(word);
		return blacklist.find(word) != blacklist.end();
	}

	WordList::~WordList() {}

	WordList::WordList()
	{
		std::string fileName = LDraw2Lua::resolveMapPath("Fonts\\diogenes.fnt");
		std::ifstream file(fileName.c_str());
		std::string line;

		while (std::getline(file, line, '\n'))
		{
			boost::algorithm::to_lower(line);
			boost::algorithm::trim(line);
			blacklist.insert(line);
		}

		file.close();
	}

	ProfanityFilter::ProfanityFilter() {}

	ProfanityFilter::~ProfanityFilter() {}

	bool ProfanityFilter::ContainsProfanity(std::string text)
	{
		boost::algorithm::to_lower(text);

		std::vector<std::string> words;
		boost::algorithm::split(words, text, boost::algorithm::is_any_of(" !.?,:;><[]{}|\\/@#$%^&*()_-+=\""));

		for (unsigned int i = 0; i < words.size(); i++)
		{
			if (wordList.ContainsProfanity(words[i]))
				return true;
		}

		return false;
	}

	namespace Reflection
	{
#ifdef SERVER_HEADER_DECLARES_START
#endif
	}
}
#ifdef SERVER_HEADER_DECLARES_START
static RBX::Reflection::BoundFuncDesc<RBX::Network::Server, void(int, int), 2> f_start(&RBX::Network::Server::start,
    "Start", "port", 0, "threadSleepTime", 20, RBX::Reflection::FunctionDescriptor::AnyCaller);
#endif
static RBX::Reflection::BoundFuncDesc<RBX::Network::Server, void(int), 1> f_stop(&RBX::Network::Server::stop, "Stop",
    "blockDuration", 1000, RBX::Reflection::FunctionDescriptor::AnyCaller);

// INFERRED: object name; the binary records none.
static RBX::Reflection::BoundFuncDesc<RBX::Network::Server, int(), 0> f_getClientCount(
    &RBX::Network::Server::getClientCount, "GetClientCount", RBX::Reflection::FunctionDescriptor::AnyCaller);

RBX::Reflection::SignalDesc<RBX::Network::Server, void(std::string, boost::shared_ptr<RBX::Instance>)> RBX::Network::
    Server::event_IncommingConnection("IncommingConnection", "peer", "replicator");

// INFERRED: Replicator base destructor (RBX::Network::Replicator::~Replicator at 0x4b96b0)
