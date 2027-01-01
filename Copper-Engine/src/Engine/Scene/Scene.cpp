#include "cupch.h"
#include "Scene.h"

namespace Copper {

    uint32 componentCounter = 0;

    void Scene::Initialize() {

        CUP_FUNCTION();

        m_initialized = true;

    }
    void Scene::Deinitialize() {

        CUP_FUNCTION();

        m_initialized = false;

        m_entities.clear();
        while (!m_entityGaps.empty())
            m_entityGaps.pop();

        ClearComponentPools();

    }

    void Scene::ClearComponentPools() {

        uint32 count = m_componentPools.size();
        for (uint32 i = 0; i < count; i++) {

            ComponentPool& pool = m_componentPools[i];
            if (!pool.IsValid()) continue;

            uint32 capacity = pool.GetCapacity();
            for (uint32 j = 0; j < capacity; j++) {

                if (!m_entities[j].m_components.test(i)) continue;
                pool.Destroy(j);

            }

        }

        m_componentPools.clear();

    }

    Entity* Scene::CreateEntity() {

        CUP_FUNCTION();

        uint32 id = Entity::InvalidID;
        if (!m_entityGaps.empty()) {

            id = m_entityGaps.back();
            m_entityGaps.pop();

        } else 
            id = m_entities.size();

        Entity* entity = &m_entities.emplace_back(id);
        return entity;

    }
    void Scene::DeleteEntity(Entity& entity) {

        CUP_FUNCTION();

        m_entityGaps.push(entity.m_id);
        entity.Invalidate();

    }

    Entity* Scene::GetEntityFromID(uint32 id) {

        CUP_FUNCTION();

        if (id >= m_entities.size() || m_entities[id].m_id == Entity::InvalidID) return nullptr;
        return &m_entities[id];

    }

    void Scene::Update(float deltaTime) {

        CUP_FUNCTION();

    }

}
