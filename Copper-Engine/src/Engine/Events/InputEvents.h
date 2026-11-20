#pragma once

#include "Engine/Events/Event.h"

#include "Engine/Input/KeyCodes.h"

namespace Copper {

    struct KeyEvent {

        KeyCode key = KeyCode::None;

    };

    struct MouseEvent {

        Vector2I position = Vector2I::zero;
        KeyCode button = KeyCode::None;

    };

}
