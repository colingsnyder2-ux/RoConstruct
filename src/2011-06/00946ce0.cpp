// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct Delegate {
    virtual void slot0(void*);
    virtual void slot1(void*);
    virtual void slot2(void*);
    virtual void slot3(void*);
    virtual void slot4(void*);
    virtual void slot5(void*);
    virtual void dispatch(void*);
};

struct Forwarder {
    unsigned char prefix[0x80];
    Delegate* delegate;
    void forward(void*);
};

void Forwarder::forward(void* argument) {
    delegate->dispatch(argument);
}

