// =============================================================================
// Name.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/util/Name.h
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

#pragma once
#include <boost/noncopyable.hpp>
#include <boost/thread/mutex.hpp>
#include <boost/thread/once.hpp>
#include <string>
#include <map>

namespace RBX
{
	class Name : boost::noncopyable
	{
	private:
		// Nested class (donor Name.h): its own destructor ~NamMap 00553e60 deletes every Name; the static in namMap() is a NamMap.
		class NamMap : public std::map<std::string, Name*>
		{
		public:
			~NamMap();
		};

	private:
		int dictionaryIndex;
	public:
		const std::string name;

	public:
		int getDictionaryIndex() const { return dictionaryIndex; }

		bool empty() const { return &getNullName() == this; }
		const std::string& toString() const { return name; } // guess
		const char* c_str() const { return name.c_str(); } // guess
		int compare(const Name& other) const
		{
			return toString().compare(other.toString());
		}

		bool operator <(const RBX::Name& other) const
		{
			return this != &other && this->name < other.name;
		}
		bool operator >(const RBX::Name& other) const
		{
			return this != &other && this->name > other.name;
		}
		bool operator ==(const char* name) const
		{
			return this->name.compare(name) == 0;
		}
		bool operator ==(const std::string& name) const
		{
			return this->name.compare(name) == 0;
		}
		bool operator ==(const Name& other) const
		{
			return this == &other;
		}
		bool operator !=(const char* name) const;
		bool operator !=(const std::string& name) const;
		bool operator !=(const Name& other) const
		{
			return this != &other;
		}

	private:
		Name(const char* sName, int dictionaryIndex)
			: name(sName),
			  dictionaryIndex(dictionaryIndex)
		{}
	public:
		~Name() {}

	private:
		static boost::mutex& mutex();
		static std::map<int, Name*>& dictionary();
		static std::map<std::string, Name*>& namMap();  // returns the base: original mangling ?namMap@Name@RBX@@CAAAV?$map@...

	public:
		static const Name& getNullName();
		static const Name& declare(const char* sName, int dictionaryIndex);
		static const Name& lookup(int dictionaryIndex);
		static const Name& lookup(const char* sName);
		static const Name& lookup(const std::string& sName);
		static int compare(Name&, Name&);
	private:
		// NOTE: these have not been checked
		// TODO: these also need to support const char* inputs
		template<const char* sName>
		static const Name& doDeclare()
		{
			static const Name& n = declare(sName, -1);
			return n;
		}

		template<const char* sName>
		static void callDoDeclare()
		{
			doDeclare<sName>();
		}
 public:
 template<const char* sName> static const Name& declare() {
  static boost::once_flag flag=BOOST_ONCE_INIT;
  boost::call_once(&callDoDeclare<sName>,flag);
  return doDeclare<sName>();
 }

	};

	class INamed
	{
	public:
		virtual const Name& getName() const = 0;
	};

	template<typename DerivedClass, const char* ClassName>
	class Named : public DerivedClass
	{
	public:
		typedef Named<DerivedClass, ClassName> Base;

		Named()
			: DerivedClass()
		{
		}

		template<typename Arg0Type>
		Named(Arg0Type arg0)
			: DerivedClass(arg0)
		{
		}

		template<typename Arg0Type, typename Arg1Type>
		Named(Arg0Type arg0, Arg1Type arg1)
			: DerivedClass(arg0, arg1)
		{
		}

		template<typename Arg0Type, typename Arg1Type, typename Arg2Type>
		Named(Arg0Type arg0, Arg1Type arg1, Arg2Type arg2)
			: DerivedClass(arg0, arg1, arg2)
		{
		}

		virtual const Name& getName() const;

	public:
		static const Name& name();
	};
}
