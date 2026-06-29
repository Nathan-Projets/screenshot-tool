#pragma once

#include <memory>
#include <vector>
#include <print>

#include "input/common/types.hpp"
#include "input/backend/backend.hpp"
#include "input/platform/windows/windows_keyboard.hpp"
#include "input/platform/windows/windows_mouse.hpp"

namespace ng
{
    class WindowsBackend : public IBackend
    {
    public:
        WindowsBackend();
        ~WindowsBackend() override;

        void PollEvents(std::vector<Event> &out) override;
        bool IsKeyDown(Key key) const override;
        bool IsMouseButtonDown(MouseButton button) const override;
        void RefreshDevices(std::vector<std::shared_ptr<IKeyboard>> &keyboards,
                            std::vector<std::shared_ptr<IMouse>> &mice) override;

    private:
        std::vector<std::shared_ptr<WindowsKeyboard>> m_keyboards;
        std::vector<std::shared_ptr<WindowsMouse>> m_mice;
    };
}