//File: Input file.
//  -Stores keyboard data for movement base level movement. Has upgrade capability.
//Authors: Michael Philipov
#ifndef INPUT
#define INPUT

#include "render.hpp"

class keyboardInput {
    const Uint8* keyboard_state; 
    public:
        keyboardInput() {
            keyboard_state = SDL_GetKeyboardState(NULL); 
        }
        //If down, true, if up, not true
        bool W() { return keyboard_state[SDL_SCANCODE_W]; }
        bool A() { return keyboard_state[SDL_SCANCODE_A]; }
        bool S() { return keyboard_state[SDL_SCANCODE_S]; }
        bool D() { return keyboard_state[SDL_SCANCODE_D]; }
        bool space() { return keyboard_state[SDL_SCANCODE_SPACE]; }
        bool lshift() { return keyboard_state[SDL_SCANCODE_LSHIFT]; }
        void update() { keyboard_state = SDL_GetKeyboardState(NULL); }
};
class mouse { //in construction
    public:
        mouse() {

        }
};

#endif
