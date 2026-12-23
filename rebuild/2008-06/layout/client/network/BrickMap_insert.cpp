// =============================================================================
// BrickMap_insert.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/BrickMap_insert.cpp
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

#pragma comment(linker, "/alternatename:?string_copy@@3P6EPAUString@@PAU1@ABU1@@ZA=__imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV01@@Z")
#pragma comment(linker, "/alternatename:?string_destroy@@3P6EXPAUString@@@ZA=__imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ")
#pragma comment(linker, "/alternatename:??0FloatColor@@QAE@PBUColor@@@Z=??0Color4@G3D@@QAE@ABVColor4uint8@1@@Z")
#pragma comment(linker, "/alternatename:?insert@StringMap@@QAE?AUInsertResult@@ABUStringEntry@@@Z=?insert@?$_Tree@V?$_Tmap_traits@W4Number@BrickColor@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@W4Number@BrickColor@RBX@@@5@V?$allocator@U?$pair@$$CBW4Number@BrickColor@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@@5@$0A@@std@@@std@@QAE?AU?$pair@Viterator@?$_Tree@V?$_Tmap_traits@W4Number@BrickColor@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@W4Number@BrickColor@RBX@@@5@V?$allocator@U?$pair@$$CBW4Number@BrickColor@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@@5@$0A@@std@@@std@@_N@2@ABU?$pair@$$CBW4Number@BrickColor@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@Z")
#pragma comment(linker, "/alternatename:?insert@FloatMap@@QAE?AUInsertResult@@ABUFloatEntry@@@Z=?insert@?$_Tree@V?$_Tmap_traits@W4Number@BrickColor@RBX@@VColor4@G3D@@U?$less@W4Number@BrickColor@RBX@@@std@@V?$allocator@U?$pair@$$CBW4Number@BrickColor@RBX@@VColor4@G3D@@@std@@@7@$0A@@std@@@std@@QAE?AU?$pair@Viterator@?$_Tree@V?$_Tmap_traits@W4Number@BrickColor@RBX@@VColor4@G3D@@U?$less@W4Number@BrickColor@RBX@@@std@@V?$allocator@U?$pair@$$CBW4Number@BrickColor@RBX@@VColor4@G3D@@@std@@@7@$0A@@std@@@std@@_N@2@ABU?$pair@$$CBW4Number@BrickColor@RBX@@VColor4@G3D@@@2@@Z")
#pragma comment(linker, "/alternatename:?insert@ColorMap@@QAE?AUInsertResult@@ABUColorEntry@@@Z=?insert@?$_Tree@V?$_Tmap_traits@W4Number@BrickColor@RBX@@HU?$less@W4Number@BrickColor@RBX@@@std@@V?$allocator@U?$pair@$$CBW4Number@BrickColor@RBX@@H@std@@@5@$0A@@std@@@std@@QAE?AU?$pair@Viterator@?$_Tree@V?$_Tmap_traits@W4Number@BrickColor@RBX@@HU?$less@W4Number@BrickColor@RBX@@@std@@V?$allocator@U?$pair@$$CBW4Number@BrickColor@RBX@@H@std@@@5@$0A@@std@@@std@@_N@2@ABU?$pair@$$CBW4Number@BrickColor@RBX@@H@2@@Z")
#pragma comment(linker, "/alternatename:?prepare@S@@QAEXPBH@Z=?push_back@?$vector@VBrickColor@RBX@@V?$allocator@VBrickColor@RBX@@@std@@@std@@QAEXABVBrickColor@RBX@@@Z")
struct String;

extern String* (__thiscall *string_copy)(String*, const String&);
extern void (__thiscall *string_destroy)(String*);

struct String {
	unsigned char data[28];
	String(const String&);
	~String();
};

inline String::String(const String& other)
{
	string_copy(this, other);
}

inline String::~String()
{
	string_destroy(this);
}

struct Color {
	unsigned char r, g, b, a;
};

struct FloatColor {
	float r, g, b, a;
	FloatColor(const Color*);
	FloatColor(const FloatColor&);
};

inline FloatColor::FloatColor(const FloatColor& other)
	: r(other.r), g(other.g), b(other.b), a(other.a)
{
}

struct ColorEntry {
	int key;
	Color value;
};

struct FloatEntry {
	int key;
	FloatColor value;
	FloatEntry(int, const FloatColor&);
};

inline FloatEntry::FloatEntry(int k, const FloatColor& v)
	: key(k), value(v)
{
}

struct StringEntry {
	int key;
	String value;
	StringEntry(int, const String&);
};

inline StringEntry::StringEntry(int k, const String& v)
	: key(k), value(v)
{
}

struct InsertResult {
	void* position;
	bool inserted;
	InsertResult(const InsertResult&);
};

struct ColorMap {
	unsigned char data[32];
	InsertResult insert(const ColorEntry&);
};

struct FloatMap {
	unsigned char data[32];
	InsertResult insert(const FloatEntry&);
};

struct StringMap {
	unsigned char data[32];
	InsertResult insert(const StringEntry&);
};

struct S {
	unsigned char data[48];
	ColorMap colors;
	FloatMap floats;
	StringMap strings;

	void prepare(const int*);
};

namespace std { template<class T> struct char_traits; template<class T> class allocator;
	template<class C,class T,class A> class basic_string;
	template<> class __declspec(dllimport) basic_string<char,char_traits<char>,allocator<char> > { unsigned char data[28]; public: basic_string(const basic_string&); ~basic_string(); }; }
namespace RBX { class BrickColor { public: enum Number { number0 };
		class BrickMap { private: void insert(Number, unsigned char, unsigned char, unsigned char, std::basic_string<char,std::char_traits<char>,std::allocator<char> >); }; }; }

inline FloatColor convert(const Color* c)
{
	FloatColor converted(c);
	return converted;
}

void RBX::BrickColor::BrickMap::insert(RBX::BrickColor::Number number, unsigned char r, unsigned char g,
	unsigned char b, std::basic_string<char,std::char_traits<char>,std::allocator<char> > text)
{
	int key = number;
	S* self = (S*)this;
	Color color;
	color.r = r;
	color.g = g;
	color.a = 0;
	color.b = b;

	*reinterpret_cast<int*>(&r) = key;
	self->prepare(reinterpret_cast<const int*>(&r));

	{
		ColorEntry entry;
		entry.key = key;
		entry.value = color;
		self->colors.insert(entry);
	}

	{
		FloatEntry entry(key, convert(&color));
		self->floats.insert(entry);
	}

	StringEntry entry(key, *reinterpret_cast<const ::String*>(&text));
	self->strings.insert(StringEntry(entry.key, entry.value));
}
