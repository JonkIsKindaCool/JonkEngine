#include "game/utils/Logger.hpp"
#include <csignal>
#include <cstdlib>

#if defined(_WIN32)
    #include <windows.h>
    #include <dbghelp.h>
    #pragma comment(lib, "dbghelp.lib")
#elif defined(__linux__) || defined(__APPLE__)
    #include <execinfo.h>
#endif

static inline const char* current_time()
{
    static char buf[12];
    std::time_t t = std::time(nullptr);
    std::tm* tm   = std::localtime(&t);
    std::snprintf(buf, sizeof(buf), "%02d:%02d:%02d",
                  tm->tm_hour, tm->tm_min, tm->tm_sec);
    return buf;
}

static void print_stacktrace()
{
#if defined(_WIN32)
    void*  stack[32];
    HANDLE process = GetCurrentProcess();
    SymInitialize(process, nullptr, TRUE);
    WORD frames = CaptureStackBackTrace(0, 32, stack, nullptr);

    SYMBOL_INFO* symbol = (SYMBOL_INFO*)calloc(sizeof(SYMBOL_INFO) + 256, 1);
    symbol->MaxNameLen   = 255;
    symbol->SizeOfStruct = sizeof(SYMBOL_INFO);

    std::fprintf(stderr, ANSI_RED "=== STACK TRACE ===\n" ANSI_RESET);
    for (WORD i = 0; i < frames; i++)
    {
        SymFromAddr(process, (DWORD64)(stack[i]), 0, symbol);
        std::fprintf(stderr, "  %u: %s (0x%llx)\n", frames - i - 1, symbol->Name, symbol->Address);
    }
    free(symbol);

#elif defined(__linux__) || defined(__APPLE__)
    void* buffer[32];
    int   frames  = backtrace(buffer, 32);
    char** symbols = backtrace_symbols(buffer, frames);

    std::fprintf(stderr, ANSI_RED "=== STACK TRACE ===\n" ANSI_RESET);
    for (int i = 0; i < frames; i++)
        std::fprintf(stderr, "  %s\n", symbols[i]);

    free(symbols);
#else
    std::fprintf(stderr, "  (Couldn't get the stack trace in this platform :c)\n");
#endif
}

static void crash_handler(int sig)
{
    const char* name = "UNKNOWN";
    switch (sig)
    {
        case SIGSEGV: name = "SIGSEGV (Null Pointer / Invalid Access)"; break;
        case SIGABRT: name = "SIGABRT (Abort)";                          break;
        case SIGFPE:  name = "SIGFPE (Division By Zero)";               break;
    }

    std::fprintf(stderr, ANSI_RED "\n=== CRASH: %s ===\n" ANSI_RESET, name);
    print_stacktrace();
    std::abort();
}

void initLogger()
{
    std::signal(SIGSEGV, crash_handler);
    std::signal(SIGABRT, crash_handler);
    std::signal(SIGFPE,  crash_handler);
}


void _log(const char* file, int line, const char* func, const char* fmt, ...)
{
    std::fprintf(stdout, ANSI_GRAY "[%s] " ANSI_WHITE, current_time());
    va_list args;
    va_start(args, fmt);
    std::vfprintf(stdout, fmt, args);
    va_end(args);
    std::fprintf(stdout, ANSI_GRAY " (%s:%d %s)" ANSI_RESET "\n", file, line, func);
}

void _warn(const char* file, int line, const char* func, const char* fmt, ...)
{
    std::fprintf(stdout, ANSI_GRAY "[%s] " ANSI_YELLOW "WARN  " ANSI_WHITE, current_time());
    va_list args;
    va_start(args, fmt);
    std::vfprintf(stdout, fmt, args);
    va_end(args);
    std::fprintf(stdout, ANSI_GRAY " (%s:%d %s)" ANSI_RESET "\n", file, line, func);
}

void _error(const char* file, int line, const char* func, const char* fmt, ...)
{
    std::fprintf(stderr, ANSI_GRAY "[%s] " ANSI_RED "ERROR " ANSI_WHITE, current_time());
    va_list args;
    va_start(args, fmt);
    std::vfprintf(stderr, fmt, args);
    va_end(args);
    std::fprintf(stderr, ANSI_GRAY " (%s:%d %s)" ANSI_RESET "\n", file, line, func);
}

void _fatal(const char* file, int line, const char* func, const char* fmt, ...)
{
    std::fprintf(stderr, ANSI_GRAY "[%s] " ANSI_RED "FATAL " ANSI_WHITE, current_time());
    va_list args;
    va_start(args, fmt);
    std::vfprintf(stderr, fmt, args);
    va_end(args);
    std::fprintf(stderr, ANSI_GRAY " (%s:%d %s)" ANSI_RESET "\n", file, line, func);

    char buffer[1024];
    va_start(args, fmt);
    std::vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);

    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "FATAL ERROR", buffer, nullptr);
    print_stacktrace();
    std::abort();
}