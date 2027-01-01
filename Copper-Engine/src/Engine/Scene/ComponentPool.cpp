#include "cupch.h"
#include "ComponentPool.h"

namespace Copper {

    void ComponentPool::Initialize(uint32 componentSize, DestructorFn destructorFn) {

        CUP_FUNCTION();

        m_componentSize = componentSize;
        m_destructorFn = destructorFn;

        m_data.resize(componentSize * DefaultCapacity);

    }
    
    void* ComponentPool::Add(uint32 index) {

        CUP_FUNCTION();

        if (m_data.size() < (index + 1) * m_componentSize)
            m_data.resize((index + 1) * m_componentSize);

        return Get(index);

    }
    void* ComponentPool::Get(uint32 index) {

        CUP_FUNCTION();

        CU_ASSERT(m_data.size() >= (index + 1) * m_componentSize, "Out of range Component Pool index.");
        return static_cast<void*>(m_data.data() + index * m_componentSize);

    }
    void ComponentPool::Destroy(uint32 index) {

        CUP_FUNCTION();

        m_destructorFn(Get(index));

    }

}
