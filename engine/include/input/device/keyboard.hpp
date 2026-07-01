#pragma once

#include <initializer_list>

#include "input/common/types.hpp"
#include "input/device/device.hpp"

namespace ng
{
    class IKeyboard : public IDevice
    {
    public:
        virtual bool IsKeyDown(Key key) const = 0;
        virtual bool IsComboDown(std::initializer_list<Key> keys) const = 0;
        virtual bool WasKeyPressed(Key key) const = 0;
        virtual bool WasKeyReleased(Key key) const = 0;
    };
}