#include "Engine/Core/Engine.h"

namespace Copper {

    void EntryPoint(int argc, char** argv) {

        Engine::Initialize();
        Engine::Run();
        Engine::Shutdown();

    }

}
