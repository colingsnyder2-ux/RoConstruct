// =============================================================================
// Unit_00575ba0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Unit_00575ba0.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <G3D/Vector2.h>
extern "C" double __cdecl clockSeconds();

struct Event {
    int type;
    int data1;
    int data2;
    int data3;
    short x;
    short y;
};

struct Context {
    int value;
};

struct Input {
    Event event;
    Context* context;
};

struct Handler;

struct Result {
    int handled;
    Handler* next;
};

struct Handler {
    virtual Result* process(Result* result, const Input* input);
};

struct Service {
    char padding[0x130];
    Handler handler;
};

struct FinalService {
    char padding[0x2e8];
    Handler handler;
};

struct Statistics {
    char padding[0x1e0];
    double elapsed;
};

struct S {
    char padding0[0x1f0];
    Context context;
    char padding1[8];
    Service* service1;
    int padding2;
    FinalService* finalService;
    int padding3;
    Statistics* statistics;
    char padding4[12];
    Service* service2;
    int padding5;
    Service* service3;
    int padding6;
    Handler* current;
    bool captured;

    Result* processLocal(Result* result, const Input* input);
    void processEvent(const Event* event);
};

extern G3D::Vector2 canvasSize;
extern "C" void __cdecl notifyInput(S* object);

void S::processEvent(const Event* event)
{
    double started = clockSeconds();

    if (event->type >= 1 && event->type <= 7) {
        canvasSize = G3D::Vector2(event->x,event->y);
    }

    Context* source = this ? &context : 0;
    Input input;
    input.event = *event;
    input.context = source;

    Result temporary;
    Result* initial;
    if (current) {
        initial = current->process(&temporary, &input);
    } else {
        temporary.handled = 0;
        temporary.next = 0;
        initial = &temporary;
    }

    Result result = *initial;

    if (!result.handled) {
        result = *service3->handler.process(&temporary, &input);
        if (!result.handled) {
            result = *service2->handler.process(&temporary, &input);
            if (!result.handled) {
                result = *service1->handler.process(&temporary, &input);
                if (!result.handled)
                    result = *processLocal(&temporary, &input);
            }
        }
    }

    captured = result.handled &&
        current != (finalService ? &finalService->handler : 0);

    if (!result.handled)
        result = *finalService->handler.process(&temporary, &input);

    if ((event->type >= 1 && event->type <= 7) || event->type == 10)
        notifyInput(this);

    current = result.next;

    Statistics* stats = statistics;
    stats->elapsed += clockSeconds() - started;
}
