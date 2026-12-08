#pragma once

struct SystemInputs {
    bool paused = false;
    bool debuging = false;
};

enum class Action {
    Up,
    Down,
    Left,
    Right,

    Sprint,
    Interact,
    Attack
};
