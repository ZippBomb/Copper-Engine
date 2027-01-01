#pragma once

#include "Engine/Core/Core.h"

#include "Engine/Scene/Component.h"

namespace Copper {

    class Scene;
    class EntityPtr;

    class Entity {

        friend Scene;
        friend EntityPtr;

    public:
        static constexpr uint32 InvalidID = UINT32_MAX;

        Entity() = default;
        Entity(uint32 id) : m_id(id) {}

        inline bool IsValid() const { return m_id != InvalidID && m_scene != nullptr; }

    protected:
        uint32 m_id = InvalidID;
        Scene* m_scene = nullptr;

        std::bitset<MaxComponentTypes> m_components;

        void Invalidate();

    };

}
