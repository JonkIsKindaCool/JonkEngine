#include "game/backend/AudioBackend.hpp"

ALCdevice *AudioBackend::device = nullptr;
ALCcontext *AudioBackend::context = nullptr;

ALint AudioBackend::maxSources = 0;
ALint AudioBackend::maxAuxSends = 0;
bool AudioBackend::efxSupported = false;

const ALCchar *AudioBackend::deviceName = nullptr;
const ALCchar *AudioBackend::alVersion = nullptr;
const ALCchar *AudioBackend::alRenderer = nullptr;
const ALCchar *AudioBackend::alVendor = nullptr;

float AudioBackend::listenerGain = 1.0f;

bool AudioBackend::initBackend()
{
    device = alcOpenDevice(nullptr);
    if (!device)
    {
        FATAL("[AudioBackend] No audio device found");
        return false;
    }

    context = alcCreateContext(device, nullptr);
    if (!context || !alcMakeContextCurrent(context))
    {
        FATAL("[AudioBackend] Failed to create/activate context");
        alcCloseDevice(device);
        return false;
    }

    deviceName = alcGetString(device, ALC_DEVICE_SPECIFIER);
    alVersion = alGetString(AL_VERSION);
    alRenderer = alGetString(AL_RENDERER);
    alVendor = alGetString(AL_VENDOR);

    LOG("[AudioBackend] OpenAL  : %s", alVersion);
    LOG("[AudioBackend] Device  : %s", deviceName);
    LOG("[AudioBackend] Renderer: %s", alRenderer);
    LOG("[AudioBackend] Vendor  : %s", alVendor);

    alcGetIntegerv(device, ALC_MONO_SOURCES, 1, &maxSources);
    LOG("[AudioBackend] Max sources: %i", maxSources);

    efxSupported = alcIsExtensionPresent(device, "ALC_EXT_EFX");
    if (efxSupported)
    {
        alcGetIntegerv(device, ALC_MAX_AUXILIARY_SENDS, 1, &maxAuxSends);
        LOG("[AudioBackend] EFX supported, aux sends: %i", maxAuxSends);
    }
    else
    {
        WARN("[AudioBackend] EFX not available");
    }

    alListenerf(AL_GAIN, 1.0f);
    alListener3f(AL_POSITION, 0.0f, 0.0f, 0.0f);
    alListener3f(AL_VELOCITY, 0.0f, 0.0f, 0.0f);
    float orientation[] = {0.0f, 0.0f, -1.0f,
                           0.0f, 1.0f, 0.0f};
    alListenerfv(AL_ORIENTATION, orientation);

    checkError("initBackend");
    return true;
}

void AudioBackend::closeBackend()
{
    LOG("[AudioBackend] Shutting down...");
    if (context)
    {
        alcMakeContextCurrent(nullptr);
        alcDestroyContext(context);
    }
    if (device)
        alcCloseDevice(device);
}

void AudioBackend::setListenerGain(float gain)
{
    listenerGain = gain;
    alListenerf(AL_GAIN, gain);
}

void AudioBackend::setListenerPosition(float x, float y, float z)
{
    alListener3f(AL_POSITION, x, y, z);
}

void AudioBackend::setListenerVelocity(float x, float y, float z)
{
    alListener3f(AL_VELOCITY, x, y, z);
}

void AudioBackend::setListenerOrientation(float *atAndUp)
{
    alListenerfv(AL_ORIENTATION, atAndUp);
}

bool AudioBackend::checkError(const char *ctx)
{
    ALenum err = alGetError();
    if (err != AL_NO_ERROR)
    {
        ERROR("[AudioBackend] Error in '%s': 0x%x", ctx, err);
        return false;
    }
    return true;
}

bool AudioBackend::isEFXSupported()
{
    return efxSupported;
}