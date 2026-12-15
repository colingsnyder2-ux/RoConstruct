// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
// STOPGAP local-class-name W1 queue rows; owner adds aliases.
// 005a1260: ctor-ish free function; for type 3 stores a global vtable-like pointer into *b.
extern char G_94b840[];
void ext_5a0a30(int, int, int, int);
void __cdecl f_005a1260(int a, int b, int c)
{
    if (c != 3) {
        char zero = 0;
        ext_5a0a30(a, b, c, *(int*)&zero);
        return;
    }
    *(char**)b = G_94b840;
}
