// from server: 100% by king_originala
struct Mutex {
    void lock();
};

struct Key_0059d370 {
    unsigned int first;
    unsigned int second;
};

struct Ball {
    void update(const Key_0059d370 &key);
};

struct S_0059d370 {
    Mutex mutex;
    unsigned char padding[7];
    Key_0059d370 key;
    unsigned char reserved[0x218];
    Ball ball;
    void f();
};

void S_0059d370::f()
{
    mutex.lock();
    ball.update(key);
}
// native-profile: vendor
// native-flags: /O2 /GS- /EHsc /MD
