#pragma once

#include <memory>

#include "input/backend/backend_factory.hpp"

namespace ng
{
    class WindowsBackendFactory : public BackendFactory
    {
    public:
        std::unique_ptr<IBackend> CreateInputBackend() override;
    };
}