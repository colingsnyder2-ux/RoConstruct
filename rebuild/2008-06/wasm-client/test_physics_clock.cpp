#include "PhysicsClockBrowser.h"
#include <cassert>

int main()
{
    bool synced = false;
    long long offset = 0;
    unsigned int history[] = {0, 0};
    int rebases = 0;
    auto rebase = [&](long long shift) {
        ++rebases;
        for (unsigned int& sample : history)
            sample = rebaseBrowserPhysicsTime(sample, shift);
    };

    // A session starts with 400 ms one-way delay and runs for more than 30 packets.
    for (unsigned int i = 0; i < 40; ++i) {
        unsigned int sent = 10000 + i * 50;
        history[0] = history[1];
        history[1] = browserPhysicsTime(sent, sent + 400, synced, offset, rebase);
    }
    assert(offset == -400 && rebases == 0);
    unsigned int older = history[0], newer = history[1];

    // Once delay improves, previously buffered samples and the new one share
    // the corrected clock; their ordering and spacing are preserved.
    unsigned int now = browserPhysicsTime(12000, 12000, synced, offset, rebase);
    assert(offset == 0 && rebases == 1 && now == 12000);
    assert(history[0] == older - 400 && history[1] == newer - 400);
    assert(history[1] - history[0] == 50 && history[1] < now);

    // A later slow packet must not move the clock backwards again.
    assert(browserPhysicsTime(12050, 12450, synced, offset, rebase) == 12050);
    assert(offset == 0 && rebases == 1);
    assert(rebaseBrowserPhysicsTime(5, 10) == 0);
}
