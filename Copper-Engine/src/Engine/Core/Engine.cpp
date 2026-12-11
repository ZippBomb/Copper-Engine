#include "Engine.h"

#include "Engine/Core/Window.h"

#include <optional>

namespace Copper {

    std::optional<Window> window;

    void Engine::Initialize() {

        Log("Engine initialization");

        window = Window("Copper-Engine", 1280, 720);

    }
    void Engine::Run() {

        Log("Engine running");

        CU_ASSERT(window.has_value(), "Main window was not created")

        while (!GetWindow()->ShouldClose()) {

            GetWindow()->Update();

        }

    }
    void Engine::Shutdown() {

        Log("Engine shutdown");

    }

    Window* Engine::GetWindow() { return &window.value(); }

}
