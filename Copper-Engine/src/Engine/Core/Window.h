#pragma once

#include "Engine/Core/Core.h"

#include "Engine/Events/WindowEvent.h"
#include "Engine/Events/InputEvents.h"

namespace Copper {

    namespace Input { enum class CursorMode : uint8; }

    struct WindowData {

        UVector2I size;
        std::string title;

        bool focused = true;

        Event<void> windowCloseEvent;
        Event<WindowFocusedEvent> windowFocusedEvent;
        Event<WindowResizeEvent> windowResizeEvent;

        Event<KeyEvent> keyPressedEvent;
        Event<KeyEvent> keyRepeatEvent;
        Event<KeyEvent> keyReleasedEvent;

        Event<MouseEvent> mouseMoveEvent;
        Event<MouseEvent> mouseButtonPressedEvent;
        Event<MouseEvent> mouseButtonReleasedEvent;

        WindowData() = default;

    };

    class Window {

    public:
        Window() = default;
        Window(const std::string& title, uint32 width, uint32 height, bool maximize = true) { Create(title, width, height, maximize); }

        void Create(const std::string& title, uint32 width, uint32 height, bool maximize = true);
        void Update();
        void Shutdown();

        static void InitializeBackend();
        static void ShutdownBackend();

        void SetAsCurrentContext();

        inline void* GetWindowPtr() const { return m_windowPtr; }

        // Getters

        float GetTime() const;

        inline uint32 GetWidth() const { return m_data.size.x; }
        inline uint32 GetHeight() const { return m_data.size.y; }
        inline const UVector2I& GetSize() const { return m_data.size; }
        inline float GetAspectRatio() const { return static_cast<float>(m_data.size.x) / m_data.size.y; }

        inline const std::string& GetTitle() const { return m_data.title; }

        inline bool IsFocused() const { return m_data.focused; }

        // Setters

        void SetWidth(uint32 value);
        void SetHeight(uint32 value);
        void SetSize(const UVector2I& size);

        void SetTitle(const std::string& title);

        void SetCursorMode(Input::CursorMode value);

        // Events

        inline Event<void>& GetWindowCloseEvent() { return m_data.windowCloseEvent; };
        inline Event<WindowFocusedEvent>& GetWindowFocusedEvent() { return m_data.windowFocusedEvent; };
        inline Event<WindowResizeEvent>& GetWindowResizeEvent() { return m_data.windowResizeEvent; };

        inline Event<KeyEvent>& GetKeyPressedEvent() { return m_data.keyPressedEvent; }
        inline Event<KeyEvent>& GetKeyRepeatEvent() { return m_data.keyRepeatEvent; }
        inline Event<KeyEvent>& GetKeyReleasedEvent() { return m_data.keyReleasedEvent; }

        inline Event<MouseEvent>& GetMouseMoveEvent() { return m_data.mouseMoveEvent; }
        inline Event<MouseEvent>& GetMouseButtonPressedEvent() { return m_data.mouseButtonPressedEvent; }
        inline Event<MouseEvent>& GetMouseButtonReleasedEvent() { return m_data.mouseButtonReleasedEvent; }

    private:
        WindowData m_data;
        void* m_windowPtr = nullptr;

        void SetupEvents();

    };

    Window& GetWindow();
    UVector2I GetWindowSize();
    float GetWindowAspectRatio();

    void SetMainWindowAsCurrent();
    void SetWindowSize(const UVector2I& size);

}
