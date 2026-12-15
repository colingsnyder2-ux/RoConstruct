// Browser platform provider for the 2008 Guid scope and monotonic index.
#include <emscripten.h>
#include "util/Guid.h"

namespace
{
	int nextGuidIndex = 0;
	EM_JS(void, writeBrowserGuid, (char* out, int capacity), {
		// randomUUID exists only in secure contexts (https/localhost); getRandomValues works on LAN http too.
		stringToUTF8('RBX' + Array.from(crypto.getRandomValues(new Uint8Array(16)), function(b) { return (b + 256).toString(16).slice(1); }).join(''), out, capacity);
	});
}

namespace RBX
{
	void Guid::generateGUID(std::string& result)
	{
		char buffer[36];
		writeBrowserGuid(buffer, sizeof(buffer));
		result.assign(buffer);
	}

	const Name& Guid::getLocalScope()
	{
		static const Name* scope = []() {
			std::string value;
			Guid::generateGUID(value);
			return &Name::declare(value.c_str(), -1);
		}();
		return *scope;
	}

	Guid::Guid()
	{
		data.scope = &getLocalScope();
		data.index = ++nextGuidIndex;
	}

	void Guid::assign(Data value)
	{
		data = value;
	}
}
