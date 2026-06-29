#pragma once

#include <string>
#include <cstdint>

namespace ng
{
    class IDevice
    {
    public:
        virtual ~IDevice() = default;
        
        virtual void Update() = 0;
    };
}