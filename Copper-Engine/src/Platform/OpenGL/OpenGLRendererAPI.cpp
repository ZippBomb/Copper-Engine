#include "cupch.h"
#include "Engine/Renderer/RendererAPI.h"

#include "Engine/Core/Engine.h"

#include "Engine/Input/Popup.h"

#include "Engine/Renderer/VertexArray.h"
#include "Engine/Renderer/Shader.h"
#include "Engine/Renderer/Material.h"
#include "Engine/Renderer/Renderer.h"

#include "Engine/Components/Transform.h"
#include "Engine/Components/Camera.h"
#include "Engine/Components/Light.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace Copper {

    bool RendererAPI::wireframe = false;

    Camera* RendererAPI::camera = nullptr;

    Shader shader;
    Shader lineShader;

    void RendererAPI::Initialize() {

        CUP_FUNCTION();
        VERIFY_STATE(Engine::State::Initialization, "Initialize the OpenGL Renderer API");

        if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)) {

            Input::ErrorPopup("GLAD error", "Failed to load glad during Renderer API Initialization");
            exit(-1);

        }

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glEnable(GL_DEPTH_TEST);

        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glFrontFace(GL_CCW);

        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

        lineShader.Create(ResourceDirectory() / "assets/Shaders/lineVertex.glsl", ResourceDirectory() / "assets/Shaders/lineFragment.glsl");

        LogStatus("\tOpenGL Renderer API initialized.");

    }

    void RendererAPI::ClearColor(const Color& color) {

        CUP_FUNCTION();

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glClearColor(color.r, color.g, color.b, 1.0f);

    }
    void RendererAPI::ResizeViewport(const UVector2I& size) {

        CUP_FUNCTION();

        glViewport(0, 0, size.x, size.y);

    }
    
    void RendererAPI::Render(VertexArray* vao, uint32 count, Light** lights, uint32 lightCount, MaterialAsset* materials, uint32 materialCount) {

        CUP_FUNCTION();

        CU_ASSERT(camera != nullptr, "Renderer was given no camera to render with.");

        vao->Bind();
        shader.Bind();

        CU_EDITOR_ASSERT_RETURN(materialCount < MAX_MATERIALS,, "Mas numbers of materials ({}) reached. Current number of materials: '{}'", MAX_MATERIALS, materialCount);
        for (uint32 i = 0; i < materialCount; i++) {

            MaterialAsset& material = materials[i];
            CU_ASSERT(material.IsValid(), "Invalid material asset used when rendering. UUID: {}", materials[i].AssetUUID());

            const std::string materialName = "materials[" + std::to_string(i) + "].";
            material->texture->Bind(i);

            shader.LoadInt(materialName + "texture", i); // texture
            shader.LoadColor(materialName + "albedo", material->albedo); // albedo
            shader.LoadFloat(materialName + "tiling", material->tiling); // tiling

        }

        // Vertex Shader

        shader.LoadMat4("ProjectionView", camera->CreateProjectionMatrix() * camera->CreateViewMatrix());

        // Fragment

        shader.LoadVec3("camPos", camera->GetTransform()->GetPosition());

        // Lights

        CU_EDITOR_ASSERT_RETURN(lightCount < MAX_LIGHTS + 1,, "Max number of lights ({}) reached. Current number of lights: '{}'", MAX_LIGHTS, lightCount);
        for (uint32 i = 0; i < lightCount; i++) {

            const std::string lightName = "lights[" + std::to_string(i) + "].";
            Light* light = lights[i];

            CU_ASSERT(light != nullptr, "lights[{}] is nullptr!", i);

            shader.LoadInt(lightName + "type", (uint32) light->type);
            shader.LoadVec3(lightName + "posOrDir", light->type == Light::Type::Point ? light->GetTransform()->GetGlobalPosition() : light->GetTransform()->GetForward());

            shader.LoadVec3(lightName + "color", light->color);
            shader.LoadFloat(lightName + "intensity", light->intensity);

        }
        shader.LoadInt("lightCount", lightCount);

        shader.LoadVec3("ambientColor", Renderer::GetAmbientColor());
        shader.LoadVec3("ambientDirection", Renderer::GetAmbientDirection());

        shader.LoadFloat("ambientStrength", 0.1f);
        shader.LoadFloat("specularStrength", 0.5f);

        glDrawElements(GL_TRIANGLES, count, GL_UNSIGNED_INT, 0);

    }
    void RendererAPI::RenderLines(VertexArray* vao, uint32 vertexCount) {

        CUP_FUNCTION();

        CU_ASSERT(camera != nullptr, "Renderer was given no camera to render with.");

        vao->Bind();
        lineShader.Bind();

        lineShader.LoadMat4("ProjectionView", camera->CreateProjectionMatrix() * camera->CreateViewMatrix());

        glLineWidth(3.0f);
        glDrawArrays(GL_LINES, 0, vertexCount);

    }

    void RendererAPI::SetWireframe(bool value) {

        CUP_FUNCTION();

        wireframe = value;

        if (value)
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        else
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    }
    void RendererAPI::SetShaderPath(const fs::path& vertexPath, const fs::path& fragmentPath) {

        CUP_FUNCTION();

        shader.Create(vertexPath, fragmentPath);

    }

}
