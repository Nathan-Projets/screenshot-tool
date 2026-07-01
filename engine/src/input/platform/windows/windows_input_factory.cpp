#include "input/platform/windows/windows_input_factory.hpp"

#include "input/platform/windows/windows_keyboard.hpp"
#include "input/platform/windows/windows_mouse.hpp"

namespace ng
{
    std::shared_ptr<IKeyboard> WindowsInputFactory::CreateKeyboard()
    {
        return std::make_shared<WindowsKeyboard>();
    }

    std::shared_ptr<IMouse> WindowsInputFactory::CreateMouse()
    {
        return std::make_shared<WindowsMouse>();
    }
}