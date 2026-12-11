// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE /fp:fast
#include <string>
namespace G3D {
class Vector2int16 { public: short x, y; };
class Vector2 {
public:
    float x, y;
    Vector2(float _x, float _y) : x(_x), y(_y) {}
    Vector2(const Vector2int16& v) : x(v.x), y(v.y) {}
};
}
namespace RBX {
class Time {
public:
    double sec;
    static Time now();
};
class Instance;
class DataModel;
class Workspace { public: char pad[0x1eb]; bool dirty; };
DataModel* findDataModel(Instance* context);
Workspace* findWorkspace(DataModel* dm);
struct InputState { char pad[0x34]; bool handled; };
struct UIEvent {
    int eventType;
    InputState* state;
    G3D::Vector2int16 pos;
};
class TextBox {
public:
    char pad0[0x251];
    bool f251;
    bool f252;
    bool clearTextOnFocus;
    std::string text;
    Time lastTime;
    int cursorPos;
    char pad3[0x298 - 0x27c];
    int f298;
    void setBufferedText(std::string value);
    int getCursorPos(G3D::Vector2 pos);
    void gainFocus(const UIEvent& event);
};
void TextBox::gainFocus(const UIEvent& event)
{
    cursorPos = text.size();
    f251 = true;
    f252 = false;
    if (clearTextOnFocus) {
        text = "";
        cursorPos = 0;
    } else if (event.eventType == 3) {
        setBufferedText(text);
        cursorPos = getCursorPos(event.pos);
    }
    lastTime = Time::now();
    f298 = 0;
    if (Workspace* w = findWorkspace(findDataModel((Instance*)this)))
        w->dirty = true;
    event.state->handled = true;
}
}
