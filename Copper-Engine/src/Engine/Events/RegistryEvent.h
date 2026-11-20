#pragma once

#include "Engine/Events/Event.h"

#include "Engine/Scene/Entity.h"

namespace Copper {

    class Component;

    struct EntityEvent {

        Entity entity;

    };

    struct ComponentEvent {

        Component* component = nullptr;
        int32 componentID = 0;

    };

}
