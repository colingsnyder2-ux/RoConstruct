// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../src/2008-06 /I{headers}/../../../tools/rbxgs/Client/App
// STOPGAP local-class-name server-exact unit copy of src/2008-06/006b4cf0.cpp for 006b4cf0
// from server: 100% by Cezant64gamejr
struct CXTPCommandBar {
    char pad0[240];
    unsigned int m_flag;

    int f();
};

int CXTPCommandBar::f() {
    return (m_flag >> 22) & 1;
}
