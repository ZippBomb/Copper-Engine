#include "Engine/Renderer/Shader.h"

#include "Engine/Utilities/FileUtils.h"

#include <glad/glad.h>

namespace Copper {

    static constexpr uint32 TypeToOpenGL(Shader::Type type) {

        switch (type) {

        case Shader::Type::Vertex: return GL_VERTEX_SHADER;
        case Shader::Type::Fragment: return GL_FRAGMENT_SHADER;
        default: return 0;

        }

    }

    int32 success = 0;
    char log[2048];

    Shader::Shader(const fs::path& vertexPath, const fs::path& fragmentPath) {

        uint32 vertex = CreateShader(vertexPath, Type::Vertex);
        uint32 fragment = CreateShader(fragmentPath, Type::Fragment);

        m_id = glCreateProgram();
        CU_ASSERT(m_id != 0, "Failed to create shader program. Vertex shader: '{}', Fragment shader: '{}'", vertexPath, fragmentPath);

        glAttachShader(m_id, vertex);
        glAttachShader(m_id, fragment);
        glLinkProgram(m_id);
        CheckShaderLink();

        glDeleteShader(vertex);
        glDeleteShader(fragment);

    }

    uint32 Shader::CreateShader(const fs::path &path, Type type) {

        CU_ASSERT(fs::exists(path), "Can't create shader from a nonexistent file. Path: '{}'", path);

        uint32 id = glCreateShader(TypeToOpenGL(type));
        CU_ASSERT(id != 0, "Failed to creates shader. Path: '{}'", path);

        std::string source;
        Utilities::ReadFile(path, &source);
        const char* src = source.c_str();

        glShaderSource(id, 1, &src, nullptr);
        glCompileShader(id);
        CheckShaderCompile(id);

        return id;

    }

    void Shader::CheckShaderCompile(uint32 id) {

        glGetShaderiv(id, GL_COMPILE_STATUS, &success);
        if (success > 0) return;

        glGetShaderInfoLog(id, 2048, nullptr, log);
        LogError("Shader compilation failed.\n\n{}", log);

    }
    void Shader::CheckShaderLink() {

        glGetProgramiv(m_id, GL_LINK_STATUS, &success);
        if (success > 0) return;

        glGetProgramInfoLog(m_id, 2058, nullptr, log);
        LogError("Shader linking failed.\n\n{}", log);

    }

    void Shader::Bind() const {

        CU_ASSERT(m_id != 0, "Can't bind an invalid shader.");
        glUseProgram(m_id);

    }
    void Shader::Unbind() const {

        glUseProgram(0);

    }

    void Shader::Delete() {

        glDeleteProgram(m_id);
        m_id = 0;

    }

}
