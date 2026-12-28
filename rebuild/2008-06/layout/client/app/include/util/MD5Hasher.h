// MD5Hasher.h
// Declares MD5HasherImpl.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "util/ContentProvider.h"
#include <windows.h>
#include <wincrypt.h>
#include <string>
#include <istream>

namespace RBX
{
	class MD5HasherImpl : public MD5Hasher
	{
	private:
		HCRYPTPROV hProv;     // +0x04
		HCRYPTHASH hHash;     // +0x08
		std::string result;   // +0x0c

	public:
		MD5HasherImpl();      // 0055c540 (out of line in the original)

		virtual void addData(const char* data, size_t nBytes);  // 0055c800
		virtual void addData(const std::string& data);          // 0055c740
		virtual void addData(std::istream& data);               // 0055c6a0
		virtual std::string toString();                         // 0055c710
		virtual const char* c_str();                            // 0055e320
	};
}
