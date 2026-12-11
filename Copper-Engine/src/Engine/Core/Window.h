#pragma once

#include "Engine/Core/Engine.h"

namespace Copper {

    class Window {

    public:
        Window(const char* title, uint32 width, uint32 height);

        void Update();
        void Shutdown();

        bool ShouldClose();

        inline void* GetWindow() const { return m_window; }

    private:
        void* m_window = nullptr;

    };

}
