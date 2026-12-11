// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG
// STOPGAP Z2: server-exact mined unit src/2008-06/00412cf0.cpp for 00412cf0 (unit-local names)
#define FrameBase FrameBase_412cf0
#define CBrowserFrameWnd CBrowserFrameWnd_412cf0
#define func_00433280 func_412cf0
// from server: 100% by tester
void* __cdecl operator new(unsigned int);
void __cdecl operator delete(void*) throw();

struct FrameBase
{
    FrameBase();
    virtual ~FrameBase();
    char storage[236];
};

struct CBrowserFrameWnd : FrameBase
{
    virtual ~CBrowserFrameWnd();
};

CBrowserFrameWnd* func_00433280()
{
    return new CBrowserFrameWnd;
}
