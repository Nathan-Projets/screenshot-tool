#include "input/platform/linux/linux_keyboard.hpp"

namespace ng
{
    void LinuxKeyboard::Update()
    {
    }

    bool LinuxKeyboard::IsKeyDown(Key) const
    {
        return false;
    }

    bool LinuxKeyboard::IsComboDown(std::initializer_list<Key>) const
    {
        return false;
    }

    bool LinuxKeyboard::WasKeyPressed(Key) const
    {
        return false;
    }

    bool LinuxKeyboard::WasKeyReleased(Key) const
    {
        return false;
    }

    std::vector<Event> LinuxKeyboard::ConsumeEvents()
    {
        return {};
    }
}
