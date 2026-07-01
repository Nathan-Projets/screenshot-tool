#include "input/factory/input_factory.hpp"

#if defined(_WIN32)
#include "input/platform/windows/windows_input_factory.hpp"
#elif defined(__linux__)
#include "input/platform/linux/linux_input_factory.hpp"
#endif

namespace ng
{
    std::unique_ptr<IInputFactory> IInputFactory::CreateFactory()
    {
#if defined(_WIN32)
        return std::make_unique<WindowsInputFactory>();
#elif defined(__linux__)
        return std::make_unique<LinuxInputFactory>();
#else
        return nullptr;
#endif
    }
}
