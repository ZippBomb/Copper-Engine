#include "Engine/Renderer/VertexArray.h"
#include "Engine/Renderer/VertexBuffer.h"
#include "Engine/Renderer/IndexBuffer.h"

#include "Platform/OpenGL/OpenGLTypes.h"

#include <glad/glad.h>

namespace Copper {

    VertexArray::VertexArray(IndexBuffer* ibo) {

        glGenVertexArrays(1, &m_id);
        CU_ASSERT(m_id != 0, "Failed to create Vertex Array.");

        m_ibo = ibo;

    }

    void VertexArray::SetVertexBuffer(VertexBuffer* vbo) {

        m_vbo = vbo;

        uint32 count = vbo->GetElementCount();
        for (uint32 i = 0; i < count; i++) {

            VertexBuffer::Element element = vbo->GetElement(i);
            
            glEnableVertexAttribArray(i);

            switch (element.first) {

            case ElementType::Float:
            case ElementType::Vec2:
            case ElementType::Vec3:
            case ElementType::Vec4: glVertexAttribPointer(i, TypeDimensions(element.first), TypeToOpenGL(element.first), GL_FALSE, vbo->GetStride(), (void*) (uint64) element.second); break;

            case ElementType::Int:
            case ElementType::UInt:
            case ElementType::Vec2I:
            case ElementType::Vec3I:
            case ElementType::Vec4I:
            case ElementType::Bool: glVertexAttribIPointer(i, TypeDimensions(element.first), TypeToOpenGL(element.first), vbo->GetStride(), (void*) (uint64) element.second); break;

            default: CU_ASSERT(false, "Invalid element type."); break;


            }

        }

    }

    void VertexArray::Bind() const {

        CU_ASSERT(m_id != 0, "Can't bind an invalid vertex array.");
        glBindVertexArray(m_id);

    }
    void VertexArray::Unbind() const {

        glBindVertexArray(0);

    }

}
