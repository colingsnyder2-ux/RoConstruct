// 2008-06 boost::function0<void> holding bind(string(*)(string), string): invoke thunks 00577630 / 00577670.
#include <string>
#include <boost/bind.hpp>
#include <boost/function.hpp>

std::string rbxStringFnA(std::string s);
std::string rbxStringFnB(std::string s);

void assignStringBindA(boost::function0<void>& f, const std::string& s)
{
	f = boost::bind(&rbxStringFnA, s);
}

void assignStringBindB(boost::function0<void>& f, const std::string& s)
{
	f = boost::bind(&rbxStringFnB, s);
}

// 2008-06 00577460 (75 B, ret 4): DataModel gui/input event hook. While running (+0x259): forwards a non-empty event
// to 00575ba0, then, unless the run object (+0x20c, mode +0x1b4) is in mode 1, raises the workspace's notifier
// (+0x204 -> +0x344, 576940) with a cleared one-byte argument. Names INFERRED from call shapes only.
struct Fn00577460Event { void* first; };
struct Fn00577460Arg { unsigned char flag; unsigned char pad[3]; };   // passed by value (4 bytes pushed)
struct Fn00577460Notifier { void raise(Fn00577460Arg arg); };           // 00576940
struct Fn00577460Owner { char pad[0x344]; Fn00577460Notifier notifier; };
struct Fn00577460Run { char pad[0x1b4]; int mode; };
struct Fn00577460Self {
    char pad0[0x204];
    Fn00577460Owner* owner;
    char pad1[0x20c - 0x208];
    Fn00577460Run* run;
    char pad2[0x259 - 0x210];
    bool running;
    void onEvent(Fn00577460Event* ev);   // 00575ba0
    void handle(Fn00577460Event* ev);    // 00577460
};
void Fn00577460Self::handle(Fn00577460Event* ev)
{
    if (running) {
        if (ev->first)
            onEvent(ev);
        switch (run->mode) {   // INFERRED: switch form compiles to mov/sub eax,1/je like the target
        case 1:
            break;
        default: {
            Fn00577460Arg arg;
            arg.flag = 0;
            owner->notifier.raise(arg);
        }
        }
    }
}
