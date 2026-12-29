#include "cupch.h"
#include "Renderer.h"

#include "Engine/Core/Engine.h"

#include "Engine/Renderer/VertexArray.h"
#include "Engine/Renderer/Buffer.h"
#include "Engine/Renderer/Texture.h"
#include "Engine/Renderer/Material.h"
#include "Engine/Renderer/Mesh.h"

#include "Engine/AssetStorage/AssetPtr.h"
#include "Engine/AssetStorage/AssetStorage.h"

#include "Engine/Components/Transform.h"
#include "Engine/Components/Light.h"

#include <GLM/ext/matrix_transform.hpp>

namespace Copper {

    constexpr uint32 MaxVertices = 20'000;
    constexpr uint32 MaxIndices = (uint32) (MaxVertices * 1.5f);

    constexpr uint32 MaxMaterials = 16;

    constexpr uint32 MaxLines = 10'000;
    constexpr uint32 MaxLineVertices = MaxLines * 2;

    bool Renderer::firstFrame = true;

    Color Renderer::ambientColor = Color::white;
    Vector3 Renderer::ambientDirection = Vector3(-0.489834040f, 0.210472092f, 0.846028447f);

    Color Renderer::skyboxColor = Color(0.18f, 0.18f, 0.18f);

    void InitializePrimitives();

    struct Vertex {

        Vector3 position;
        Vector3 color;
        Vector3 normal;

        Vector2 uv;
        uint32 materialIndex = 0;

#ifdef CU_EDITOR
        uint32 entityID = INVALID_ENTITY_ID;
#endif

    };
    struct LineVertex {

        Vector3 pos;
        Vector3 color;

    };

    VertexArray vao;
    VertexBuffer vbo;
    IndexBuffer ibo;

    uint32 verticesCount = 0;
    uint32 indicesCount = 0;

    Vertex* vertices = new Vertex[MaxVertices];
    uint32* indices = new uint32[MaxIndices];

    // Materials

    MaterialAsset* materials = new MaterialAsset[MaxMaterials];
    uint32 materialCount = 0;

    MaterialAsset whiteMaterial;

    // Lights

    Light** lights = new Light*[MAX_LIGHTS];
    uint32 lightCount = 0;

    // Lines

    VertexArray lineVao;
    VertexBuffer lineVbo;

    uint32 lineVertexCount = 0;
    LineVertex* lineVertices = new LineVertex[MaxLineVertices];

    // Misc.

    uint32 drawCalls = 0;

    void Renderer::Initialize() {

        CUP_FUNCTION();
        VERIFY_STATE(Engine::State::Initialization, "Initialize the Renderer");

        RendererAPI::Initialize();

        // 3D Geometry

        vao.Create(nullptr);
        
        vbo.Create(nullptr, MaxVertices * sizeof(Vertex), {

            ElementType::Vec3, // Position
            ElementType::Vec3, // Color
            ElementType::Vec3, // Normal

            ElementType::Vec2, // UV
            ElementType::UInt, // Material Index

#ifdef CU_EDITOR
            ElementType::UInt, // Entity ID
#endif

        });
        ibo.Create(nullptr, MaxIndices);

        vao.SetVertexBuffer(&vbo);
        vao.SetIndexBuffer(&ibo);
                
        vbo.Unbind();
        vao.Unbind();

        // Lines

        lineVao.Create(nullptr);

        lineVbo.Create(nullptr, MaxLineVertices * sizeof(LineVertex), {

            ElementType::Vec3, // Position
            ElementType::Vec3, // Color

        });
        lineVao.SetVertexBuffer(&lineVbo);

        lineVbo.Unbind();
        lineVao.Unbind();

        // Built in Assets

        whiteMaterial = AssetStorage::InsertAsset<Material>(UUID::GetNil());

        uint32 white = 0xffffffff;
        whiteMaterial->texture = AssetStorage::InsertAsset<Texture>(UUID::GetNil(), 1, 1, Texture::Format::RGBA, (uint8*)&white);

        materials[0] = whiteMaterial;
        materialCount = 1;

        InitializePrimitives();

        LogStatus("\tRenderer initialized.");

    }
    void Renderer::Restart() {

        CUP_FUNCTION();

        firstFrame = true;

    }

    void Renderer::StartFrame() {

        CUP_FUNCTION();

        drawCalls = 0;
        lightCount = 0;

        lineVertexCount = 0;

        RendererAPI::ClearColor(skyboxColor);

        StartBatch();

    }
    void Renderer::EndFrame() {

        CUP_FUNCTION();

        firstFrame = false;

    }

    void Renderer::StartBatch() {

        CUP_FUNCTION();

        verticesCount = 0;
        indicesCount = 0;

        materialCount = 1;

    }
    void Renderer::LoadBatch() {

        CUP_FUNCTION();

        if (verticesCount == 0 || indicesCount == 0) return;

        vbo.SetData((float*) vertices, verticesCount * sizeof(Vertex));
        ibo.SetData(indices, indicesCount);

    }
    void Renderer::RenderBatch() {

        CUP_FUNCTION();

        if (verticesCount == 0 || indicesCount == 0) return;

        CUP_START_FRAME("Render Batch");

        RendererAPI::Render(&vao, indicesCount, lights, lightCount, materials, materialCount);
        drawCalls++;

        CUP_END_FRAME();

    }
    void Renderer::NewBatch() {

        CUP_FUNCTION();

        LoadBatch();
        RenderBatch();

        StartBatch();

    }

    void Renderer::RenderLines() {

        CUP_FUNCTION();

        if (lineVertexCount == 0) return;

        lineVbo.SetData((float*) lineVertices, lineVertexCount * sizeof(LineVertex));
        RendererAPI::RenderLines(&lineVao, lineVertexCount);

        drawCalls++;

    }

    void Renderer::AddMesh(const MeshAsset& mesh, Transform* transform, const MaterialAsset& material) {

        CUP_FUNCTION();

        if (!mesh.IsValid()) return;

        CU_ASSERT(transform != nullptr, "Transform is nullptr!");

        const Matrix4& transformMat = transform->GetTransformMatrix();

        const uint32 iCount = (uint32) mesh->indices.size();
        const uint32 vertCount = (uint32) mesh->vertices.size();

        const uint32 matIndex = GetMaterialIndex(material);
        CU_ASSERT(matIndex != MaxMaterials, "Could not get material index of material '{}'", material.AssetUUID().ToString());

        // Check if batch is full

        if (indicesCount + iCount > MaxIndices ||
            verticesCount + vertCount > MaxVertices ||
            materialCount >= MaxMaterials) {

            NewBatch();

        }

        // Load Mesh Data

        for (uint32 i = 0; i < vertCount; i++) {

            Vertex& vertex = vertices[verticesCount + i];

            vertex.position = transformMat * Vector4(mesh->vertices[i], 1.0f);
            vertex.normal = (Matrix3) transformMat * mesh->normals[i];
            vertex.color = mesh->colors[i];

            vertex.uv = mesh->uvs[i];
            vertex.materialIndex = matIndex;

#ifdef CU_EDITOR
            vertex.entityID = transform->GetEntity().ID();
#endif

        }
        for (uint32 i = 0; i < iCount; i++)
            indices[indicesCount + i] = mesh->indices[i] + verticesCount;

        verticesCount += vertCount;
        indicesCount += iCount;

    }

    void Renderer::AddLine(const Vector3& start, const Vector3& end, const Color& color) {

        CUP_FUNCTION();

        if (lineVertexCount >= MaxLineVertices) {

            LogError("Max amount of lines reached ({})", MaxLines);
            return;

        }

        LineVertex* vertex = &lineVertices[lineVertexCount];
        vertex->pos = start;
        vertex->color = color;

        vertex = &lineVertices[lineVertexCount + 1];
        vertex->pos = end;
        vertex->color = color;

        lineVertexCount += 2;

    }
    void Renderer::AddLine(const Vector3& start, const Vector3& end, const Color& color, Transform* transform) {

        CUP_FUNCTION();

        AddLine(transform->GetTransformMatrix() * Vector4(start, 1.0f), transform->GetTransformMatrix() * Vector4(end, 1.0f), color);

    }
    void Renderer::AddCube(const Vector3& centre, const Vector3& size, const Color& color, Transform* transform) {

        CUP_FUNCTION();

        const Vector3 half = size / 2.0f;

        // Bottom

        static const Vector3 v0 = Vector3(-half.x, -half.y, half.z);
        static const Vector3 v1 = Vector3(half.x, -half.y, half.z);
        static const Vector3 v2 = Vector3(half.x, -half.y, -half.z);
        static const Vector3 v3 = Vector3(-half.x, -half.y, -half.z);

        // Top

        static const Vector3 v4 = Vector3(-half.x, half.y, half.z);
        static const Vector3 v5 = Vector3(half.x, half.y, half.z);
        static const Vector3 v6 = Vector3(half.x, half.y, -half.z);
        static const Vector3 v7 = Vector3(-half.x, half.y, -half.z);

        // Lines

        AddLine(centre + v0, centre + v1, color, transform);
        AddLine(centre + v1, centre + v2, color, transform);
        AddLine(centre + v2, centre + v3, color, transform);
        AddLine(centre + v3, centre + v0, color, transform);

        AddLine(centre + v4, centre + v5, color, transform);
        AddLine(centre + v5, centre + v6, color, transform);
        AddLine(centre + v6, centre + v7, color, transform);
        AddLine(centre + v7, centre + v4, color, transform);

        AddLine(centre + v0, centre + v4, color, transform);
        AddLine(centre + v1, centre + v5, color, transform);
        AddLine(centre + v2, centre + v6, color, transform);
        AddLine(centre + v3, centre + v7, color, transform);

    }

    void Renderer::AddLight(Light* light) {

        CUP_FUNCTION();

        CU_EDITOR_ASSERT_RETURN(lightCount < MAX_LIGHTS,, "Max amount of lights reached ({})", MAX_LIGHTS);

        lights[lightCount] = light;
        lightCount++;

    }
    void Renderer::ClearLights() {

        CUP_FUNCTION();

        lightCount = 0;

    }

    // This function is called at the end of each frame to render the last batch.
    void Renderer::Render(Camera* cam, bool gizmos) {

        CUP_FUNCTION();

        RendererAPI::SetCamera(cam);
        RendererAPI::Render(&vao, indicesCount, lights, lightCount, materials, materialCount);
        if (gizmos)
            Renderer::RenderLines();

    }

    uint32 Renderer::GetMaterialIndex(const MaterialAsset& material) {

        CUP_FUNCTION();

        if (!material.IsValid() || materialCount == MaxMaterials) return MaxMaterials;

        for (uint32 i = 1; i < materialCount; i++) {

            if (materials[i] != material) continue;
            return i;

        }

        materials[materialCount] = material;
        materialCount++;

        return materialCount - 1;

    }

}

namespace Copper {

    const MaterialAsset& Material::WhiteMaterial() {

        CU_ASSERT(whiteMaterial, "White material is invalid");
        return whiteMaterial;

    }
    const TextureAsset& Texture::WhiteTexture() {

        CU_ASSERT(whiteMaterial, "White material is invalid");
        CU_ASSERT(whiteMaterial->texture, "White texture is invalid");
        return whiteMaterial->texture;

    }

}
