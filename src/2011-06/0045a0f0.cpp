// from server: 100% by lenkuti

struct S {
    int f(int* p);
};

int S::f(int* p) {
    ++*(int*)((char*)p + 0xac);
    return *(int*)((char*)p + 0xac);
}
