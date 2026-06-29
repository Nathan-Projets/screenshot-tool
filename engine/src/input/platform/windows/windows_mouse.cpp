#include "input/platform/windows/windows_mouse.hpp"

#include <utility>

namespace ng
{
    bool WindowsMouse::IsPressed(short state) noexcept
    {
        return (state & 0x8000) != 0;
    }

    WindowsMouse::WindowsMouse(std::uint32_t id, std::string name) : m_id(id), m_name(std::move(name))
    {
    }

    uint32_t WindowsMouse::GetId() const
    {
        return m_id;
    }

    uint32_t WindowsMouse::GetType() const
    {
        return 2u;
    }

    std::string WindowsMouse::GetName() const
    {
        return m_name;
    }

    bool WindowsMouse::IsConnected() const
    {
        return true;
    }

    void WindowsMouse::Update()
    {
        m_pendingEvents.clear();
        m_previousButtons = m_buttons;
        m_previousPosition = m_position;

        const std::array<int, 5> mouseVirtualKeys{VK_LBUTTON, VK_RBUTTON, VK_MBUTTON, VK_XBUTTON1, VK_XBUTTON2};
        for (std::size_t index = 0; index < mouseVirtualKeys.size(); ++index)
        {
            const short state = GetAsyncKeyState(mouseVirtualKeys[index]);
            const bool isDown = IsPressed(state);

            if (isDown != m_previousButtons[index])
            {
                Event event{};
                event.type = isDown ? EventType::MouseButtonPressed : EventType::MouseButtonReleased;
                event.device = static_cast<std::uint32_t>(index);
                m_pendingEvents.push_back(event);
            }

            m_pressedButtons[index] = isDown && isDown != m_previousButtons[index];
            m_releasedButtons[index] = !isDown && isDown != m_previousButtons[index];
            m_buttons[index] = isDown;
        }

        POINT currentPosition{};
        GetCursorPos(&currentPosition);
        m_position = currentPosition;

        if (!m_hasPreviousPosition ||
            m_position.x != m_previousPosition.x ||
            m_position.y != m_previousPosition.y)
        {
            Event event{};
            event.type = EventType::MouseMoved;
            event.device = 0u;
            m_pendingEvents.push_back(event);
        }

        m_hasPreviousPosition = true;
    }

    bool WindowsMouse::IsButtonDown(MouseButton button) const
    {
        const int virtualButton = ToVirtualMouseButton(button);
        return virtualButton != 0 && m_buttons[static_cast<std::size_t>(button)];
    }

    bool WindowsMouse::WasButtonPressed(MouseButton button) const
    {
        const int virtualButton = ToVirtualMouseButton(button);
        return virtualButton != 0 && m_pressedButtons[static_cast<std::size_t>(button)];
    }

    bool WindowsMouse::WasButtonReleased(MouseButton button) const
    {
        const int virtualButton = ToVirtualMouseButton(button);
        return virtualButton != 0 && m_releasedButtons[static_cast<std::size_t>(button)];
    }

    int WindowsMouse::GetX() const
    {
        return m_position.x;
    }

    int WindowsMouse::GetY() const
    {
        return m_position.y;
    }

    float WindowsMouse::GetWheelDelta() const
    {
        return m_wheelDelta;
    }

    std::vector<Event> WindowsMouse::ConsumeEvents()
    {
        std::vector<Event> events = std::move(m_pendingEvents);
        m_pendingEvents.clear();
        return events;
    }

    int WindowsMouse::ToVirtualMouseButton(MouseButton button) noexcept
    {
        switch (button)
        {
        case MouseButton::Left:
            return VK_LBUTTON;
        case MouseButton::Right:
            return VK_RBUTTON;
        case MouseButton::Middle:
            return VK_MBUTTON;
        case MouseButton::X1:
            return VK_XBUTTON1;
        case MouseButton::X2:
            return VK_XBUTTON2;
        default:
            return 0;
        }
    }
}
