// from server: 89% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct __declspec(dllimport) String { char d[0x1c]; ~String(); const char* c_str() const; };
String getStr(int, int, int);
extern "C" __declspec(dllimport) void* __stdcall ShellExecuteA(void*, const char*, const char*, const char*, const char*, int);
void f()
{
    try {
        ShellExecuteA(0, "open", getStr(1, 1, 0).c_str(), 0, 0, 1);
    } catch (...) {
    }
}

