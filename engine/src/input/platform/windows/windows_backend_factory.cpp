#include "input/platform/windows/windows_backend_factory.hpp"

#include "input/platform/windows/windows_backend.hpp"

namespace ng
{
    std::unique_ptr<IBackend> WindowsBackendFactory::CreateInputBackend()
    {
        return std::make_unique<WindowsBackend>();
    }
}