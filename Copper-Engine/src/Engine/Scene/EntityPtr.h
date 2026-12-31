#pragma once

#include "Engine/Core/Core.h"

#include "Engine/Scene/Entity.h"
#include "Engine/Scene/Scene.h"

namespace Copper {

    class EntityPtr {

    public:
        EntityPtr() = default;
        EntityPtr(uint32 id, Scene* scene) : m_id(id), m_scene(scene) {}
        EntityPtr(Entity* entity) : m_id(entity->m_id), m_scene(entity->m_scene) {}

        inline Entity* Get() const { return m_scene->GetEntityFromID(m_id); }
        inline Entity* operator->() const { return Get(); }

        inline bool operator==(const EntityPtr& other) const { return m_id == other.m_id && m_scene == other.m_scene; }
        inline bool operator==(const Entity* other) const { return m_id == other->m_id && m_scene == other->m_scene; }
        inline bool operator!=(const EntityPtr& other) const { return !(*this == other); }
        inline bool operator!=(const Entity* other) const { return !(*this == other); }

        inline uint32 GetID() const { return m_id; }
        inline bool IsValid() const { return Get() != nullptr; }

    private:
        uint32 m_id = Entity::InvalidID;
        Scene* m_scene = nullptr;

    };

}
