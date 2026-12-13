// from server: 100% by tester
// roc-cl: 50727
// roc-flags: /Od /GS- /MD
struct Holder_005407e0 { void* value; bool present(); };
bool Holder_005407e0::present() { return value != 0; }
// native-profile: vendor
// native-flags: /Od /GS- /MD /Gy
