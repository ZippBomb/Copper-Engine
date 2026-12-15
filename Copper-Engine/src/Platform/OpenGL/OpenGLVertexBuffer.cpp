#include "Engine/Renderer/VertexBuffer.h"

#include <glad/glad.h>

namespace Copper {

    VertexBuffer::VertexBuffer(float* vertices, uint32 size, const std::initializer_list<ElementType>& layout) {

        glGenBuffers(1, &m_id);
        CU_ASSERT(m_id != 0, "Failed to create a Vertex Buffer.");

        Bind();
        glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_DYNAMIC_DRAW);

        CalculateOffsets(layout);

    }

    void VertexBuffer::SetData(float *vertices, uint32 size, uint32 offset) {

        Bind();
        glBufferSubData(GL_ARRAY_BUFFER, offset, size, vertices);

    }

    void VertexBuffer::Bind() const {

        CU_ASSERT(m_id != 0, "Can't bind an invalid vertex buffer.");
        glBindBuffer(GL_ARRAY_BUFFER, m_id);

    }
    void VertexBuffer::Unbind() const {

        glBindBuffer(GL_ARRAY_BUFFER, 0);

    }

}
