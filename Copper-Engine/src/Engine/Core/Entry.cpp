#include "Engine/Core/Engine.h"
#include "Engine/Core/Logger.h"

namespace Copper {

    void EntryPoint(int argc, char** argv) {

        Logger::Initialize();

        Engine::Initialize();
        Engine::Run();
        Engine::Shutdown();

    }

}
