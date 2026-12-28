// ProfanityFilter.h
// Declares WordList, ProfanityFilter.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
#include <set>
#include <string>

namespace RBX
{
	class WordList
	{
	private:
		std::set<std::string> blacklist;

	public:
		WordList();
		~WordList();
		bool ContainsProfanity(std::string text);
	};

	class ProfanityFilter
	{
	private:
		WordList wordList;

	public:
		ProfanityFilter();
		~ProfanityFilter();
		bool ContainsProfanity(std::string text);
	};
}
