#include "cupch.h"
#include "Input.h"

#include "Engine/Core/Engine.h"
#include "Engine/Core/Window.h"

#include "Engine/Events/InputEvents.h"

#include <portable-file-dialogs.h>

namespace Copper::Input {

    Window* window;

    // Key states

    std::unordered_map<KeyCode, KeyState> keyStates;
    std::vector<KeyCode> keysToUpdate;

    // Cursor

    CursorMode cursorMode = CursorMode::Normal;

    Vector2I prevCursorPosition;
    Vector2I cursorMotion;

    bool OnKeyPressed(const KeyEvent* e);
    bool OnKeyReleased(const KeyEvent* e);

    bool OnButtonPressed(const MouseEvent* e);
    bool OnButtonReleased(const MouseEvent* e);
    bool OnMouseMove(const MouseEvent* e);

    void Initialize(Window* win) {

        CUP_FUNCTION();

        VERIFY_STATE(Engine::State::Initialization, "Initialize Input");
        CU_ASSERT(win != nullptr, "Invalid window passed to Input::Initialize().");

        window = win;

        window->GetKeyPressedEvent() += OnKeyPressed;
        window->GetKeyReleasedEvent() += OnKeyReleased;

        window->GetMouseButtonPressedEvent() += OnButtonPressed;
        window->GetMouseButtonReleasedEvent() += OnButtonReleased;
        window->GetMouseMoveEvent() += OnMouseMove;

#ifdef CU_DEBUG
        if (!pfd::settings::available())
#ifdef CU_LINUX
            LogError("Portable File Dialogs are not available! You might be missing these packages:\n\tKDE: KDialog\n\tGnome: Zenity/Matedialog/Qarma");
#elif CU_WINDOWS
            LogError("Portable File Dialogs are not available!");
#endif
#endif

        pfd::settings::verbose(false);

        prevCursorPosition = GetCursorPosition();

    }
    void Update() {

        CUP_FUNCTION();

        for (KeyCode key : keysToUpdate) {

            auto it = keyStates.find(key);
            switch (it->second) {

            case KeyState::Pressed: it->second = KeyState::Down; break;
            case KeyState::Released: it->second = KeyState::None; break;
            default: break;

            }

        }
        keysToUpdate.clear();

        cursorMotion = Vector2I::zero;

    }

    KeyState GetKeyState(KeyCode key) {

        CUP_FUNCTION();

        // The [] operator will insert (and return) KeyState::None if key is not present in the map, which is perfectly fine,
        // In the future when a KeyEvent is generated for key, it will already be present in the keyStates map because of this.

        return keyStates[key];

    }

    bool OnKeyPressed(const KeyEvent* data) {

        CUP_FUNCTION();

        keyStates[data->key] = KeyState::Pressed;
        keysToUpdate.push_back(data->key);

        return true;

    }
    bool OnKeyReleased(const KeyEvent* data) {

        CUP_FUNCTION();

        keyStates[data->key] = KeyState::Released;
        keysToUpdate.push_back(data->key);

        return true;

    }

    bool OnButtonPressed(const MouseEvent* data) {

        CUP_FUNCTION();

        keyStates[data->button] = KeyState::Pressed;
        keysToUpdate.push_back(data->button);

        return true;

    }
    bool OnButtonReleased(const MouseEvent* data) {

        CUP_FUNCTION();

        keyStates[data->button] = KeyState::Released;
        keysToUpdate.push_back(data->button);

        return true;

    }
    bool OnMouseMove(const MouseEvent* data) {

        CUP_FUNCTION();

        cursorMotion = data->position - prevCursorPosition;
        prevCursorPosition = data->position;

        return true;

    }

    // Getters

    CursorMode GetCursorMode() { return cursorMode; }

    const Vector2I& GetCursorMotion() { return cursorMotion; }

    // Setters

    void SetCursorMode(CursorMode mode) {

        CUP_FUNCTION();

        cursorMode = mode;
        window->SetCursorMode(mode);

    }

}
