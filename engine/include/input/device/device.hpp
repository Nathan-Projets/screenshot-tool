#pragma once

#include <vector>

#include "input/common/types.hpp"

namespace ng
{
    class IDevice
    {
    public:
        virtual ~IDevice() = default;

        virtual void Update() = 0;
        virtual std::vector<Event> ConsumeEvents() = 0;
    };
}