// API.h
// Declares API.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
#include <string>

namespace RBX
{
	namespace Network
	{
		class API
		{
		public:
			static std::string version;

			static void init(const char* version);
		};
	}
}
