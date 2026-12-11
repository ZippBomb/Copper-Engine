#pragma once

#include "Engine/Core/Core.h"

namespace Copper {

    class RendererAPI {

    public:
        RendererAPI() = delete;

        static void Initialize();

        static void ClearColor(float r, float g, float b, float a = 1.0f);

    };

}
