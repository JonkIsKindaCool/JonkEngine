#include "game/backend/InputBackend.hpp"

std::unordered_map<SDL_Keycode, bool> InputBackend::s_currentKeys;
std::unordered_map<SDL_Keycode, bool> InputBackend::s_previousKeys;

std::unordered_map<int, bool> InputBackend::s_currentMouse;
std::unordered_map<int, bool> InputBackend::s_previousMouse;

int InputBackend::s_mouseX = 0;
int InputBackend::s_mouseY = 0;
int InputBackend::s_deltaMX = 0;
int InputBackend::s_deltaMY = 0;
int InputBackend::s_scroll = 0;

void InputBackend::beginFrame()
{
    s_previousKeys = s_currentKeys;
    s_previousMouse = s_currentMouse;
    s_deltaMX = 0;
    s_deltaMY = 0;
    s_scroll = 0;
}

void InputBackend::processEvent(const SDL_Event &event)
{
    switch (event.type)
    {
    case SDL_KEYDOWN:
        s_currentKeys[event.key.keysym.sym] = true;
        break;
    case SDL_KEYUP:
        s_currentKeys[event.key.keysym.sym] = false;
        break;

    case SDL_MOUSEBUTTONDOWN:
        s_currentMouse[event.button.button] = true;
        break;
    case SDL_MOUSEBUTTONUP:
        s_currentMouse[event.button.button] = false;
        break;

    case SDL_MOUSEMOTION:
        s_mouseX = event.motion.x;
        s_mouseY = event.motion.y;
        s_deltaMX += event.motion.xrel;
        s_deltaMY += event.motion.yrel;
        break;

    case SDL_MOUSEWHEEL:
        s_scroll = event.wheel.y;
        break;
    }
}

bool InputBackend::isPressed(SDL_Keycode key)
{
    auto it = s_currentKeys.find(key);
    return it != s_currentKeys.end() && it->second;
}

bool InputBackend::isJustPressed(SDL_Keycode key)
{
    auto curr = s_currentKeys.find(key);
    auto prev = s_previousKeys.find(key);
    bool current = curr != s_currentKeys.end() && curr->second;
    bool previous = prev != s_previousKeys.end() && prev->second;
    return current && !previous;
}

bool InputBackend::isReleased(SDL_Keycode key)
{
    auto curr = s_currentKeys.find(key);
    auto prev = s_previousKeys.find(key);
    bool current = curr != s_currentKeys.end() && curr->second;
    bool previous = prev != s_previousKeys.end() && prev->second;
    return !current && previous;
}

bool InputBackend::isMousePressed(int button)
{
    auto it = s_currentMouse.find(button);
    return it != s_currentMouse.end() && it->second;
}

bool InputBackend::isMouseJustPressed(int button)
{
    auto curr = s_currentMouse.find(button);
    auto prev = s_previousMouse.find(button);
    bool current = curr != s_currentMouse.end() && curr->second;
    bool previous = prev != s_previousMouse.end() && prev->second;
    return current && !previous;
}

bool InputBackend::isMouseReleased(int button)
{
    auto curr = s_currentMouse.find(button);
    auto prev = s_previousMouse.find(button);
    bool current = curr != s_currentMouse.end() && curr->second;
    bool previous = prev != s_previousMouse.end() && prev->second;
    return !current && previous;
}

int InputBackend::mouseX()
{
    return s_mouseX;
}
int InputBackend::mouseY()
{
    return s_mouseY;
}
int InputBackend::mouseDeltaX()
{
    return s_deltaMX;
}
int InputBackend::mouseDeltaY()
{
    return s_deltaMY;
}
int InputBackend::scrollDelta()
{
    return s_scroll;
}