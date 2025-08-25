#ifndef INPUT_HPP
#define INPUT_HPP

//-----CHATGPT------
enum InputKey {
    INPUT_UP, 
    INPUT_DOWN, 
    INPUT_LEFT,  
    INPUT_RIGHT,
    INPUT_STRAFE_LEFT,
    INPUT_STRAFE_RIGHT,
    INPUT_FIRE,
    INPUT_NEXT_WEAPON,
    INPUT_PREV_WEAPON,
    INPUT_RESTART,
    INPUT_INTERACT,
    INPUT_PARRY,
    INPUT_COUNT
};
//------------------

class Input {
    private:
        bool keystates[INPUT_COUNT]; // array of the key states
    public:
        Input(); //construtor
        ~Input(); //destructor
        bool KeyPressed(InputKey key) const; //check if a key is pressed
        void setKeyState(InputKey key, bool Pressed); // setup a key to a specific state (pressed/released)
        void resetAllKeys(); // reset all keys 
};


#endif