#pragma once
#include "game/utils/Logger.hpp"
#include <iostream>
#include <AL/al.h>
#include <AL/alc.h>

class AudioBackend
{
private:
public:
    static ALCdevice* device;
    static ALCcontext* context;

    static bool initBackend();
    static void closeBackend();
};