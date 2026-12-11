// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// Recovered 005f24c0: boost::iostreams::detail::indirect_streambuf<basic_null_device<char,input>>::close
// Layout analog of src/2008-06/005f24c0.cpp (server-exact); slot 15 = close_impl(openmode), +0x41 optional<T>::initialized, +0x54 flags.
namespace std { template<class T> struct char_traits; template<> struct char_traits<char> {}; template<class T> class allocator {}; }
namespace boost { namespace iostreams {
struct input {}; struct output {};
template<class Ch, class Mode> class basic_null_device {};
namespace detail {
template<class T, class Tr, class Alloc, class Mode>
struct indirect_streambuf {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void close_impl(int which);
    char padding[0x3c];
    char storage40; bool initialized41;   // INFERRED: boost::optional storage + flag at +0x40/+0x41
    char padding2[0x12];
    int volatile flags;   // codegen analog: keeps store after flag test
    void close();
};
template<class T, class Tr, class Alloc, class Mode>
void indirect_streambuf<T,Tr,Alloc,Mode>::close()
{
    try { close_impl(1); } catch (...) { }
    try { close_impl(2); } catch (...) { }
    if (initialized41) initialized41 = false;
    flags = 0;
}
template struct indirect_streambuf<basic_null_device<char,input>, std::char_traits<char>, std::allocator<char>, input>;
}}}
