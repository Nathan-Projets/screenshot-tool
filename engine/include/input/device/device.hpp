#pragma once

#include <string>
#include <cstdint>

namespace ng
{
    class IDevice
    {
    public:
        virtual ~IDevice() = default;

        virtual uint32_t GetId() const = 0;

        virtual uint32_t GetType() const = 0;

        virtual std::string GetName() const = 0;

        virtual bool IsConnected() const = 0;

        virtual void Update() = 0;
    };
}