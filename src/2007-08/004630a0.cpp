// from server: 100% by Yeetserama
// from server: 46% by colin
// roc 2007-08 004630a0  unit: CSettingsExplorer  size: 105 bytes
// roc-lang: cpp
// roc-cl: 50727
// roc-flags: /O2 /GS /EHsc /MD
void* __cdecl operator new(unsigned int);
void __cdecl operator delete(void*);

struct CSettingsExplorer
{
    char storage[0x36c];
    CSettingsExplorer(int);
};

CSettingsExplorer* __cdecl createSettingsExplorer()
{
    return new CSettingsExplorer(0);
}
