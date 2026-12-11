#include "Engine/Core/Window.h"

#include <GLFW/glfw3.h>

#define WINDOW static_cast<GLFWwindow*>(m_window)

namespace Copper {

    Window::Window(const char* title, uint32 width, uint32 height) {

        // Move to a platform init function
        if (!glfwInit()) {

            LogError("Failed to intialize GLFW.");
            return;

        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        m_window = glfwCreateWindow(width, height, title, nullptr, nullptr);
        CU_ASSERT(m_window != nullptr, "Failed to create GLFW window '{}'", title);

        glfwMakeContextCurrent(WINDOW);
        glfwSetWindowUserPointer(WINDOW, this);

    }

    void Window::Update() {

        CU_ASSERT(m_window != nullptr, "Can't update an invalid window.");

        glfwPollEvents();
        glfwSwapBuffers(WINDOW);

    }
    void Window::Shutdown() {

        glfwDestroyWindow(WINDOW);
        glfwTerminate();

    }

    bool Window::ShouldClose() { return glfwWindowShouldClose(WINDOW); }

}
