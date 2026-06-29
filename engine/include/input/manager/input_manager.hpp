#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "input/common/types.hpp"
#include "input/backend/backend.hpp"
#include "input/device/keyboard.hpp"
#include "input/device/mouse.hpp"

namespace ng
{
    class InputManager
    {
    public:
        explicit InputManager(std::unique_ptr<IBackend> backend);

        void Update();
        void RefreshDevices();

        bool IsKeyDown(Key key) const;
        bool IsMouseButtonDown(MouseButton button) const;

        void RegisterKeyboard(std::shared_ptr<IKeyboard> keyboard);
        void RegisterMouse(std::shared_ptr<IMouse> mouse);

        void SetActiveKeyboard(std::size_t index);
        void SetActiveMouse(std::size_t index);

        std::shared_ptr<IKeyboard> GetActiveKeyboard() const;
        std::shared_ptr<IMouse> GetActiveMouse() const;

        const std::vector<std::shared_ptr<IKeyboard>> &GetKeyboards() const;
        const std::vector<std::shared_ptr<IMouse>> &GetMice() const;

        const std::vector<Event> &GetEvents() const;

    private:
        std::unique_ptr<IBackend> m_backend;
        std::vector<std::shared_ptr<IKeyboard>> m_keyboards;
        std::vector<std::shared_ptr<IMouse>> m_mice;
        std::size_t m_activeKeyboardIndex = 0;
        std::size_t m_activeMouseIndex = 0;
        std::vector<Event> m_events;
    };
}