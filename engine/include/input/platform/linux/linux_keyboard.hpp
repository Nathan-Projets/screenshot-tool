#pragma once

#include <array>
#include <initializer_list>
#include <vector>

#include <X11/Xlib.h>

#include "input/common/types.hpp"
#include "input/device/keyboard.hpp"

namespace ng
{
    class LinuxKeyboard : public IKeyboard
    {
    public:
        LinuxKeyboard();
        ~LinuxKeyboard() override;

        void Update() override;

        bool IsKeyDown(Key key) const override;
        bool IsComboDown(std::initializer_list<Key> keys) const override;
        bool WasKeyPressed(Key key) const override;
        bool WasKeyReleased(Key key) const override;

        std::vector<Event> ConsumeEvents() override;

    private:
        static int ToKeyCode(Display* display, Key key) noexcept;
        static bool IsPressed(int keyCode, const unsigned char *keymap) noexcept;

        std::array<bool, 256> m_keys{};
        std::array<bool, 256> m_previousKeys{};
        std::array<bool, 256> m_pressedKeys{};
        std::array<bool, 256> m_releasedKeys{};
        std::vector<Event> m_pendingEvents;
        Display *m_display = nullptr;
    };
}
