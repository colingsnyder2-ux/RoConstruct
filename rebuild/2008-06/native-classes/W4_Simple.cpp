// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG
// STOPGAP W4: trivial free-function analogs (CChildFrame data-pointer getter).
extern char G;
extern "C" char* __cdecl func_00412c50() { return &G; }
