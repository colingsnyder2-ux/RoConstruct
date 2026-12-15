// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// PARKED: 93.6 (24 vs 23 instrs): target never stores EH state 0 around the static ctor, ours stores it at entry (tried extern "C", throw(), inline/outline dtor)
// 00577690 getDefaults as its own unit (hand-written; function-local static with non-trivial dtor, atexit thunk 007fd3c0)
// roc-sym: ?getDefaults@@YAPAUSettings@@XZ

// INFERRED: Settings layout from the stores: 3 dwords, then two bools (0, 1); dtor body at the 0x7fd3c0 thunk not recovered.
struct Settings {
    int a;
    int b;
    int c;
    bool d;
    bool e;
    Settings() : b(0), c(0), a(0), d(false), e(true) {}
    ~Settings() {}
};


Settings* __cdecl getDefaults()
{
    static Settings instance;
    return &instance;
}
