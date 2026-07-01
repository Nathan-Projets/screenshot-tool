#pragma once

#include <array>
#include <vector>

#include <X11/Xlib.h>

#include "input/common/types.hpp"
#include "input/device/mouse.hpp"

namespace ng
{
    class LinuxMouse : public IMouse
    {
    public:
        LinuxMouse();
        ~LinuxMouse() override;

        void Update() override;

        bool IsButtonDown(MouseButton button) const override;
        bool WasButtonPressed(MouseButton button) const override;
        bool WasButtonReleased(MouseButton button) const override;

        int GetX() const override;
        int GetY() const override;

        float GetWheelDelta() const override;

        std::vector<Event> ConsumeEvents() override;

    private:
        struct Position
        {
            int x = 0;
            int y = 0;
        };

        std::array<bool, 5> m_buttons{};
        std::array<bool, 5> m_previousButtons{};
        std::array<bool, 5> m_pressedButtons{};
        std::array<bool, 5> m_releasedButtons{};
        Position m_position{};
        Position m_previousPosition{};
        bool m_hasPreviousPosition = false;
        float m_wheelDelta = 0.0f;
        std::vector<Event> m_pendingEvents;
        Display *m_display = nullptr;
        Window m_rootWindow = None;
    };
}
