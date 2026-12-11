// from server: 100% by Yeetserama
// from server: 35% by Marcio
// roc 2007-08 00718e50  unit: CXTPRibbonQuickAccessControls  size: 100 bytes
// roc-lang: cpp
// roc-cl: 50727
// roc-flags: /O2 /GS /EHsc /MD
void* __cdecl operator new(unsigned int);
void __cdecl operator delete(void*);

struct CXTPRibbonQuickAccessControls
{
    char storage[0x40];
    CXTPRibbonQuickAccessControls();
};

CXTPRibbonQuickAccessControls* __cdecl createCXTPRibbonQuickAccessControls()
{
    return new CXTPRibbonQuickAccessControls;
}
