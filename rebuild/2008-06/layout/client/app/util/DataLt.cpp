// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <string>

namespace RBX
{
	class Guid
	{
	public:
		// INFERRED: scope node layout; string lives at +4 per the disassembly
		struct Scope
		{
			int reserved;
			std::string name;
		};

		struct Data
		{
			const Scope* scope;
			int index;

			bool operator<(const Data& other) const;
		};
	};

	bool Guid::Data::operator<(const Data& other) const
	{
		const Scope* o = other.scope;
		const Scope* s = scope;
		switch (s == o ? 0 : s->name.compare(o->name))
		{
		case -1:
			return true;
		case 0:
			return index < other.index;
		default:
			return false;
		}
	}

} // namespace RBX
