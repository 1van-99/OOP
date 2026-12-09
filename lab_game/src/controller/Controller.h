#pragma once

#include "../model/Game.h"

class Controller {
    bool _prevRepairPressed = false;
    bool _prevBuildPressed = false;
public:
    void handleInput(Game& game);
};
