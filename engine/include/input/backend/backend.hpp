#pragma once

#include <memory>
#include <vector>

#include "input/common/types.hpp"
#include "input/device/keyboard.hpp"
#include "input/device/mouse.hpp"

namespace ng
{
    class IBackend
    {
    public:
        virtual ~IBackend() = default;

        virtual void PollEvents(std::vector<Event> &out) = 0;
        virtual bool IsKeyDown(Key key) const = 0;
        virtual bool IsMouseButtonDown(MouseButton button) const = 0;
        virtual void RefreshDevices(std::vector<std::shared_ptr<IKeyboard>> &keyboards,
                                    std::vector<std::shared_ptr<IMouse>> &mice) = 0;
    };
}