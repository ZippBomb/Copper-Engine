#pragma once

// A medium level abstraction of a Vertex Array, a container that stores the
// vertex data layout and buffer bindings. Requires at least a Vertex buffer
// and Index buffer objects to properly function.
// Implementation exists in Platform/<API>/<API>VertexArray.cpp

#include "Engine/Core/Core.h"

namespace Copper {

    class VertexBuffer;
    class IndexBuffer;

    class VertexArray {

    public:
        VertexArray() = default;
        VertexArray(IndexBuffer* ibo);

        void Bind() const;
        void Unbind() const;

        inline VertexBuffer* GetVertexBuffer() const { return m_vbo; }
        inline IndexBuffer* GetIndexBuffer() const { return m_ibo; }

        void SetVertexBuffer(VertexBuffer* vbo);
        inline void SetIndexBuffer(IndexBuffer* ibo) { m_ibo = ibo; }

    private:
        uint32 m_id = 0;

        VertexBuffer* m_vbo = nullptr;
        IndexBuffer* m_ibo = nullptr;

    };

}
