#pragma once

// The entry point of every Copper-Engine application. Handles the engine initialization and starts it up properly.
// All you need to do is include this file once in any .cpp file of your project.

namespace Copper {

    void EntryPoint(int argc, char** argv);

}

int main(int argc, char** argv) {

    Copper::EntryPoint(argc, argv);
    return 0;

}
