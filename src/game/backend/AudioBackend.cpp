#include "game/backend/AudioBackend.hpp"

ALCdevice *AudioBackend::device = nullptr;
ALCcontext *AudioBackend::context = nullptr;

bool AudioBackend::initBackend()
{
    AudioBackend::device = alcOpenDevice(nullptr);
    AudioBackend::context = nullptr;

    if (!AudioBackend::device)
    {
        fatal("[Audio Backend] Couldn't find an audio device");
        return false;
    }
    else
    {
        AudioBackend::context = alcCreateContext(AudioBackend::device, nullptr);
        if (!AudioBackend::context || !alcMakeContextCurrent(AudioBackend::context))
        {
            fatal("[Audio Backend] couldn't create/activate the context");
            return false;
        }
        else
        {
            log("[Audio Backend] OpenAL %s", alGetString(AL_VERSION));
            log("[Audio Backend] Device %s", alcGetString(AudioBackend::device, ALC_DEVICE_SPECIFIER));
        }
    }

    return true;
}

void AudioBackend::closeBackend()
{
    if (AudioBackend::context)
    {
        alcMakeContextCurrent(nullptr);
        alcDestroyContext(AudioBackend::context);
    }
    if (AudioBackend::device)
        alcCloseDevice(AudioBackend::device);

    log("[Audio Backend] Closing");
}