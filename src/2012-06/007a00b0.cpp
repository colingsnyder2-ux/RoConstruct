// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct String {
    __declspec(dllimport) String(const char*);
    char d[28];
};String f(int code){ volatile int z = 0; if (code != 8) return String(""); return String("Backspace"); }

