#pragma once

#include "input/common/types.hpp"
#include "input/device/mouse.hpp"

namespace ng
{
    class LinuxMouse : public IMouse
    {
    public:
        LinuxMouse() = default;

        void Update() override;

        bool IsButtonDown(MouseButton button) const override;
        bool WasButtonPressed(MouseButton button) const override;
        bool WasButtonReleased(MouseButton button) const override;

        int GetX() const override;
        int GetY() const override;

        float GetWheelDelta() const override;

        std::vector<Event> ConsumeEvents() override;
    };
}
