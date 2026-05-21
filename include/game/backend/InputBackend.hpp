#pragma once

#include <SDL2/SDL.h>
#include <unordered_map>

class InputBackend
{
public:
    static bool isPressed(SDL_Keycode key);
    static bool isJustPressed(SDL_Keycode key);
    static bool isReleased(SDL_Keycode key);

    static bool isMousePressed(int button);
    static bool isMouseJustPressed(int button);
    static bool isMouseReleased(int button);
    
    static int  mouseX();
    static int  mouseY();

    static int  mouseDeltaX();
    static int  mouseDeltaY();
    
    static int  scrollDelta();

    static void beginFrame();
    static void processEvent(const SDL_Event& event);

private:
    static std::unordered_map<SDL_Keycode, bool> s_currentKeys;
    static std::unordered_map<SDL_Keycode, bool> s_previousKeys;

    static std::unordered_map<int, bool> s_currentMouse;
    static std::unordered_map<int, bool> s_previousMouse;

    static int s_mouseX, s_mouseY;
    static int s_deltaMX, s_deltaMY;
    static int s_scroll;
};