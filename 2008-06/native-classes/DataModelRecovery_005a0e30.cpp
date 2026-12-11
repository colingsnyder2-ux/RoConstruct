// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: 005a0e30 is a thiscall tail thunk: forwards this->member (+0x2e4) as `this` of 0x5e9520.
struct Fn005e9520Target { void run(); };
struct Fn005a0e30Self {
    char pad[0x2e4];
    Fn005e9520Target* member;
    void forward();
};
void Fn005a0e30Self::forward() { member->run(); }
