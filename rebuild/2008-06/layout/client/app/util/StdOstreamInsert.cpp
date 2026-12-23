// =============================================================================
// StdOstreamInsert.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/StdOstreamInsert.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

namespace std
{
	template<class E> struct char_traits;

	template<> struct __declspec(dllimport) char_traits<char> {
		static unsigned int __cdecl length(const char*) { return 0; }
		static int __cdecl eof() { return -1; }
		static bool __cdecl eq_int_type(const int&, const int&) { return false; }
	};

	class __declspec(dllimport) ios_base {
	public:
		int width() const { return 0; }
		int width(int);
		int flags() const;
	};

	template<class C, class T> class basic_streambuf {
	public:
		__declspec(dllimport) int sputc(C);
		__declspec(dllimport) int sputn(const C*, int);
	};

	template<class C, class T> class basic_ios : public ios_base {
	public:
		char reserved[48];
		C fill_character;

		__declspec(dllimport) basic_streambuf<C, T>* rdbuf() const;
		__declspec(dllimport) void setstate(int, bool = false);
	};

	template<class C, class T> class basic_ostream
		: virtual public basic_ios<C, T> {
	public:
		class sentry {
		public:
			basic_ostream* stream;
			bool ready;

			explicit sentry(basic_ostream&);
			~sentry();
		};
	};

	template<class T>
	basic_ostream<char, T>& __cdecl operator<<(basic_ostream<char, T>& stream, const char* text)
	{
		int state = 0;
		int length = static_cast<int>(T::length(text));
		int padding = 0;

		if (stream.width() > 0 && stream.width() > length)
			padding = stream.width() - length;

		typename basic_ostream<char, T>::sentry guard(stream);
		if (!guard.ready) {
			state = 4;
		} else {
			try {
				if ((stream.flags() & 0x1c0) != 0x40) {
					for (; padding > 0; --padding) {
						char fill = stream.fill_character;
						int result = stream.rdbuf()->sputc(fill);
						int end = T::eof();
						if (T::eq_int_type(end, result)) {
							state |= 4;
							break;
						}
					}
				}

				if (state == 0) {
					if (stream.rdbuf()->sputn(text, length) != length) {
						state = 4;
					} else {
						for (; padding > 0; --padding) {
							char fill = stream.fill_character;
							int result = stream.rdbuf()->sputc(fill);
							int end = T::eof();
							if (T::eq_int_type(end, result)) {
								state |= 4;
								break;
							}
						}
					}
				}

				stream.width(0);
			} catch (...) {
				stream.setstate(4, true);
			}
		}

		stream.setstate(state);
		return stream;
	}

	template basic_ostream<char, char_traits<char>>& __cdecl operator<<<char_traits<char>>(
		basic_ostream<char, char_traits<char>>&,
		const char*);
}
