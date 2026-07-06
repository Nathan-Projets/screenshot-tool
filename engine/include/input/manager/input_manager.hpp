#pragma once

#include <cstddef>
#include <initializer_list>
#include <memory>
#include <vector>

#include "input/common/types.hpp"
#include "input/device/keyboard.hpp"
#include "input/device/mouse.hpp"

namespace ng
{
    class InputManager
    {
    public:
        InputManager() = default;

        void Update();

        bool IsKeyDown(Key key) const;
        bool IsComboDown(std::initializer_list<Key> key) const;
        bool WasKeyPressed(Key key) const;
        bool WasKeyReleased(Key key) const;
        bool IsMouseButtonDown(MouseButton button) const;
        bool WasMouseButtonPressed(MouseButton button) const;
        bool WasMouseButtonReleased(MouseButton button) const;

        // if keyboard is the first register, it sets it as the active one
        void RegisterKeyboard(std::shared_ptr<IKeyboard> keyboard);
        // if mouse is the first register, it sets it as the active one
        void RegisterMouse(std::shared_ptr<IMouse> mouse);

        void SetActiveKeyboard(std::size_t index);
        void SetActiveMouse(std::size_t index);

        std::shared_ptr<IKeyboard> GetActiveKeyboard() const;
        std::shared_ptr<IMouse> GetActiveMouse() const;

        const std::vector<std::shared_ptr<IKeyboard>> &GetKeyboards() const;
        const std::vector<std::shared_ptr<IMouse>> &GetMice() const;

        const std::vector<Event> &GetEvents() const;

    private:
        std::vector<std::shared_ptr<IKeyboard>> m_keyboards;
        std::vector<std::shared_ptr<IMouse>> m_mice;
        std::size_t m_activeKeyboardIndex = 0;
        std::size_t m_activeMouseIndex = 0;
        std::vector<Event> m_events;
    };
}