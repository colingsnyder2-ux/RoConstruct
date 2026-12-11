// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /MD
struct ControlSite {
    unsigned long release();
};

unsigned long __stdcall releaseFromInterface(void* interfacePointer) {
    ControlSite* site = reinterpret_cast<ControlSite*>(static_cast<char*>(interfacePointer) - 0xf0);
    return site->release();
}
