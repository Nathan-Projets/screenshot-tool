#include "input/platform/linux/linux_input_factory.hpp"

#include "input/platform/linux/linux_keyboard.hpp"
#include "input/platform/linux/linux_mouse.hpp"

namespace ng
{
    std::shared_ptr<IKeyboard> LinuxInputFactory::CreateKeyboard()
    {
        return std::make_shared<LinuxKeyboard>();
    }

    std::shared_ptr<IMouse> LinuxInputFactory::CreateMouse()
    {
        return std::make_shared<LinuxMouse>();
    }
}
