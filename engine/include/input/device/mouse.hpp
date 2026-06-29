#pragma once

#include "input/common/types.hpp"
#include "input/device/device.hpp"

namespace ng
{
    class IMouse : public IDevice
    {
    public:
        virtual bool IsButtonDown(MouseButton button) const = 0;

        virtual bool WasButtonPressed(MouseButton button) const = 0;

        virtual bool WasButtonReleased(MouseButton button) const = 0;

        virtual int GetX() const = 0;

        virtual int GetY() const = 0;

        virtual float GetWheelDelta() const = 0;
    };
}