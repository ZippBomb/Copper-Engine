#include "Renderer.h"

#include "Engine/Renderer/RendererAPI.h"

namespace Copper {

    void Renderer::Initialize() {

        RendererAPI::Initialize();

    }
    void Renderer::Render() {

        RendererAPI::ClearColor(0.18f, 0.18f, 0.18f);

    }
    void Renderer::Shutdown() {

        //

    }

}
