#pragma once

#include "Engine/Core/Core.h"

#include "Engine/Events/Event.h"

// Check if the engine is in the correct state
#define VERIFY_STATE(state, task) CU_ASSERT((Engine::GetState() == state), "Cannot {} because of invalid Engine State.\nExpected State: {}\nCurrent State: {}", task, EngineStateToString(state), EngineStateToString(Engine::GetState()))

namespace Copper {

    class Window;

    class FrameBuffer;
    class UIContext;

    class Scene;

    class Engine {

    public:
        enum class State : uint8 {

            Entry, // Before EngineInitialize is called
            Initialization, // Only for internal use, logger, scripting, etc get initialized during this state
            PostInitialization, // Before The first frame is rendered, AppPostInitEven is called during this
            Running, // Logical duh
            Shutdown, // The last frame

        };

        Engine() = delete;

        // Core

        static void Initialize();
        static void Run();
        static void Shutdown();

        // Events

        static Event<void> postInitEvent;

        static Event<void> updateEvent;
        static Event<void> uiUpdateEvent;

        static Event<void> preShutdownEvent;
        static Event<void> postShutdownEvent;

        // Getters

        static inline State GetState() { return state; }

        static inline float GetDeltaTime() { return deltaTime; }

        static Window& GetWindow();

        static FrameBuffer& GetMainFrameBuffer();
        static UIContext& GetMainUIContext();

        static Scene& GetCurrentScene();

        // Setters

        static void SetWindowAsCurrent();

    private:
        static State state;

        static float deltaTime;

        static bool OnWindowClose(const void* unused);
        static bool OnWindowResize(const void* unused);

    };

    inline constexpr const char* EngineStateToString(Engine::State state) {

        switch (state) {

            case Engine::State::Entry: return "Entry"; break;
            case Engine::State::Initialization: return "Initialization"; break;
            case Engine::State::PostInitialization: return "Post Initialization"; break;
            case Engine::State::Running: return "Running"; break;
            case Engine::State::Shutdown: return "Shutdown"; break;

        }

        LogError("Invalid engine state: {}", static_cast<uint8>(state));
        return "";

    }

}
