#include "Engine.h"

namespace Copper {

    void Engine::Initialize() {

        Log("Engine initialization");

    }
    void Engine::Run() {

        LogWarn("Engine running");

    }
    void Engine::Shutdown() {

        LogError("Engine shutdown");

    }

}
