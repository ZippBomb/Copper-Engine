#pragma once

#include "Engine/Events/Event.h"

namespace Copper {

    struct WindowFocusedEvent {

        bool focused = false;

    };

    struct WindowResizeEvent {

        uint32 width = 0;
        uint32 height = 0;

    };

}
