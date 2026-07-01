#pragma once

#include <initializer_list>
#include <vector>

#include "input/common/types.hpp"
#include "input/device/keyboard.hpp"

namespace ng
{
    class LinuxKeyboard : public IKeyboard
    {
    public:
        LinuxKeyboard() = default;

        void Update() override;

        bool IsKeyDown(Key key) const override;
        bool IsComboDown(std::initializer_list<Key> keys) const override;
        bool WasKeyPressed(Key key) const override;
        bool WasKeyReleased(Key key) const override;

        std::vector<Event> ConsumeEvents() override;
    };
}
