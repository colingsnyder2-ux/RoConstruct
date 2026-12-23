// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
struct String_00562670 {
    unsigned int reserved;
    union {
        char buffer[16];
        char* pointer;
    } storage;
    unsigned int length;
    unsigned int capacity;
    __declspec(dllimport) String_00562670(const String_00562670&);
    __declspec(dllimport) ~String_00562670();
};

extern String_00562670* (__thiscall *copyString)(String_00562670*, const String_00562670&);
extern String_00562670* (__thiscall *assignString)(String_00562670*, const String_00562670&);

struct Value {
    String_00562670 text;
    unsigned int tag;

    Value(const Value& other);
    bool valid() const;
};

inline Value::Value(const Value& other) : text(other.text)
{
    tag = other.tag;
}

struct Node_00562670 {
    unsigned int reserved[2];
    String_00562670* text;
};

struct S_00562670 {
    Node_00562670* find(Value value, int mode, int flags);
    bool fallback(const char* text);
    bool accept(Node_00562670* node);
    void f(const Value& value, int* result, String_00562670& output);
};

void S_00562670::f(const Value& value, int* result, String_00562670& output)
{
    Node_00562670* node = find(value, 1, 0);
    if (!node) {
        if (value.valid()) {
            const char* text;
            if (value.text.capacity >= 16)
                text = value.text.storage.pointer;
            else
                text = value.text.storage.buffer;
            if (!fallback(text)) {
                *result = 0;
                return;
            }
        }
        *result = 2;
        return;
    }

    if (!accept(node)) {
        *result = 2;
        return;
    }

    assignString(&output, *node->text);
    *result = 1;
}
// native-flags: /O2 /GS- /EHsc /MD
// native-profile: vendor
