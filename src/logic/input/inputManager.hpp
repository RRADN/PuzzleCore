#pragma once

#include "../../core/dataTipes/inputs.hpp"
#include "keysManager.hpp"

class Input {
public: 
    Input();
    ~Input() = default;

    void update();

    SystemInputs& getSystemInputs();
    Action& getActions();
    
private:
    void systemUpdate();
    void gameUpdate();

    Keys keys {};

    SystemInputs systemInputs {};
    Action actions {};
    
};