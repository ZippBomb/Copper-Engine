#pragma once

#include "Engine/Core/Core.h"

#include "Engine/Scene/Entity.h"

#include <queue>

namespace Copper {

    class Scene {

    public:
        void Initialize();
        void Deinitialize();

        Entity* CreateEntity();
        void DeleteEntity(Entity& entity);

        Entity* GetEntityFromID(uint32 id);

        void Update(float deltaTime);

    private:
        bool m_initialized = false;

        std::vector<Entity> m_entities;
        std::queue<uint32> m_entityGaps;

    };

}
