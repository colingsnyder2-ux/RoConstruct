// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /MD
struct Child {
    unsigned char prefix[0x14];
    void* value;
};

struct Owner {
    unsigned char prefix[0xf4];
    Child* child;
    void* get() const;
};

void* Owner::get() const {
    return child ? child->value : 0;
}
