#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include <windows.h>

#include "input/common/types.hpp"
#include "input/device/keyboard.hpp"

namespace ng
{
    class WindowsKeyboard : public IKeyboard
    {
    public:
        WindowsKeyboard();

        void Update() override;

        bool IsKeyDown(Key key) const override;
        bool IsComboDown(std::initializer_list<Key> keys) const override;
        bool WasKeyPressed(Key key) const override;
        bool WasKeyReleased(Key key) const override;

        std::vector<Event> ConsumeEvents();

    private:
        bool IsPressed(short state) noexcept;
        static int ToVirtualKey(Key key) noexcept;

        std::array<bool, 256> m_keys{};
        std::array<bool, 256> m_previousKeys{};
        std::array<bool, 256> m_pressedKeys{};
        std::array<bool, 256> m_releasedKeys{};
        std::vector<Event> m_pendingEvents;
    };
}
