#pragma once

#include <memory>

#include "factory/input_factory.hpp"

namespace ng
{
    class LinuxInputFactory : public IInputFactory
    {
    public:
        std::shared_ptr<IKeyboard> CreateKeyboard() override;
        std::shared_ptr<IMouse> CreateMouse() override;
    };
}
