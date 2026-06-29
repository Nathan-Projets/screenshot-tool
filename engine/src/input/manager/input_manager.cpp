#include "input/manager/input_manager.hpp"

namespace ng
{
    InputManager::InputManager(std::unique_ptr<IBackend> backend) : m_backend(std::move(backend))
    {
        RefreshDevices();
    }

    void InputManager::RefreshDevices()
    {
        if (!m_backend)
        {
            return;
        }

        m_keyboards.clear();
        m_mice.clear();
        m_backend->RefreshDevices(m_keyboards, m_mice);

        if (m_activeKeyboardIndex >= m_keyboards.size())
        {
            m_activeKeyboardIndex = m_keyboards.empty() ? 0 : 0;
        }

        if (m_activeMouseIndex >= m_mice.size())
        {
            m_activeMouseIndex = m_mice.empty() ? 0 : 0;
        }
    }

    void InputManager::Update()
    {
        m_events.clear();

        RefreshDevices();

        if (m_backend)
        {
            m_backend->PollEvents(m_events);
        }

        for (const auto &keyboard : m_keyboards)
        {
            if (keyboard)
            {
                keyboard->Update();
            }
        }

        for (const auto &mouse : m_mice)
        {
            if (mouse)
            {
                mouse->Update();
            }
        }
    }

    bool InputManager::IsKeyDown(Key key) const
    {
        if (const auto keyboard = GetActiveKeyboard())
        {
            return keyboard->IsKeyDown(key);
        }

        return m_backend ? m_backend->IsKeyDown(key) : false;
    }

    bool InputManager::IsMouseButtonDown(MouseButton button) const
    {
        if (const auto mouse = GetActiveMouse())
        {
            return mouse->IsButtonDown(button);
        }

        return m_backend ? m_backend->IsMouseButtonDown(button) : false;
    }

    void InputManager::RegisterKeyboard(std::shared_ptr<IKeyboard> keyboard)
    {
        if (keyboard)
        {
            m_keyboards.push_back(std::move(keyboard));
        }
    }

    void InputManager::RegisterMouse(std::shared_ptr<IMouse> mouse)
    {
        if (mouse)
        {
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
