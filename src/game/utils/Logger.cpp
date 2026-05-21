#include "game/utils/Logger.hpp"

static inline const char *current_time()
{
    static char buf[12];
    std::time_t t = std::time(nullptr);
    std::tm *tm = std::localtime(&t);
    std::snprintf(buf, sizeof(buf), "%02d:%02d:%02d",
                  tm->tm_hour, tm->tm_min, tm->tm_sec);
    return buf;
}

void log(const char *fmt, ...)
{
    std::fprintf(stdout, ANSI_GRAY "[%s] " ANSI_WHITE, current_time());
    va_list args;
    va_start(args, fmt);
    std::vfprintf(stdout, fmt, args);
    va_end(args);
    std::fprintf(stdout, ANSI_RESET "\n");
}

void warn(const char *fmt, ...)
{
    std::fprintf(stdout, ANSI_GRAY "[%s] " ANSI_YELLOW "WARN  " ANSI_WHITE, current_time());
    va_list args;
    va_start(args, fmt);
    std::vfprintf(stdout, fmt, args);
    va_end(args);
    std::fprintf(stdout, ANSI_RESET "\n");
}

void error(const char *fmt, ...)
{
    std::fprintf(stderr, ANSI_GRAY "[%s] " ANSI_RED "ERROR " ANSI_WHITE, current_time());
    va_list args;
    va_start(args, fmt);
    std::vfprintf(stderr, fmt, args);
    va_end(args);
    std::fprintf(stderr, ANSI_RESET "\n");
}

void fatal(const char *fmt, ...)
{
    std::fprintf(stderr, ANSI_GRAY "[%s] " ANSI_RED "FATAL " ANSI_WHITE, current_time());
    va_list args;
    va_start(args, fmt);
    std::vfprintf(stderr, fmt, args);
    va_end(args);
    std::fprintf(stderr, ANSI_RESET "\n");

    char buffer[1024];
    va_start(args, fmt);
    std::vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);

    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "FATAL ERROR", buffer, nullptr);
}