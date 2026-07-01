#include <cstdint>

#include <X11/keysym.h>

#include "input/platform/linux/linux_keyboard.hpp"

namespace ng
{
    LinuxKeyboard::LinuxKeyboard()
        : m_display(XOpenDisplay(nullptr))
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

        for (int value = static_cast<int>(Key::A); value <= static_cast<int>(Key::F12); ++value)
        {
            const Key key = static_cast<Key>(value);
            const int keyCode = ToKeyCode(key);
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
        const int keyCode = ToKeyCode(key);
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
        const int keyCode = ToKeyCode(key);
        return keyCode != 0 && m_pressedKeys[static_cast<std::size_t>(keyCode)];
    }

    bool LinuxKeyboard::WasKeyReleased(Key key) const
    {
        const int keyCode = ToKeyCode(key);
        return keyCode != 0 && m_releasedKeys[static_cast<std::size_t>(keyCode)];
    }

    std::vector<Event> LinuxKeyboard::ConsumeEvents()
    {
        std::vector<Event> events = std::move(m_pendingEvents);
        m_pendingEvents.clear();
        return events;
    }

    int LinuxKeyboard::ToKeyCode(Key key) noexcept
    {
        switch (key)
        {
        case Key::A:
            return XKeysymToKeycode(nullptr, XK_a);
        case Key::B:
            return XKeysymToKeycode(nullptr, XK_b);
        case Key::C:
            return XKeysymToKeycode(nullptr, XK_c);
        case Key::D:
            return XKeysymToKeycode(nullptr, XK_d);
        case Key::E:
            return XKeysymToKeycode(nullptr, XK_e);
        case Key::F:
            return XKeysymToKeycode(nullptr, XK_f);
        case Key::G:
            return XKeysymToKeycode(nullptr, XK_g);
        case Key::H:
            return XKeysymToKeycode(nullptr, XK_h);
        case Key::I:
            return XKeysymToKeycode(nullptr, XK_i);
        case Key::J:
            return XKeysymToKeycode(nullptr, XK_j);
        case Key::K:
            return XKeysymToKeycode(nullptr, XK_k);
        case Key::L:
            return XKeysymToKeycode(nullptr, XK_l);
        case Key::M:
            return XKeysymToKeycode(nullptr, XK_m);
        case Key::N:
            return XKeysymToKeycode(nullptr, XK_n);
        case Key::O:
            return XKeysymToKeycode(nullptr, XK_o);
        case Key::P:
            return XKeysymToKeycode(nullptr, XK_p);
        case Key::Q:
            return XKeysymToKeycode(nullptr, XK_q);
        case Key::R:
            return XKeysymToKeycode(nullptr, XK_r);
        case Key::S:
            return XKeysymToKeycode(nullptr, XK_s);
        case Key::T:
            return XKeysymToKeycode(nullptr, XK_t);
        case Key::U:
            return XKeysymToKeycode(nullptr, XK_u);
        case Key::V:
            return XKeysymToKeycode(nullptr, XK_v);
        case Key::W:
            return XKeysymToKeycode(nullptr, XK_w);
        case Key::X:
            return XKeysymToKeycode(nullptr, XK_x);
        case Key::Y:
            return XKeysymToKeycode(nullptr, XK_y);
        case Key::Z:
            return XKeysymToKeycode(nullptr, XK_z);
        case Key::Num0:
            return XKeysymToKeycode(nullptr, XK_0);
        case Key::Num1:
            return XKeysymToKeycode(nullptr, XK_1);
        case Key::Num2:
            return XKeysymToKeycode(nullptr, XK_2);
        case Key::Num3:
            return XKeysymToKeycode(nullptr, XK_3);
        case Key::Num4:
            return XKeysymToKeycode(nullptr, XK_4);
        case Key::Num5:
            return XKeysymToKeycode(nullptr, XK_5);
        case Key::Num6:
            return XKeysymToKeycode(nullptr, XK_6);
        case Key::Num7:
            return XKeysymToKeycode(nullptr, XK_7);
        case Key::Num8:
            return XKeysymToKeycode(nullptr, XK_8);
        case Key::Num9:
            return XKeysymToKeycode(nullptr, XK_9);
        case Key::Escape:
            return XKeysymToKeycode(nullptr, XK_Escape);
        case Key::Enter:
            return XKeysymToKeycode(nullptr, XK_Return);
        case Key::Space:
            return XKeysymToKeycode(nullptr, XK_space);
        case Key::Backspace:
            return XKeysymToKeycode(nullptr, XK_BackSpace);
        case Key::Tab:
            return XKeysymToKeycode(nullptr, XK_Tab);
        case Key::Left:
            return XKeysymToKeycode(nullptr, XK_Left);
        case Key::Right:
            return XKeysymToKeycode(nullptr, XK_Right);
        case Key::Up:
            return XKeysymToKeycode(nullptr, XK_Up);
        case Key::Down:
            return XKeysymToKeycode(nullptr, XK_Down);
        case Key::LeftShift:
            return XKeysymToKeycode(nullptr, XK_Shift_L);
        case Key::RightShift:
            return XKeysymToKeycode(nullptr, XK_Shift_R);
        case Key::LeftCtrl:
            return XKeysymToKeycode(nullptr, XK_Control_L);
        case Key::RightCtrl:
            return XKeysymToKeycode(nullptr, XK_Control_R);
        case Key::LeftAlt:
            return XKeysymToKeycode(nullptr, XK_Alt_L);
        case Key::RightAlt:
            return XKeysymToKeycode(nullptr, XK_Alt_R);
        case Key::F1:
            return XKeysymToKeycode(nullptr, XK_F1);
        case Key::F2:
            return XKeysymToKeycode(nullptr, XK_F2);
        case Key::F3:
            return XKeysymToKeycode(nullptr, XK_F3);
        case Key::F4:
            return XKeysymToKeycode(nullptr, XK_F4);
        case Key::F5:
            return XKeysymToKeycode(nullptr, XK_F5);
        case Key::F6:
            return XKeysymToKeycode(nullptr, XK_F6);
        case Key::F7:
            return XKeysymToKeycode(nullptr, XK_F7);
        case Key::F8:
            return XKeysymToKeycode(nullptr, XK_F8);
        case Key::F9:
            return XKeysymToKeycode(nullptr, XK_F9);
        case Key::F10:
            return XKeysymToKeycode(nullptr, XK_F10);
        case Key::F11:
            return XKeysymToKeycode(nullptr, XK_F11);
        case Key::F12:
            return XKeysymToKeycode(nullptr, XK_F12);
        default:
            return 0;
        }
    }

    bool LinuxKeyboard::IsPressed(int keyCode, const unsigned char *keymap) noexcept
    {
        return keymap != nullptr && (keymap[keyCode >> 3] & (1 << (keyCode & 7))) != 0;
    }
}
