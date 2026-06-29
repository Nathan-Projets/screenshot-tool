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
        enum class BackendType
        {
            Unknown = 0,
            Windows,
            Linux
        };

        static std::unique_ptr<IBackend> Create(const BackendType &type)
        {
            if (type == BackendType::Windows)
            {
                return std::make_unique<WindowsBackend>();
            }
            if (type == BackendType::Linux)
            {
                return {};
            }
            return {};
        }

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