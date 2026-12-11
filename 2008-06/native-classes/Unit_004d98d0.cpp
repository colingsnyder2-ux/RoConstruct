// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../src/2008-06 /I{headers}/../../../tools/rbxgs/Client/App
#define Table Table_004d98d0
#define table table_004d98d0
#define initializeTable initializeTable_004d98d0
// STOPGAP local-class-name server-exact unit copy of src/2008-06/004d98d0.cpp for 004d98d0
// from server: 100% by king_originala
void* __cdecl operator new(unsigned int);
void __cdecl operator delete(void*);

struct Table
{
    unsigned char storage[0x60];
    Table();
};

extern Table* table;

void initializeTable()
{
    table = new Table;
}
