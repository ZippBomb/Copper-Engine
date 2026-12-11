#include "Engine/Renderer/RendererAPI.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace Copper {

    void RendererAPI::Initialize() {

        if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)) {

            LogError("Failed to load OpenGL procs.");
            return;

        }

    }

    void RendererAPI::ClearColor(float r, float g, float b, float a) {

        glClear(GL_COLOR_BUFFER_BIT);
        glClearColor(r, g, b, a);

    }

}
