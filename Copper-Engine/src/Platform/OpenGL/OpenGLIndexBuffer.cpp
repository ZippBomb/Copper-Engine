#include "Engine/Renderer/IndexBuffer.h"

#include <glad/glad.h>

namespace Copper {

    IndexBuffer::IndexBuffer(uint32* indices, uint32 size) {

        glGenBuffers(1, &m_id);
        CU_ASSERT(m_id != 0, "Failed to create index buffer.");

        Bind();
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, indices, GL_DYNAMIC_DRAW);

        m_count = size / sizeof(uint32);

    }

    void IndexBuffer::SetData(uint32* indices, uint32 size, uint32 offset) {

        Bind();
        glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, offset, size, indices);

        m_count = size / sizeof(uint32);

    }

    void IndexBuffer::Bind() const {

        CU_ASSERT(m_id != 0, "Can't bind an invalid index buffer.");
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_id);

    }
    void IndexBuffer::Unbind() const {

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    }

}
