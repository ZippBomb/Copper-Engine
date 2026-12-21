#include "cupch.h"
#include "Engine/Core/Window.h"

#include "Engine/Core/Engine.h"

#include "Engine/Input/KeyCodes.h"
#include "Engine/Input/Input.h"
#include "Engine/Input/Popup.h"

#include <GLFW/glfw3.h>

#define WINDOW static_cast<GLFWwindow*>(m_windowPtr)
#define GETWINDATA static_cast<WindowData*>(glfwGetWindowUserPointer(window))

namespace Copper {

    void Window::Create(const std::string& title, uint32 width, uint32 height, bool maximize) {

        CUP_FUNCTION();

        if (m_windowPtr != nullptr) {

            LogError("Window {} was already created, please call Shutdown() first", title);
            return;

        }

        m_data.title = title;

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        m_windowPtr = (void*) glfwCreateWindow(width, height, m_data.title.c_str(), NULL, NULL);
        CU_ASSERT(m_windowPtr != nullptr, "Could not create the GLFW window for window {}", m_data.title);

        glfwMakeContextCurrent(WINDOW);
        glfwSetWindowUserPointer(WINDOW, &m_data);
        if (maximize)
            glfwMaximizeWindow(WINDOW);

        glfwGetWindowSize(WINDOW, (int32*) &m_data.size.x, (int32*) &m_data.size.y);

        SetupEvents();

        LogStatus("Created window {}, size: {}.", m_data.title, m_data.size);

    }
    void Window::Update() {

        CUP_FUNCTION();

        CU_ASSERT(m_windowPtr != nullptr, "Invalid window pointer on window '{}'", m_data.title);

        glfwPollEvents();
        glfwSwapBuffers(WINDOW);

    }
    void Window::Shutdown() {

        CUP_FUNCTION();

        glfwDestroyWindow(WINDOW);

    }

    void Window::InitializeBackend() {

        CUP_FUNCTION();

#ifdef CU_EDITOR
        VERIFY_STATE(Engine::State::Entry, "Initialize GLFW");
#else
        VERIFY_STATE(Engine::State::Initialization, "Initialize GLFW");
#endif

        if (glfwInit()) return;

        Input::ErrorPopup("GLFW error", "Failed to initialize GLFW.");
        exit(-1);

    }
    void Window::ShutdownBackend() {

        CUP_FUNCTION();

        VERIFY_STATE(Engine::State::Shutdown, "Shutdown GLFW");

        glfwTerminate();

    }

    void Window::SetAsCurrentContext() {

        CUP_FUNCTION();

        glfwMakeContextCurrent(WINDOW);

    }

    void Window::SetupEvents() {

        CUP_FUNCTION();

        glfwSetWindowCloseCallback(WINDOW, [](GLFWwindow* window) {

            WindowData* winData = GETWINDATA;

            winData->windowCloseEvent(nullptr);

        });
        glfwSetWindowFocusCallback(WINDOW, [](GLFWwindow* window, int32 focused) {

            WindowData* winData = GETWINDATA;
            WindowFocusedEvent data;

            data.focused = winData->focused = focused;
            winData->windowFocusedEvent(&data);

        });
        glfwSetWindowSizeCallback(WINDOW, [](GLFWwindow* window, int32 width, int32 height) {

            WindowData* winData = GETWINDATA;
            WindowResizeEvent data;

            data.width = winData->size.x = width;
            data.height = winData->size.y = height;
            winData->windowResizeEvent(&data);

        });

        glfwSetKeyCallback(WINDOW, [](GLFWwindow* window, int32 key, int32 scancode, int32 action, int32 mods) {

            WindowData* winData = GETWINDATA;
            KeyEvent data;

            data.key = static_cast<KeyCode>(key);

            switch (action) {

            case GLFW_PRESS: winData->keyPressedEvent(&data); break;
            case GLFW_REPEAT: winData->keyRepeatEvent(&data); break;
            case GLFW_RELEASE: winData->keyReleasedEvent(&data); break;
            default: break;

            }

        });
        glfwSetMouseButtonCallback(WINDOW, [](GLFWwindow* window, int32 button, int32 action, int32 mods) {

            WindowData* winData = GETWINDATA;
            MouseEvent data;

            uint16 keycode = static_cast<uint16>(KeyCode::Mouse0) + button;
            data.button = static_cast<KeyCode>(keycode);

            switch (action) {

            case GLFW_PRESS: winData->mouseButtonPressedEvent(&data); break;
            case GLFW_RELEASE: winData->mouseButtonReleasedEvent(&data); break;
            default: break;

            }

        });

        glfwSetCursorPosCallback(WINDOW, [](GLFWwindow* window, double x, double y) {

            WindowData* winData = GETWINDATA;
            MouseEvent data;

            data.position.x = static_cast<int32>(x);
            data.position.y = static_cast<int32>(y);
            winData->mouseMoveEvent(&data);

        }); 

    }

    float Window::GetTime() const {

        CUP_FUNCTION();

        return (float) glfwGetTime();

    }

    void Window::SetWidth(uint32 value) {

        CUP_FUNCTION();

        glfwSetWindowSize(WINDOW, value, m_data.size.y);
        m_data.size.x = value;

    }
    void Window::SetHeight(uint32 value) {

        CUP_FUNCTION();

        glfwSetWindowSize(WINDOW, m_data.size.x, value);
        m_data.size.y = value;

    }
    void Window::SetSize(const UVector2I& size) {

        CUP_FUNCTION();

        glfwSetWindowSize(WINDOW, size.x, size.y);
        m_data.size.x = size.x;
        m_data.size.y = size.y;

    }

    void Window::SetTitle(const std::string& title) {

        CUP_FUNCTION();

        glfwSetWindowTitle(WINDOW, title.c_str());
        m_data.title = title;

    }

    void Window::SetCursorMode(Input::CursorMode value) {

        CUP_FUNCTION();

        glfwSetInputMode(WINDOW, GLFW_CURSOR, GLFW_CURSOR_NORMAL + static_cast<uint8>(value));

    }

}
