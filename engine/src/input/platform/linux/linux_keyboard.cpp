#include <cstdint>

#include <X11/keysym.h>

#include "input/platform/linux/linux_keyboard.hpp"

namespace ng
{
    LinuxKeyboard::LinuxKeyboard() : m_display(XOpenDisplay(nullptr))
    {
    }

    LinuxKeyboard::~LinuxKeyboard()
    {
        if (m_display != nullptr)
        {
            XCloseDisplay(m_display);
        }
    }

    void LinuxKeyboard::Update()
    {
        m_pendingEvents.clear();
        m_previousKeys = m_keys;

        unsigned char keymap[32] = {};
        if (m_display != nullptr)
        {
            XQueryKeymap(m_display, reinterpret_cast<char *>(keymap));
        }

        const int keyStart = static_cast<int>(Key::Unknown) + 1;
        const int keyEnd = static_cast<int>(Key::UnknownEnd);

        for (int value = keyStart; value < keyEnd; ++value)
        {
            const Key key = static_cast<Key>(value);
            const int keyCode = ToKeyCode(m_display, key);
            if (keyCode == 0)
            {
                continue;
            }

            const bool isDown = IsPressed(keyCode, keymap);
            if (isDown != m_previousKeys[static_cast<std::size_t>(keyCode)])
            {
                Event event{};
                event.type = isDown ? EventType::KeyPressed : EventType::KeyReleased;
                event.device = static_cast<std::uint32_t>(keyCode);
                m_pendingEvents.push_back(event);
            }

            m_pressedKeys[static_cast<std::size_t>(keyCode)] = isDown && isDown != m_previousKeys[static_cast<std::size_t>(keyCode)];
            m_releasedKeys[static_cast<std::size_t>(keyCode)] = !isDown && isDown != m_previousKeys[static_cast<std::size_t>(keyCode)];
            m_keys[static_cast<std::size_t>(keyCode)] = isDown;
        }
    }

    bool LinuxKeyboard::IsKeyDown(Key key) const
    {
        const int keyCode = ToKeyCode(m_display, key);
        return keyCode != 0 && m_keys[static_cast<std::size_t>(keyCode)];
    }

    bool LinuxKeyboard::IsComboDown(std::initializer_list<Key> keys) const
    {
        for (const Key key : keys)
        {
            if (!IsKeyDown(key))
            {
                return false;
            }
        }

        return true;
    }

    bool LinuxKeyboard::WasKeyPressed(Key key) const
    {
        const int keyCode = ToKeyCode(m_display, key);
        return keyCode != 0 && m_pressedKeys[static_cast<std::size_t>(keyCode)];
    }

    bool LinuxKeyboard::WasKeyReleased(Key key) const
    {
        const int keyCode = ToKeyCode(m_display, key);
        return keyCode != 0 && m_releasedKeys[static_cast<std::size_t>(keyCode)];
    }

    std::vector<Event> LinuxKeyboard::ConsumeEvents()
    {
        std::vector<Event> events = std::move(m_pendingEvents);
        m_pendingEvents.clear();
        return events;
    }

    int LinuxKeyboard::ToKeyCode(Display *display, Key key) noexcept
    {
        switch (key)
        {
        case Key::A:
            return XKeysymToKeycode(display, XK_a);
        case Key::B:
            return XKeysymToKeycode(display, XK_b);
        case Key::C:
            return XKeysymToKeycode(display, XK_c);
        case Key::D:
            return XKeysymToKeycode(display, XK_d);
        case Key::E:
            return XKeysymToKeycode(display, XK_e);
        case Key::F:
            return XKeysymToKeycode(display, XK_f);
        case Key::G:
            return XKeysymToKeycode(display, XK_g);
        case Key::H:
            return XKeysymToKeycode(display, XK_h);
        case Key::I:
            return XKeysymToKeycode(display, XK_i);
        case Key::J:
            return XKeysymToKeycode(display, XK_j);
        case Key::K:
            return XKeysymToKeycode(display, XK_k);
        case Key::L:
            return XKeysymToKeycode(display, XK_l);
        case Key::M:
            return XKeysymToKeycode(display, XK_m);
        case Key::N:
            return XKeysymToKeycode(display, XK_n);
        case Key::O:
            return XKeysymToKeycode(display, XK_o);
        case Key::P:
            return XKeysymToKeycode(display, XK_p);
        case Key::Q:
            return XKeysymToKeycode(display, XK_q);
        case Key::R:
            return XKeysymToKeycode(display, XK_r);
        case Key::S:
            return XKeysymToKeycode(display, XK_s);
        case Key::T:
            return XKeysymToKeycode(display, XK_t);
        case Key::U:
            return XKeysymToKeycode(display, XK_u);
        case Key::V:
            return XKeysymToKeycode(display, XK_v);
        case Key::W:
            return XKeysymToKeycode(display, XK_w);
        case Key::X:
            return XKeysymToKeycode(display, XK_x);
        case Key::Y:
            return XKeysymToKeycode(display, XK_y);
        case Key::Z:
            return XKeysymToKeycode(display, XK_z);
        case Key::Num0:
            return XKeysymToKeycode(display, XK_0);
        case Key::Num1:
            return XKeysymToKeycode(display, XK_1);
        case Key::Num2:
            return XKeysymToKeycode(display, XK_2);
        case Key::Num3:
            return XKeysymToKeycode(display, XK_3);
        case Key::Num4:
            return XKeysymToKeycode(display, XK_4);
        case Key::Num5:
            return XKeysymToKeycode(display, XK_5);
        case Key::Num6:
            return XKeysymToKeycode(display, XK_6);
        case Key::Num7:
            return XKeysymToKeycode(display, XK_7);
        case Key::Num8:
            return XKeysymToKeycode(display, XK_8);
        case Key::Num9:
            return XKeysymToKeycode(display, XK_9);
        case Key::Escape:
            return XKeysymToKeycode(display, XK_Escape);
        case Key::Enter:
            return XKeysymToKeycode(display, XK_Return);
        case Key::Space:
            return XKeysymToKeycode(display, XK_space);
        case Key::Backspace:
            return XKeysymToKeycode(display, XK_BackSpace);
        case Key::Tab:
            return XKeysymToKeycode(display, XK_Tab);
        case Key::Left:
            return XKeysymToKeycode(display, XK_Left);
        case Key::Right:
            return XKeysymToKeycode(display, XK_Right);
        case Key::Up:
            return XKeysymToKeycode(display, XK_Up);
        case Key::Down:
            return XKeysymToKeycode(display, XK_Down);
        case Key::LeftShift:
            return XKeysymToKeycode(display, XK_Shift_L);
        case Key::RightShift:
            return XKeysymToKeycode(display, XK_Shift_R);
        case Key::LeftCtrl:
            return XKeysymToKeycode(display, XK_Control_L);
        case Key::RightCtrl:
            return XKeysymToKeycode(display, XK_Control_R);
        case Key::LeftAlt:
            return XKeysymToKeycode(display, XK_Alt_L);
        case Key::RightAlt:
            return XKeysymToKeycode(display, XK_Alt_R);
        case Key::F1:
            return XKeysymToKeycode(display, XK_F1);
        case Key::F2:
            return XKeysymToKeycode(display, XK_F2);
        case Key::F3:
            return XKeysymToKeycode(display, XK_F3);
        case Key::F4:
            return XKeysymToKeycode(display, XK_F4);
        case Key::F5:
            return XKeysymToKeycode(display, XK_F5);
        case Key::F6:
            return XKeysymToKeycode(display, XK_F6);
        case Key::F7:
            return XKeysymToKeycode(display, XK_F7);
        case Key::F8:
            return XKeysymToKeycode(display, XK_F8);
        case Key::F9:
            return XKeysymToKeycode(display, XK_F9);
        case Key::F10:
            return XKeysymToKeycode(display, XK_F10);
        case Key::F11:
            return XKeysymToKeycode(display, XK_F11);
        case Key::F12:
            return XKeysymToKeycode(display, XK_F12);
        case Key::Asterisk:
            return XKeysymToKeycode(display, XK_asterisk);
        default:
            return 0;
        }
    }

    bool LinuxKeyboard::IsPressed(int keyCode, const unsigned char *keymap) noexcept
    {
        if (keymap == nullptr)
        {
            return false;
        }

        const int byteIndex = keyCode / 8;
        const int bitIndex = keyCode % 8;

        const unsigned char byte = keymap[byteIndex];
        const unsigned char mask = static_cast<unsigned char>(1u << bitIndex);

        return (byte & mask) != 0;
    }
}
