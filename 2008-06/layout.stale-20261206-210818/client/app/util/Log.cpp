#include "util/Log.h"
#include <windows.h>
#include <cstdio>

static void logTimeStamp(std::ofstream& stream, bool includeDate)
{
    char buffer[256];
    SYSTEMTIME now;
    GetLocalTime(&now);
    if (includeDate) {
        sprintf(buffer, "%02u.%02u.%u ", now.wDay, now.wMonth, now.wYear);
        stream << buffer;
    }
    sprintf(buffer, "%02u:%02u:%02u.%03u ", now.wHour, now.wMinute, now.wSecond, now.wMilliseconds);
    stream << buffer;
    stream.flush();
}

RBX::Log::Log(const char* file, const char* label)
    : name(label), worstSeverity(Information), logFile(file), stream(file, 2, 64)
{
    std::ofstream& output = stream;
    logTimeStamp(output, true);
    output << "Log \"" << label << "\"\n";
    output.flush();
}

RBX::Log::~Log()
{
    std::ofstream& output = stream;
    logTimeStamp(output, true);
    output << "End Log\n";
}

namespace RBX {
static const char* information = "          ";
static const char* warning = " Warning: ";
static const char* error = " Error:   ";

void Log::writeEntry(Severity severity, const char* message)
{
    SYSTEMTIME now;
    char stamp[256];
    std::ostream& output = stream;
    GetLocalTime(&now);
    sprintf(stamp, "%02u:%02u:%02u.%03u ", now.wHour, now.wMinute, now.wSecond, now.wMilliseconds);
    output << stamp;
    output.flush();
    switch (severity) {
    case Information: output << information; break;
    case Warning: output << warning; break;
    case Error: output << error; break;
    }
    output << message;
    output << '\n';
    output.flush();
}
}

std::string RBX::Log::formatMem(unsigned bytes)
{
    char buffer[64];
    if (bytes < 1000)
        sprintf(buffer, "%dB", bytes);
    else if (bytes < 1000 * 1000)
        sprintf(buffer, "%dKB", bytes / 1000);
    else if (bytes < 1000 * 1000 * 1000)
        sprintf(buffer, "%dMB", bytes / (1000 * 1000));
    else
        sprintf(buffer, "%dGB", bytes / (1000 * 1000 * 1000));
    return buffer;
}

std::string RBX::Log::formatTime(double time)
{
    char buffer[64];
    if (time == 0.0)
        sprintf(buffer, "0s");
    if (time < 0.0)
        sprintf(buffer, "%.3gs", time);
    else if (time >= 0.1)
        sprintf(buffer, "%.3gs", time);
    else
        sprintf(buffer, "%.3gms", time * 1000.0);
    return buffer;
}
