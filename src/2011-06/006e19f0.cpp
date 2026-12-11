// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct StreamState {
    char storage[0x58];
    unsigned flags;
    void setFlag(bool enabled);
};

void StreamState::setFlag(bool enabled) {
    flags = (flags & ~4u) | (enabled ? 4u : 0u);
}

