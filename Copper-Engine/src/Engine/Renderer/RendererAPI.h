#pragma once

#include "Engine/Core/Core.h"

#include "Engine/AssetStorage/AssetPtr.h"

namespace Copper {

    class VertexArray;

    class Camera;
    class Light;

    class Material;

    // A very low Level wrapper for the renderer api
    // Source is in the Platform/<API> for the current API
    class RendererAPI {

    public:
        RendererAPI() = delete;

        static void Initialize();

        static void ClearColor(const Color& color);
        static void ResizeViewport(const UVector2I& size);

        static void Render(VertexArray* vao, uint32 count, Light** lights, uint32 lightCount, AssetPtr<Material>* materials, uint32 materialCount);
        static void RenderLines(VertexArray* vao, uint32 vertexCount);

        // Getters

        static inline bool GetWireFrame() { return wireframe; }

        static inline Camera* GetCamera() { return camera; }

        // Setters

        static inline void SetCamera(Camera* cam) { camera = cam; }

        static void SetWireframe(bool value);
        static void SetShaderPath(const fs::path& vertexPath, const fs::path& fragmentPath);

    private:
        static bool wireframe;

        static Camera* camera;

    };

}
