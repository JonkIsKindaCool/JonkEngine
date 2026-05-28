#pragma once

#include <iostream>
#include <SDL2/SDL.h>
#include <ctime>
#include <cstdarg>
#include <cstdio>

#define ANSI_RESET  "\033[0m"
#define ANSI_WHITE  "\033[97m"
#define ANSI_YELLOW "\033[33m"
#define ANSI_RED    "\033[91m"
#define ANSI_GRAY   "\033[90m"

void initLogger();

void _log  (const char* file, int line, const char* func, const char* fmt, ...);
void _warn (const char* file, int line, const char* func, const char* fmt, ...);
void _error(const char* file, int line, const char* func, const char* fmt, ...);
void _fatal(const char* file, int line, const char* func, const char* fmt, ...);

#define LOG(fmt, ...)   _log  (__FILE__, __LINE__, __func__, fmt, ##__VA_ARGS__)
#define WARN(fmt, ...)  _warn (__FILE__, __LINE__, __func__, fmt, ##__VA_ARGS__)
#define ERROR(fmt, ...) _error(__FILE__, __LINE__, __func__, fmt, ##__VA_ARGS__)
#define FATAL(fmt, ...) _fatal(__FILE__, __LINE__, __func__, fmt, ##__VA_ARGS__)