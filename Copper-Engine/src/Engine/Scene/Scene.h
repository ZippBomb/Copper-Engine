#pragma once

#include "Engine/Core/Core.h"

#include "Engine/Scene/Entity.h"
#include "Engine/Scene/ComponentPool.h"

#include <queue>

namespace Copper {

    class Scene {

    public:
        void Initialize();
        void Deinitialize();

        // Entity management

        Entity* CreateEntity();
        void DeleteEntity(Entity& entity);

        Entity* GetEntityFromID(uint32 id);

        // Component management

        template<typename T> T* AddComponent(Entity& entity) {

            CUP_FUNCTION();

            if (!entity.IsValid()) return nullptr;
            CU_ASSERT(entity.m_scene == this, "Can't add component to an entity from a different scene.");

            static uint32 componentID = GetComponentID<T>();
            if (entity.m_components.test(componentID)) {

                LogWarn("Can't add component '{}' to entity '{}', it already has one.", typeid(T).name(), entity.m_id);
                return m_componentPools[componentID].Get(entity.m_id);

            }

            if (m_componentPools.size() <= componentID)
                m_componentPools.resize(componentID + 1);

            ComponentPool& pool = m_componentPools[componentID];
            if (!pool.IsValid())
                pool.Initialize(sizeof(T), &DestroyComponent<T>);

            CU_ASSERT(pool.GetComponentSize() == sizeof(T), "Component pool #{} has a different size than component '{}'", componentID, typeid(T).name());

            T* component = new(pool.Add(entity.m_id)) T;
            entity.m_components.set(componentID);

            return component;

        }
        template<typename T> T* GetComponent(Entity& entity) {

            CUP_FUNCTION();

            if (!entity.IsValid()) return nullptr;
            CU_ASSERT(entity.m_scene == this, "Can't get component of an entity from a different scene.");

            static uint32 componentID = GetComponentID<T>();
            if (!entity.m_components.test(componentID)) return nullptr;

            return static_cast<T*>(m_componentPools[componentID].Get(entity.m_id));

        }
        template<typename T> bool HasComponent(Entity& entity) {

            CUP_FUNCTION();

            if(!entity.IsValid()) return false;
            CU_ASSERT(entity.m_scene == this, "Can't get component of an entity from a different scene.");

            uint32 componentID = GetComponentID<T>();
            return entity.m_components.test(componentID);

        }
        template<typename T> void RemoveComponent(Entity& entity) {

            CUP_FUNCTION();

            if (!entity.IsValid()) return;
            CU_ASSERT(entity.m_scene == this, "Can't get component of an entity from a different scene.");

            uint32 componentID = GetComponentID<T>();
            if (!entity.m_components.test(componentID)) return;
            
            entity.m_components.set(componentID);
            m_componentPools[componentID].Destroy(entity.m_id);

        }

        // Logic

        void Update(float deltaTime);

    private:
        bool m_initialized = false;

        std::vector<Entity> m_entities;
        std::queue<uint32> m_entityGaps;

        std::vector<ComponentPool> m_componentPools;

        void ClearComponentPools();

        template<typename T> static void DestroyComponent(void* component) {

            static_cast<T*>(component)->~T();

        }

    };

}
