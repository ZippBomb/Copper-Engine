#pragma once

#include "Engine/Core/Core.h"

#include "Engine/Scene/Entity.h"

#include <queue>

namespace Copper {

    class Scene {

    public:
        Entity* CreateEntity();
        void DeleteEntity(Entity& entity);

        Entity* GetEntityFromID(uint32 id);

    private:
        std::vector<Entity> m_entities;
        std::queue<uint32> m_entityGaps;

    };

}
