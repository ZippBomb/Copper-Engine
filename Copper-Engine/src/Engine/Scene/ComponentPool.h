#pragma once

#include "Engine/Core/Core.h"

namespace Copper {

    // Typeless wrapper around a byte array that stores components of a certain type. Must be typeless in order
    // to be stored in a continous array.
    class ComponentPool {

    public:
        using DestructorFn = void(*)(void*);

        static constexpr uint32 DefaultCapacity = 8;

        ComponentPool() = default;
        ComponentPool(uint32 componentSize, DestructorFn destructorFn) : m_componentSize(componentSize), m_destructorFn(destructorFn), m_data(componentSize * DefaultCapacity) {}

        void Initialize(uint32 componentSize, DestructorFn destructorFn);
        
        // Returns the memory address where a new component should be allocated. Resizes the pool if it does not
        // have enough space.
        void* Add(uint32 index);
        void* Get(uint32 index);
        void Destroy(uint32 index);

        inline bool IsValid() { return m_componentSize != 0; }

        inline uint32 GetComponentSize() const { return m_componentSize; }
        inline uint32 GetCapacity() const { return m_data.size() / m_componentSize; }

    private:
        uint32 m_componentSize = 0;
        DestructorFn m_destructorFn = nullptr;

        std::vector<uint8> m_data;

    };

}
