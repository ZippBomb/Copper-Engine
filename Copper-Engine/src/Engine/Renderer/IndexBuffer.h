#pragma once

// A medium level abstractio nof an Index Buffer, a buffer containing data about how
// and which vertices form what triangles. Stores the number of indices, which is used
// during the render call.
// Implementation exists in Platform/<API>/<API>IndexBuffer.cpp

#include "Engine/Core/Core.h"

namespace Copper {

    class IndexBuffer {

    public:
        IndexBuffer() = default;
        IndexBuffer(uint32* indices, uint32 size);

        // Modifieds a subsection of the buffer
        void SetData(uint32* indices, uint32 size, uint32 offset);

        void Bind() const;
        void Unbind() const;

        uint32 GetCount() const { return m_count; }

    private:
        uint32 m_id = 0;
        uint32 m_count = 0;


    };

}
