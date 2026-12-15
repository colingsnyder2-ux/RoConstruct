// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG
// STOPGAP Z2: server-exact mined unit src/2008-06/005a12a0.cpp for 005a12a0 (unit-local names)
#define sub_4CB170 sub_4CB170_5a12a0
#define sub_4CA360 sub_4CA360_5a12a0
// from server: 100% by tester
extern "C" void __cdecl sub_4CA360(int, int, int, int);

void __cdecl sub_4CB170(int a, int b, int c)
{
    if (c != 3)
    {
        char zero = 0;
        sub_4CA360(a, b, c, *(int*)&zero);
        return;
    }
    *(int*)b = 0; // INFERRED: target asm stores 0
}
