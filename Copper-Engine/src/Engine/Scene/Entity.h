#pragma once

#include "Engine/Core/Core.h"

namespace Copper {

    class Scene;

    class Entity {

        friend Scene;

    public:
        static constexpr uint32 InvalidID = UINT32_MAX;

        Entity() = default;
        Entity(uint32 id) : m_id(id) {}

    protected:
        uint32 m_id = InvalidID;

        void Invalidate();

    };

}
