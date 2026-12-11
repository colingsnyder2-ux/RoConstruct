// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
extern "C" void __cdecl sub_972290(unsigned char, const char*);
extern unsigned char byte_E580B3;
extern char (__cdecl *dword_E5809C)(const char*, const char*, int);

struct Connection { bool connected() const; };
struct Tool
{
    char pad[0x244];
    Connection handleTouched;
    void func_0070F460();
    void func_00713300();
    void func_00713530();
    void func_00712540();
    void func_007131E0(int);

    void func_007144C0();
};

void Tool::func_007144C0()
{
    if (byte_E580B3 != 0 && handleTouched.connected()) {
        if (dword_E5809C == 0 || !dword_E5809C("!handleTouched.connected()", "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\v8datamodel\\Tool.cpp", 327))
            sub_972290(byte_E580B3, "!handleTouched.connected() file: C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\v8datamodel\\Tool.cpp line: 327");
    }
    this->func_0070F460();
    this->func_00713300();
    this->func_00713530();
    this->func_00712540();
    this->func_007131E0(5);
}