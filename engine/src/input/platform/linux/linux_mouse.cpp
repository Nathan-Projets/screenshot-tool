#include "input/platform/linux/linux_mouse.hpp"

namespace ng
{
    void LinuxMouse::Update()
    {
    }

    bool LinuxMouse::IsButtonDown(MouseButton) const
    {
        return false;
    }

    bool LinuxMouse::WasButtonPressed(MouseButton) const
    {
        return false;
    }

    bool LinuxMouse::WasButtonReleased(MouseButton) const
    {
        return false;
    }

    int LinuxMouse::GetX() const
    {
        return 0;
    }

    int LinuxMouse::GetY() const
    {
        return 0;
    }

    float LinuxMouse::GetWheelDelta() const
    {
        return 0.0f;
    }

    std::vector<Event> LinuxMouse::ConsumeEvents()
    {
        return {};
    }
}
