#pragma once

#include <memory>

#include "input/device/keyboard.hpp"
#include "input/device/mouse.hpp"

namespace ng
{
    class IInputFactory
    {
    public:
        virtual ~IInputFactory() = default;

        virtual std::shared_ptr<IKeyboard> CreateKeyboard() = 0;
        virtual std::shared_ptr<IMouse> CreateMouse() = 0;

        static std::unique_ptr<IInputFactory> CreateFactory();
    };
}
