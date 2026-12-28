// StdOstreamInsert.cpp
// Standard library stream insertion operator for C strings, instantiated here.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
namespace std
{
	template<class E>
	struct char_traits;

	template<>
	struct __declspec(dllimport) char_traits<char>
	{
		static unsigned int __cdecl length(const char*) { return 0; }

		static int __cdecl eof() { return -1; }

		static bool __cdecl eq_int_type(const int&, const int&) { return false; }
	};

	class __declspec(dllimport) ios_base
	{
	public:
		int width() const { return 0; }

		int width(int);
		int flags() const;

		// The stream state and format flag values used below.
		enum { badbit = 0x4, left = 0x40, adjustfield = 0x1c0 };
	};

	template<class C, class T>
	class basic_streambuf
	{
	public:
		__declspec(dllimport) int sputc(C);
		__declspec(dllimport) int sputn(const C*, int);
	};

	template<class C, class T>
	class basic_ios : public ios_base
	{
	public:
		char reserved[48];
		C fill_character;

		__declspec(dllimport) basic_streambuf<C, T>* rdbuf() const;
		__declspec(dllimport) void setstate(int, bool = false);
	};

	template<class C, class T>
	class basic_ostream : virtual public basic_ios<C, T>
	{
	public:
		class sentry
		{
		public:
			basic_ostream* stream;
			bool ready;

			explicit sentry(basic_ostream&);
			~sentry();
		};
	};

	// Writes a C string to a stream, padding to the field width and setting stream state.
	template<class T>
	basic_ostream<char, T>& __cdecl operator<<(basic_ostream<char, T>& stream, const char* text)
	{
		int state = 0;
		int length = static_cast<int>(T::length(text));
		int padding = 0;

		if (stream.width() > 0 && stream.width() > length)
			padding = stream.width() - length;

		typename basic_ostream<char, T>::sentry guard(stream);
		if (!guard.ready)
		{
			state = ios_base::badbit;
		}
		else
		{
			try
			{
				if ((stream.flags() & ios_base::adjustfield) != ios_base::left)
				{
					for (; padding > 0; --padding)
					{
						char fill = stream.fill_character;
						int result = stream.rdbuf()->sputc(fill);
						int end = T::eof();
						if (T::eq_int_type(end, result))
						{
							state |= ios_base::badbit;
							break;
						}
					}
				}

				if (state == 0)
				{
					if (stream.rdbuf()->sputn(text, length) != length)
					{
						state = ios_base::badbit;
					}
					else
					{
						for (; padding > 0; --padding)
						{
							char fill = stream.fill_character;
							int result = stream.rdbuf()->sputc(fill);
							int end = T::eof();
							if (T::eq_int_type(end, result))
							{
								state |= ios_base::badbit;
								break;
							}
						}
					}
				}

				stream.width(0);
			}
			catch (...)
			{
				stream.setstate(ios_base::badbit, true);
			}
		}

		stream.setstate(state);
		return stream;
	}

	template basic_ostream<char, char_traits<char> >& __cdecl operator<< <char_traits<char> >(
	    basic_ostream<char, char_traits<char> >&, const char*);
}
