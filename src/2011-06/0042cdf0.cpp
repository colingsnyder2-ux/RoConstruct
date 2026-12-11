// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct LogSink {
    void finish();
};

struct LogManager {
    char storage[0x2c];
    LogSink* sink;
    void finish();
};

void LogManager::finish() {
    if (sink)
        sink->finish();
}

