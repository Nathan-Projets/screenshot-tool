#include "input/manager/input_manager.hpp"

namespace ng
{
    void InputManager::Update()
    {
        m_events.clear();

        for (const auto &keyboard : m_keyboards)
        {
            if (keyboard)
            {
                keyboard->Update();
                const auto keyboardEvents = keyboard->ConsumeEvents();
                m_events.insert(m_events.end(), keyboardEvents.begin(), keyboardEvents.end());
            }
        }

        for (const auto &mouse : m_mice)
        {
            if (mouse)
            {
                mouse->Update();
                const auto mouseEvents = mouse->ConsumeEvents();
                m_events.insert(m_events.end(), mouseEvents.begin(), mouseEvents.end());
            }
        }
    }

    bool InputManager::IsKeyDown(Key key) const
    {
        if (const auto keyboard = GetActiveKeyboard())
        {
            return keyboard->IsKeyDown(key);
        }
        return false;
    }

    bool InputManager::IsComboDown(std::initializer_list<Key> keys) const
    {
        if (const auto keyboard = GetActiveKeyboard())
        {
            return keyboard->IsComboDown(keys);
        }
        return false;
    }

    bool InputManager::WasKeyPressed(Key key) const
    {
        if (const auto keyboard = GetActiveKeyboard())
        {
            return keyboard->WasKeyPressed(key);
        }
        return false;
    }

    bool InputManager::WasKeyReleased(Key key) const
    {
        if (const auto keyboard = GetActiveKeyboard())
        {
            return keyboard->WasKeyReleased(key);
        }
        return false;
    }

    bool InputManager::IsMouseButtonDown(MouseButton button) const
    {
        if (const auto mouse = GetActiveMouse())
        {
            return mouse->IsButtonDown(button);
        }
        return false;
    }

    bool InputManager::WasMouseButtonPressed(MouseButton button) const
    {
        if (const auto mouse = GetActiveMouse())
        {
            return mouse->WasButtonPressed(button);
        }
        return false;
    }

    bool InputManager::WasMouseButtonReleased(MouseButton button) const
    {
        if (const auto mouse = GetActiveMouse())
        {
            return mouse->WasButtonReleased(button);
        }
        return false;
    }

    void InputManager::RegisterKeyboard(std::shared_ptr<IKeyboard> keyboard)
    {
        if (keyboard)
        {
            if (m_keyboards.empty())
            {
                SetActiveKeyboard(0);
            }
            m_keyboards.push_back(std::move(keyboard));
        }
    }

    void InputManager::RegisterMouse(std::shared_ptr<IMouse> mouse)
    {
        if (mouse)
        {
            if (m_mice.empty())
            {
                SetActiveMouse(0);
            }
            m_mice.push_back(std::move(mouse));
        }
    }

    void InputManager::SetActiveKeyboard(std::size_t index)
    {
        if (index < m_keyboards.size())
        {
            m_activeKeyboardIndex = index;
        }
    }

    void InputManager::SetActiveMouse(std::size_t index)
    {
        if (index < m_mice.size())
        {
            m_activeMouseIndex = index;
        }
    }

    std::shared_ptr<IKeyboard> InputManager::GetActiveKeyboard() const
    {
        if (m_activeKeyboardIndex < m_keyboards.size())
        {
            return m_keyboards[m_activeKeyboardIndex];
        }

        return {};
    }

    std::shared_ptr<IMouse> InputManager::GetActiveMouse() const
    {
        if (m_activeMouseIndex < m_mice.size())
        {
            return m_mice[m_activeMouseIndex];
        }

        return {};
    }

    const std::vector<std::shared_ptr<IKeyboard>> &InputManager::GetKeyboards() const
    {
        return m_keyboards;
    }

    const std::vector<std::shared_ptr<IMouse>> &InputManager::GetMice() const
    {
        return m_mice;
    }

    const std::vector<Event> &InputManager::GetEvents() const
    {
        return m_events;
    }
}
