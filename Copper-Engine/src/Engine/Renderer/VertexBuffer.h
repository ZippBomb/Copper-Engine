#pragma once

// A medium level abstraction of a Vertex Buffer, a buffer containing pure vertex data.
// Contains a layout which can be queried, but the data is pure bytes, stored on the GPU
// Implementation exists in Platform/<API>/<API>VertexBuffer.cpp

#include "Engine/Core/Core.h"

#include "Engine/Renderer/ElementType.h"

namespace Copper {

    class VertexBuffer {

    public:
        typedef std::pair<ElementType, uint32> Element;

        VertexBuffer() = default;
        VertexBuffer(float* vertices, uint32 size, const std::initializer_list<ElementType>& layout);

        // Modifieds a subsection of the buffer
        void SetData(float* vertices, uint32 size, uint32 offset = 0);

        void Bind() const;
        void Unbind() const;

        // Getters

        inline uint32 GetStride() const { return m_stride; }

        inline uint32 GetElementCount() const { return m_offsets.size(); }
        inline Element GetElement(uint32 index) const { return m_offsets[index]; }

    private:
        uint32 m_id = 0;
        uint32 m_stride = 0;
        std::vector<Element> m_offsets;

        void CalculateOffsets(const std::initializer_list<ElementType>& layout) {

            m_offsets.resize(layout.size());

            uint32 i = 0;
            for (const ElementType type : layout) {

                m_offsets[i].first = type;
                m_offsets[i].second = m_stride;

                m_stride += TypeSize(type);
                i++;

            }

        }

    };

}
