#pragma once

#include <memory>

#include "input/backend/backend.hpp"

#if defined(_WIN32)
#include "input/platform/windows/windows_backend.hpp"
#endif

namespace ng
{
    class BackendFactory
    {
    public:
        virtual ~BackendFactory() = default;

        virtual std::unique_ptr<IBackend> CreateInputBackend() = 0;

        static std::unique_ptr<IBackend> Create()
        {
#ifdef _WIN32
            return std::make_unique<WindowsBackend>();
#elif defined(__linux__)
            return {};
#else
            return {};
#endif
        }
    };
}