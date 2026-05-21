#pragma once

#include <iostream>
#include "SDL2/SDL.h"
#include <ctime>
#include <cstdarg>
#include <cstdio>

#define ANSI_RESET  "\033[0m"
#define ANSI_WHITE  "\033[97m"
#define ANSI_YELLOW "\033[33m"
#define ANSI_RED    "\033[91m"
#define ANSI_GRAY   "\033[90m"

void log(const char* fmt, ...);
void warn(const char* fmt, ...);
void error(const char* fmt, ...);
void fatal(const char *fmt, ...);