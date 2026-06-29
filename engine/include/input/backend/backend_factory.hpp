#pragma once

#include <memory>

#include "input/backend/backend.hpp"

namespace ng
{
    class BackendFactory
    {
    public:
        virtual std::unique_ptr<IBackend> CreateInputBackend() = 0;
    };
}