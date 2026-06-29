#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include <windows.h>

#include "input/common/types.hpp"
#include "input/device/mouse.hpp"

namespace ng
{
    class WindowsMouse : public IMouse
    {
    public:
        explicit WindowsMouse(std::uint32_t id = 2u, std::string name = "Windows Mouse");

        uint32_t GetId() const override;
        uint32_t GetType() const override;
        std::string GetName() const override;
        bool IsConnected() const override;

        void Update() override;

        bool IsButtonDown(MouseButton button) const override;
        bool WasButtonPressed(MouseButton button) const override;
        bool WasButtonReleased(MouseButton button) const override;
        int GetX() const override;
        int GetY() const override;
        float GetWheelDelta() const override;

        std::vector<Event> ConsumeEvents();

    private:
        bool IsPressed(short state) noexcept;
        static int ToVirtualMouseButton(MouseButton button) noexcept;

        std::array<bool, 5> m_buttons{};
        std::array<bool, 5> m_previousButtons{};
        std::array<bool, 5> m_pressedButtons{};
        std::array<bool, 5> m_releasedButtons{};
        POINT m_position{};
        POINT m_previousPosition{};
        bool m_hasPreviousPosition = false;
        float m_wheelDelta = 0.0f;
        std::vector<Event> m_pendingEvents;
        std::uint32_t m_id = 2u;
        std::string m_name = "Windows Mouse";
    };
}
