#pragma once

// The core of the Renderer. Uses the medium level abstractions such as a Vertex Buffer, Vertex Array, Shader, etc.
// and takes in meshes, lights and materials, to render the final image. Doesn't directly use any Renderer API, instead
// using the RendererAPI class which calls the correct API calls.

#include "Engine/Core/Core.h"

namespace Copper {

    class Renderer {

    public:
        Renderer() = delete;

        static void Initialize();
        static void Render();
        static void Shutdown();

    };

}
