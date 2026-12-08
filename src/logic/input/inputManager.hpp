#pragma once

#include "../../core/dataTipes/inputs.hpp"
#include "keysManager.hpp"

#include "mouse.hpp"

class Input {
public: 
    Input();
    ~Input() = default;

    void update();

    SystemInputs& getSystemInputs();
    Action& getActions();
    Keys& getKeys();
    Mouse& getMouse();
    
private:
    void systemUpdate();
    void gameUpdate();

    Keys keys {};
    Mouse mouse {};
    SystemInputs systemInputs {};
    Action actions {};
    
};