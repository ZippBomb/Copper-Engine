#include "cupch.h"
#include "Engine.h"

#include "Engine/Core/Window.h"
#include "Engine/Core/SignalHandler.h"

#include "Engine/Renderer/Renderer.h"
#include "Engine/Renderer/FrameBuffer.h"
#include "Engine/UI/ImGui.h"

#include "Engine/Input/AxisManager.h"

#include "Engine/Scene/Scene.h"

#include "Engine/Components/Camera.h"

#include "Engine/Physics/PhysicsEngine.h"

#include "Engine/Scripting/ScriptingEngine.h"

#ifdef CU_EDITOR
extern Copper::Window* GetEditorWindow();
#endif

namespace Copper {

    namespace Renderer { void EndFrame(); }

    // Core

    Engine::State Engine::state = Engine::State::Entry;

    Event<void> Engine::postInitEvent;

    Event<void> Engine::updateEvent;
    Event<void> Engine::uiUpdateEvent;

    Event<void> Engine::preShutdownEvent;
    Event<void> Engine::postShutdownEvent;

    // Renderer

#ifdef CU_EDITOR
    static Window* window = nullptr; // Editor creates its own window and then passes it to the Engine
#else
    static Window window;
#endif
    static FrameBuffer fbo = FrameBuffer();
    static UIContext mainUIContext = UIContext();

    // Scene

    static Scene scene;

    // Game

    static float lastFrameTime = 0.0f;
    float Engine::deltaTime = 0.0f;

    void Engine::Initialize() {

        CUP_FUNCTION();

        VERIFY_STATE(State::Entry, "Initialize the Engine");
        state = State::Initialization;

        LogStatus("Initializing Copper-Engine.");

#ifdef CU_DEBUG
        // Monos watchdog gets called first, which is on one hand good since the current trace system sucks ass
        SignalHandler::RegisterHandler(SignalHandler::Signal::Abort, Profiler::CrashHandler);
        SignalHandler::RegisterHandler(SignalHandler::Signal::Segfault, Profiler::CrashHandler);
#endif

        // Window & Renderer Initialization

#ifdef CU_EDITOR
        window = GetEditorWindow();
        CU_ASSERT(window != nullptr, "GetEditorWindow() returned nullptr, check if you have created a window in AppEntryPoint.");
#else
        Window::InitializeBackend();
        window.Create("Copper Engine", 1280, 720);
#endif

        GetWindow().GetWindowCloseEvent() += OnWindowClose;
#ifndef CU_EDITOR
        GetWindow().GetWindowResizeEvent() += OnWindowResize;
#endif

        Renderer::Initialize();
        Renderer::SetShaderPath(ResourceDirectory() / "assets/Shaders/vertexDefault.glsl", ResourceDirectory() / "assets/Shaders/fragmentDefault.glsl");
        fbo.Create(UVector2I(1280, 720), { FrameBuffer::Attachment::Format::RGB8 }); // TODO: Find a solution to this (maybe store the resolution somewhere ?)
        LogStatus("\tMain frame buffer created.");

        mainUIContext.Initialize(GetWindow(), true);
        LogStatus("\tMain UI Context initialized.");

        // Input

        Input::Initialize(&GetWindow());
        Input::InitializeAxisManager();

        LogStatus("\tInput system initialized.");

        // Other systems initialization

        PhysicsEngine::Initialize();
        Scripting::Initialize();

        // Finalization
        
        LogStatus("Copper-Engine initialized.");

        state = State::PostInitialization;
        postInitEvent(nullptr);

    }
    void Engine::Run() {

        CUP_FUNCTION();

        VERIFY_STATE(State::PostInitialization, "Run the Engine");
        state = State::Running;

        while (state == State::Running) {

            CUP_START_FRAME(nullptr);

            // Calculate delta time

            float time = GetWindow().GetTime();
            deltaTime = time - lastFrameTime;
            lastFrameTime = time;

            // Update

            CUP_START_FRAME("Window");

            GetWindow().Update();

            CUP_END_FRAME();

            CUP_START_FRAME("Scene");

            fbo.Bind();
            scene.Update(deltaTime);
            fbo.Unbind();

            updateEvent(nullptr);

            Renderer::EndFrame();
            RendererAPI::ResizeViewport(GetWindow().GetSize());

            CUP_END_FRAME();

            // UI Time window

            CUP_START_FRAME("UI");

            mainUIContext.Begin();
            uiUpdateEvent(nullptr);
            mainUIContext.End();

            CUP_END_FRAME();

            Input::Update();

            CUP_END_FRAME(); // Main

        }

    }
    void Engine::Shutdown() {

        CUP_FUNCTION();

        VERIFY_STATE(State::Shutdown, "Shutdown the Engine");

        LogStatus("Shutting down Copper-Engine.");

        mainUIContext.Shutdown();
        LogStatus("\tMain UI context shut down.");

        GetWindow().Shutdown();
        LogStatus("\tMain window shut down.");
        Window::ShutdownBackend();

        Scripting::Shutdown();
        PhysicsEngine::Shutdown();

        LogStatus("Copper-Engine shut down.");

        postShutdownEvent(nullptr);

    }

    bool Engine::OnWindowClose(const void* unused) {

        CUP_FUNCTION();

        LogStatus("Window close event has been attempted.");

        if (!preShutdownEvent(nullptr)) {

            LogStatus("Window close has been blocked.");
            return false;

        }
        state = State::Shutdown;

        return true;

    }
    bool Engine::OnWindowResize(const void* _) {

        CUP_FUNCTION();

        // Editor handles resizing on its own

#ifndef CU_EDITOR
        data.fbo.Resize(data.GetWindow().GetSize());
        data.scene.GetMainCamera()->Resize(data.GetWindow().GetSize());
#endif

        return true;

    }

    // Getters

    Window& Engine::GetWindow() {

        CUP_FUNCTION();

#ifdef CU_EDITOR
        return *window;
#else
        return window;
#endif

    }

    FrameBuffer& Engine::GetMainFrameBuffer() { return fbo; }
    UIContext& Engine::GetMainUIContext() { return mainUIContext; }

    Scene& Engine::GetScene() { return scene; }

    // Setters

    void Engine::SetWindowAsCurrent() { GetWindow().SetAsCurrentContext(); }

    // Declaration in Window.h
    // TODO: Remove this, this can be handled by separating the fbo size from the window size, and every place
    //       that needs the fbo size will get the fbo size as that is the "game window". No need for these ifdefs

    UVector2I GetWindowSize() {

#ifdef CU_EDITOR
        return fbo.GetSize();
#else
        return GetWindow().GetSize();
#endif

    }
    float GetWindowAspectRatio() {

#ifdef CU_EDITOR
        return static_cast<float>(fbo.GetSize().x) / fbo.GetSize().y;
#else
        return window.GetAspectRatio();
#endif

    }

    void SetWindowSize(const UVector2I& size) {

        CUP_FUNCTION();

#ifdef CU_EDITOR
        if (fbo.GetSize() == size) return;

        fbo.Resize(size);
        scene.GetMainCamera()->Resize(size);
#else
        window.SetSize(size);
#endif

    }

}
