// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// boost::throw_exception(const std::exception&) 0040a3f0 (the 2008 exe's non-template overload used by boost::any_cast's
// failure path): copy-constructs a std::bad_cast from the argument and throws it (throw info 008d15c4, bad_cast vftable 0080ba2c).
// INFERRED: the written form; the exe only holds the bad_cast copy + _CxxThrowException.
#include <exception>
#include <typeinfo>

namespace boost
{
	// the thrown type is a bad_cast-derived class (its vftable 0080ba2c is stored after the base copy)
	class bad_any_cast : public std::bad_cast
	{
	public:
		bad_any_cast(const std::exception& e) : std::bad_cast(static_cast<const std::bad_cast&>(e)) {}
	};

	void throw_exception(const std::exception& e)
	{
		throw bad_any_cast(e);
	}
}
