#include "Engine.h"

#include "Engine/Core/Window.h"

#include "Engine/Renderer/Renderer.h"

#include <optional>

namespace Copper {

    std::optional<Window> window;

    void Engine::Initialize() {

        Log("Engine initialization");

        window = Window("Copper-Engine", 1280, 720);

        Renderer::Initialize();

    }
    void Engine::Run() {

        Log("Engine running");

        CU_ASSERT(window.has_value(), "Main window was not created")

        while (!GetWindow()->ShouldClose()) {

            GetWindow()->Update();
            Renderer::Render();

        }

    }
    void Engine::Shutdown() {

        Log("Engine shutdown");

        GetWindow()->Shutdown();

    }

    Window* Engine::GetWindow() { return &window.value(); }

}
