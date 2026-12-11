// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
extern "C" void __cdecl sub_972290(unsigned char, const char*);
extern unsigned char byte_E580B3;
extern char (__cdecl *dword_E5809C)(const char*, const char*, int);
struct A { int a, b; };
struct B { int c; };
struct Assembly : A, B { };
struct Node { char pad[0x20]; B* parent; };
struct Prim {
    char pad[0x28];
    Node* node;
    Assembly* get();
};

Assembly* Prim::get()
{
    Assembly* answer = static_cast<Assembly*>(node->parent);
    if (byte_E580B3 != 0 && !(answer)) {
        if (dword_E5809C == 0 || !dword_E5809C("answer", "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\v8world\\Assembly.cpp", 0x6d))
            sub_972290(byte_E580B3, "answer file: C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\v8world\\Assembly.cpp line: 109");
    }
    return answer;
}