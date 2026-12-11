// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Delegate {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void setEnabled(int enabled);
};

void enableIfPresent(Delegate* delegate) {
    if (delegate)
        delegate->setEnabled(1);
}
