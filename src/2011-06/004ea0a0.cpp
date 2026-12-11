// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct Cache {
    char storage[0xd8];
    Cache();
};

struct Policy { char flag; };

struct CacheHandle {
    CacheHandle(Cache* cache, Policy policy);
    ~CacheHandle();
};

CacheHandle createCache() {
    Policy policy = {0};
    return CacheHandle(new Cache, policy);
}

