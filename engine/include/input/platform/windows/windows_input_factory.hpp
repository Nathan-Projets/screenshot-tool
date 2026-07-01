#pragma once

#include <memory>

#include "input/factory/input_factory.hpp"
#include "input/device/keyboard.hpp"
#include "input/device/mouse.hpp"

namespace ng
{
    class WindowsInputFactory : public IInputFactory
    {
    public:
        std::shared_ptr<IKeyboard> CreateKeyboard() override;
        std::shared_ptr<IMouse> CreateMouse() override;
    };
}