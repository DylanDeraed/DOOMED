#include "Input.hpp"

/*I took ideas on other game engine (such as the Ocular engine:https://www.vertexfragment.com/ocular-engine/docs/api/class_ocular_1_1_core_1_1_input_handler.html#affe7a184b7f2b0449abbc30016a569ce)
and chatGPT to understand how to manage the key input on the game*/

Input::Input() { //constructor (set all the key to the released state)
    for (int i = 0; i < INPUT_COUNT; i++) {
        keystates[i] = false;
    }
}

Input::~Input(){
}

bool Input::KeyPressed(InputKey key) const { //check if a key is pressed 
    if (key >= 0 && key < INPUT_COUNT) {
        return keystates[key];
    }
    return false;
}

void Input::setKeyState(InputKey key, bool State) { // setup a key to a specific state (pressed/released)
    if (key >= 0 && key < INPUT_COUNT) {
        keystates[key] = State;
    }
}
void Input::resetAllKeys() { // reset all 
    for (int i = 0; i < INPUT_COUNT; i++) {
        keystates[i] = false;
    }
}
