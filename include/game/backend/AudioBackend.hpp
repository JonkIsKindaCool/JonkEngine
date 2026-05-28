#pragma once
#include <AL/al.h>
#include <AL/alc.h>
#include <AL/efx.h>
#include "game/utils/Logger.hpp"

class AudioBackend
{
public:
    static ALCdevice*  device;
    static ALCcontext* context;

    static ALint maxSources;  
    static ALint maxAuxSends;    
    static bool  efxSupported;   

    static const ALCchar* deviceName;
    static const ALCchar* alVersion;
    static const ALCchar* alRenderer;
    static const ALCchar* alVendor;

    static float listenerGain;  

    static bool initBackend();
    static void closeBackend();

    static void setListenerGain(float gain);
    static void setListenerPosition(float x, float y, float z);
    static void setListenerVelocity(float x, float y, float z);
    static void setListenerOrientation(float* atAndUp); 

    static bool  checkError(const char* context);
    static bool  isEFXSupported();
};