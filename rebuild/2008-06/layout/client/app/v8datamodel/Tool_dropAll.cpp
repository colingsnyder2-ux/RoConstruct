// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
struct Item {
    void consume(void* product);
};

struct Source {
    Item* next();
};

extern void* __cdecl func_005a3380(Source* source);

void __cdecl func_005fdfa0(Source* source)
{
    void* product = func_005a3380(source);
    if (product) {
        Item* item = source->next();
        while (item) {
            item->consume(product);
            item = source->next();
        }
    }
}
// native-flags: /O2 /GS- /EHsc /MD
// native-profile: vendor
