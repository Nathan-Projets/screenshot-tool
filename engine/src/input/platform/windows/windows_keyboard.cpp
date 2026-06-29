#include "input/platform/windows/windows_keyboard.hpp"

#include <utility>

namespace ng
{
    bool WindowsKeyboard::IsPressed(short state) noexcept
    {
        return (state & 0x8000) != 0;
    }

    WindowsKeyboard::WindowsKeyboard(std::uint32_t id, std::string name) : m_id(id), m_name(std::move(name))
    {
    }

    uint32_t WindowsKeyboard::GetId() const
    {
        return m_id;
    }

    uint32_t WindowsKeyboard::GetType() const
    {
        return 1u;
    }

    std::string WindowsKeyboard::GetName() const
    {
        return m_name;
    }

    bool WindowsKeyboard::IsConnected() const
    {
        return true;
    }

    void WindowsKeyboard::Update()
    {
        m_pendingEvents.clear();
        m_previousKeys = m_keys;

        for (std::size_t index = 0; index < m_keys.size(); ++index)
        {
            const short state = GetAsyncKeyState(static_cast<int>(index));
            const bool isDown = IsPressed(state);

            if (isDown != m_previousKeys[index])
            {
                Event event{};
                event.type = isDown ? EventType::KeyPressed : EventType::KeyReleased;
                event.device = static_cast<std::uint32_t>(index);
                m_pendingEvents.push_back(event);
            }

            m_pressedKeys[index] = isDown && isDown != m_previousKeys[index];
            m_releasedKeys[index] = !isDown && isDown != m_previousKeys[index];
            m_keys[index] = isDown;
        }
    }

    bool WindowsKeyboard::IsKeyDown(Key key) const
    {
        const int virtualKey = ToVirtualKey(key);
        return virtualKey != 0 && m_keys[static_cast<std::size_t>(virtualKey)];
    }

    bool WindowsKeyboard::WasKeyPressed(Key key) const
    {
        const int virtualKey = ToVirtualKey(key);
        return virtualKey != 0 && m_pressedKeys[static_cast<std::size_t>(virtualKey)];
    }

    bool WindowsKeyboard::WasKeyReleased(Key key) const
    {
        const int virtualKey = ToVirtualKey(key);
        return virtualKey != 0 && m_releasedKeys[static_cast<std::size_t>(virtualKey)];
    }

    std::vector<Event> WindowsKeyboard::ConsumeEvents()
    {
        std::vector<Event> events = std::move(m_pendingEvents);
        m_pendingEvents.clear();
        return events;
    }

    int WindowsKeyboard::ToVirtualKey(Key key) noexcept
    {
        switch (key)
        {
        case Key::A:
            return 'A';
        case Key::B:
            return 'B';
        case Key::C:
            return 'C';
        case Key::D:
            return 'D';
        case Key::E:
            return 'E';
        case Key::F:
            return 'F';
        case Key::G:
            return 'G';
        case Key::H:
            return 'H';
        case Key::I:
            return 'I';
        case Key::J:
            return 'J';
        case Key::K:
            return 'K';
        case Key::L:
            return 'L';
        case Key::M:
            return 'M';
        case Key::N:
            return 'N';
        case Key::O:
            return 'O';
        case Key::P:
            return 'P';
        case Key::Q:
            return 'Q';
        case Key::R:
            return 'R';
        case Key::S:
            return 'S';
        case Key::T:
            return 'T';
        case Key::U:
            return 'U';
        case Key::V:
            return 'V';
        case Key::W:
            return 'W';
        case Key::X:
            return 'X';
        case Key::Y:
            return 'Y';
        case Key::Z:
            return 'Z';
        case Key::Num0:
            return '0';
        case Key::Num1:
            return '1';
        case Key::Num2:
            return '2';
        case Key::Num3:
            return '3';
        case Key::Num4:
            return '4';
        case Key::Num5:
            return '5';
        case Key::Num6:
            return '6';
        case Key::Num7:
            return '7';
        case Key::Num8:
            return '8';
        case Key::Num9:
            return '9';
        case Key::Escape:
            return VK_ESCAPE;
        case Key::Enter:
            return VK_RETURN;
        case Key::Space:
            return VK_SPACE;
        case Key::Backspace:
            return VK_BACK;
        case Key::Tab:
            return VK_TAB;
        case Key::Left:
            return VK_LEFT;
        case Key::Right:
            return VK_RIGHT;
        case Key::Up:
            return VK_UP;
        case Key::Down:
            return VK_DOWN;
        case Key::LeftShift:
            return VK_LSHIFT;
        case Key::RightShift:
            return VK_RSHIFT;
        case Key::LeftCtrl:
            return VK_LCONTROL;
        case Key::RightCtrl:
            return VK_RCONTROL;
        case Key::LeftAlt:
            return VK_LMENU;
        case Key::RightAlt:
            return VK_RMENU;
        case Key::F1:
            return VK_F1;
        case Key::F2:
            return VK_F2;
        case Key::F3:
            return VK_F3;
        case Key::F4:
            return VK_F4;
        case Key::F5:
            return VK_F5;
        case Key::F6:
            return VK_F6;
        case Key::F7:
            return VK_F7;
        case Key::F8:
            return VK_F8;
        case Key::F9:
            return VK_F9;
        case Key::F10:
            return VK_F10;
        case Key::F11:
            return VK_F11;
        case Key::F12:
            return VK_F12;
        default:
            return 0;
        }
    }
}
