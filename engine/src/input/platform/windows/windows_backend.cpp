#include "input/platform/windows/windows_backend.hpp"

#include <algorithm>
#include <cstdint>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace ng
{
    WindowsBackend::WindowsBackend()
    {
        std::println("Created WindowsBackend");
    }

    WindowsBackend::~WindowsBackend()
    {
        std::println("Destroyed WindowsBackend");
    }

    void WindowsBackend::PollEvents(std::vector<Event> &out)
    {
        for (const auto &keyboard : m_keyboards)
        {
            if (keyboard)
            {
                keyboard->Update();
                const auto keyboardEvents = keyboard->ConsumeEvents();
                out.insert(out.end(), keyboardEvents.begin(), keyboardEvents.end());
            }
        }

        for (const auto &mouse : m_mice)
        {
            if (mouse)
            {
                mouse->Update();
                const auto mouseEvents = mouse->ConsumeEvents();
                out.insert(out.end(), mouseEvents.begin(), mouseEvents.end());
            }
        }
    }

    bool WindowsBackend::IsKeyDown(Key key) const
    {
        if (!m_keyboards.empty())
        {
            return m_keyboards.front()->IsKeyDown(key);
        }

        return false;
    }

    bool WindowsBackend::IsMouseButtonDown(MouseButton button) const
    {
        if (!m_mice.empty())
        {
            return m_mice.front()->IsButtonDown(button);
        }

        return false;
    }
}