// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O1 /Ob2 /Oy /GS- /EHsc /MD
struct Setter {
    char prefix[0x2ac];
    int field;
    void set(int value);
    void notify(int descriptor);
};

void Setter::set(int value) {
    field = value;
    notify(0xcce0a8);
}

