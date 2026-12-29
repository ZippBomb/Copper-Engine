#pragma once

#include "Engine/Core/Core.h"

#include "Engine/AssetStorage/AssetPtr.h"

#include "Engine/Renderer/RendererAPI.h"

namespace Copper {

    class VertexArray;

    class Transform;
    class Camera;
    class Light;

    class Material;
    class Mesh;

    class Renderer {

        friend class Engine;
        friend class Scene;

    public:
        Renderer() = delete;

        static void Initialize();
        static void Restart();

        static void StartBatch();
        static void LoadBatch();
        static void RenderBatch();
        static void NewBatch();

        static void RenderLines();

        static void AddMesh(const AssetPtr<Mesh>& mesh, Transform* transform, const AssetPtr<Material>& material);

        static void AddLine(const Vector3& start, const Vector3& end, const Color& color);
        static void AddLine(const Vector3& start, const Vector3& end, const Color& color, Transform* transform);
        static void AddCube(const Vector3& centre, const Vector3& size, const Color& color, Transform* transform);

        static void AddLight(Light* light);
        static void ClearLights();

        // Getters

        static inline bool GetWireframe() { return RendererAPI::GetWireFrame(); }

        static inline bool IsFirstFrame() { return firstFrame; }

        static inline Color& GetAmbientColor() { return ambientColor; }
        static inline Vector3& GetAmbientDirection() { return ambientDirection; }

        static inline Color& GetSkyboxColor() { return skyboxColor; }

        // Setters

        static inline void SetCamera(Camera* cam) { RendererAPI::SetCamera(cam); }

        static void SetWireframe(bool value = true) { RendererAPI::SetWireframe(value); }
        static void SetShaderPath(const fs::path &vertexPath, const fs::path& fragmentPath) { RendererAPI::SetShaderPath(vertexPath, fragmentPath); }

    private:
        static bool firstFrame;

        static Color ambientColor;
        static Vector3 ambientDirection;

        static Color skyboxColor;

        static void StartFrame();
        static void EndFrame();

        static void Render(Camera* cam, bool gizmos);

        static uint32 GetMaterialIndex(const AssetPtr<Material>& material);

    };

    

}
