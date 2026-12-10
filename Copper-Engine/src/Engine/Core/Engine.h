#pragma once

namespace Copper {

    class Engine {

        friend void EntryPoint(int argc, char** argv);

    public:
        Engine() = delete;

    protected:
        static void Initialize();
        static void Run();
        static void Shutdown();

    };

}
