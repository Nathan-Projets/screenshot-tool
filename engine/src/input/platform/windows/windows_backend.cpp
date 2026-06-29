#include "input/platform/windows/windows_backend.hpp"

#include <algorithm>
#include <cstdint>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace ng
{
    namespace
    {
        bool RegisterInputDevices()
        {
            RAWINPUTDEVICE devices[2]{};

            devices[0].usUsagePage = 0x01;
            devices[0].usUsage = 0x06;
            devices[0].dwFlags = RIDEV_DEVNOTIFY;
            devices[0].hwndTarget = nullptr;

            devices[1].usUsagePage = 0x01;
            devices[1].usUsage = 0x02;
            devices[1].dwFlags = RIDEV_DEVNOTIFY;
            devices[1].hwndTarget = nullptr;

            return RegisterRawInputDevices(devices, 2, sizeof(RAWINPUTDEVICE)) != FALSE;
        }

        std::string GetDeviceName(HANDLE handle)
        {
            UINT size = 0;
            if (GetRawInputDeviceInfoA(handle, RIDI_DEVICENAME, nullptr, &size) == 0u || size == 0u)
            {
                return {};
            }

            std::vector<char> buffer(size);
            const UINT result = GetRawInputDeviceInfoA(handle, RIDI_DEVICENAME, buffer.data(), &size);
            return result > 0u ? std::string(buffer.data()) : std::string{};
        }
    }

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

    void WindowsBackend::RefreshDevices(std::vector<std::shared_ptr<IKeyboard>> &keyboards,
                                        std::vector<std::shared_ptr<IMouse>> &mice)
    {
        m_keyboards.clear();
        m_mice.clear();

        RegisterInputDevices();

        UINT deviceCount = 0;
        const UINT listResult = GetRawInputDeviceList(nullptr, &deviceCount, sizeof(RAWINPUTDEVICELIST));
        if (listResult != 0u && deviceCount == 0u)
        {
            return;
        }

        std::vector<RAWINPUTDEVICELIST> devices(deviceCount);
        const UINT queriedCount = GetRawInputDeviceList(devices.data(), &deviceCount, sizeof(RAWINPUTDEVICELIST));
        if (queriedCount == static_cast<UINT>(-1))
        {
            return;
        }

        std::unordered_set<std::string> seenKeyboards;
        std::unordered_set<std::string> seenMice;

        for (const auto &device : devices)
        {
            if (device.dwType == RIM_TYPEKEYBOARD)
            {
                const std::string name = GetDeviceName(device.hDevice);
                if (name.empty())
                {
                    continue;
                }

                if (seenKeyboards.insert(name).second)
                {
                    auto keyboard = std::make_shared<WindowsKeyboard>(static_cast<std::uint32_t>(m_keyboards.size() + 1u), name);
                    m_keyboards.push_back(keyboard);
                    keyboards.push_back(keyboard);
                }
            }
            else if (device.dwType == RIM_TYPEMOUSE)
            {
                const std::string name = GetDeviceName(device.hDevice);
                if (name.empty())
                {
                    continue;
                }

                if (seenMice.insert(name).second)
                {
                    auto mouse = std::make_shared<WindowsMouse>(static_cast<std::uint32_t>(m_mice.size() + 1u), name);
                    m_mice.push_back(mouse);
                    mice.push_back(mouse);
                }
            }
        }

        if (m_keyboards.empty())
        {
            auto keyboard = std::make_shared<WindowsKeyboard>(1u, "System Keyboddddard");
            m_keyboards.push_back(keyboard);
            keyboards.push_back(keyboard);
        }

        if (m_mice.empty())
        {
            auto mouse = std::make_shared<WindowsMouse>(1u, "System Mousdddde");
            m_mice.push_back(mouse);
            mice.push_back(mouse);
        }
    }
}