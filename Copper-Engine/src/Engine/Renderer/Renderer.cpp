#include "Renderer.h"

#include "Engine/Renderer/VertexBuffer.h"
#include "Engine/Renderer/IndexBuffer.h"
#include "Engine/Renderer/VertexArray.h"
#include "Engine/Renderer/Shader.h"

#include "Engine/Renderer/RendererAPI.h"

namespace Copper {

    static std::optional<VertexBuffer> vbo;
    static std::optional<IndexBuffer> ibo;
    static std::optional<VertexArray> vao;

    static std::optional<Shader> shader;

    static float vertices[] = {

        -0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
         0.5f,  0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
         0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, 0.0f, 1.0f, 1.0f, 0.0f,

    };
    static uint32 indices[] = {

        0, 1, 2,
        2, 3, 0,

    };

    void Renderer::Initialize() {

        RendererAPI::Initialize();

        vao = VertexArray(nullptr);
        
        vao->Bind();

        vbo = VertexBuffer(vertices, sizeof(vertices), { ElementType::Vec3, ElementType::Vec3 });
        vao->SetVertexBuffer(&vbo.value());

        ibo = IndexBuffer(indices, sizeof(indices));
        vao->SetIndexBuffer(&ibo.value());

        vbo->Unbind();
        vao->Unbind();

        shader = Shader("Copper-Editor/assets/shaders/shader.vert", "Copper-Editor/assets/shaders/shader.frag");

    }
    void Renderer::Render() {

        RendererAPI::ClearColor(0.18f, 0.18f, 0.18f);
        RendererAPI::Render(vao.value(), shader.value());

    }
    void Renderer::Shutdown() {

        //

    }

}
