// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <string>
#include <stdio.h>
#include <time.h>
class Log {
public:
    virtual ~Log();
    FILE* logFile;
    void printHeader();
    void print(const std::string& s) {
        if (logFile) {
            printHeader();
            fprintf(logFile, "%s\n", s.c_str());
            fflush(logFile);
        }
    }
};

void Log::printHeader()
{
    time_t t;
    if (time(&t) == ((time_t)-1)) {
        print("[Error getting time]");
    }
}