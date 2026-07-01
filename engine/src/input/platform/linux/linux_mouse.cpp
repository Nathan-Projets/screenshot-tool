#include <cstdint>

#include "input/platform/linux/linux_mouse.hpp"

namespace ng
{
    LinuxMouse::LinuxMouse()
        : m_display(XOpenDisplay(nullptr))
    {
        if (m_display != nullptr)
        {
            m_rootWindow = DefaultRootWindow(m_display);
        }
    }

    LinuxMouse::~LinuxMouse()
    {
        if (m_display != nullptr)
        {
            XCloseDisplay(m_display);
        }
    }

    void LinuxMouse::Update()
    {
        m_pendingEvents.clear();
        m_previousButtons = m_buttons;
        m_previousPosition = m_position;

        if (m_display != nullptr && m_rootWindow != None)
        {
            Window rootReturn{};
            Window childReturn{};
            int rootX = 0;
            int rootY = 0;
            int winX = 0;
            int winY = 0;
            unsigned int maskReturn = 0;

            const bool hasPointer = XQueryPointer(m_display, m_rootWindow, &rootReturn, &childReturn, &rootX, &rootY, &winX, &winY, &maskReturn);
            if (hasPointer)
            {
                m_position.x = rootX;
                m_position.y = rootY;
            }

            const std::array<unsigned int, 5> buttonMasks{Button1Mask, Button2Mask, Button3Mask, Button4Mask, Button5Mask};
            for (std::size_t index = 0; index < buttonMasks.size(); ++index)
            {
                const bool isDown = (maskReturn & buttonMasks[index]) != 0u;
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
        }

        if (!m_hasPreviousPosition || m_position.x != m_previousPosition.x || m_position.y != m_previousPosition.y)
        {
            Event event{};
            event.type = EventType::MouseMoved;
            event.device = 0u;
            m_pendingEvents.push_back(event);
        }

        m_hasPreviousPosition = true;
    }

    bool LinuxMouse::IsButtonDown(MouseButton button) const
    {
        return m_buttons[static_cast<std::size_t>(button)];
    }

    bool LinuxMouse::WasButtonPressed(MouseButton button) const
    {
        return m_pressedButtons[static_cast<std::size_t>(button)];
    }

    bool LinuxMouse::WasButtonReleased(MouseButton button) const
    {
        return m_releasedButtons[static_cast<std::size_t>(button)];
    }

    int LinuxMouse::GetX() const
    {
        return m_position.x;
    }

    int LinuxMouse::GetY() const
    {
        return m_position.y;
    }

    float LinuxMouse::GetWheelDelta() const
    {
        return m_wheelDelta;
    }

    std::vector<Event> LinuxMouse::ConsumeEvents()
    {
        std::vector<Event> events = std::move(m_pendingEvents);
        m_pendingEvents.clear();
        return events;
    }
}
