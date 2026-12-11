// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct FrameBase {
    char storage[0x20c];
    ~FrameBase();
};

struct FrameMember {
    ~FrameMember();
};

struct Frame : FrameBase {
    FrameMember member;
    ~Frame();
};

Frame::~Frame() {}
