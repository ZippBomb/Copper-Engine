#pragma once

// A medium level abstraction around a shader, a GPU program that runs on vertex or pixel data and determines
// the final position and colour of each pixel of every mesh rendered.
// Implementation exists in Platform/<API>/<API>Shader.cpp

#include "Engine/Core/Core.h"

namespace Copper {

    class Shader {

    public:
        enum class Type : uint8 {

            Vertex = 0,
            Fragment,

        };

        Shader() = default;
        Shader(const fs::path& vertexPath, const fs::path& fragmentPath);

        void Bind() const;
        void Unbind() const;

        void Delete();

    private:
        uint32 m_id = 0;

        static uint32 CreateShader(const fs::path& path, Type type);

        static void CheckShaderCompile(uint32 id);
        void CheckShaderLink();

    };

}
