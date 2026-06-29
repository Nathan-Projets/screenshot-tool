#pragma once

#include "input/common/types.hpp"
#include "input/device/device.hpp"

namespace ng
{
    class IKeyboard : public IDevice
    {
    public:
        virtual bool IsKeyDown(Key key) const = 0;

        virtual bool WasKeyPressed(Key key) const = 0;

        virtual bool WasKeyReleased(Key key) const = 0;
    };
}