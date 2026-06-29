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
        explicit WindowsKeyboard(std::uint32_t id = 1u, std::string name = "Windows Keyboard");

        uint32_t GetId() const override;
        uint32_t GetType() const override;
        std::string GetName() const override;
        bool IsConnected() const override;

        void Update() override;

        bool IsKeyDown(Key key) const override;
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
        std::uint32_t m_id = 1u;
        std::string m_name = "Windows Keyboard";
    };
}
