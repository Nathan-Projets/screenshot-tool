#include <chrono>
#include <memory>
#include <thread>
#include <print>

#include <input/manager/input_manager.hpp>
#include <input/platform/windows/windows_backend.hpp>
#include <input/platform/windows/windows_backend_factory.hpp>
#include <input/platform/windows/windows_keyboard.hpp>
#include <input/platform/windows/windows_mouse.hpp>

int main(int argc, char const *argv[])
{
    std::println("Start Application");

    ng::WindowsBackendFactory windowsFactory;
    ng::InputManager manager{std::move(windowsFactory.CreateInputBackend())};

    manager.RegisterKeyboard(std::make_shared<ng::WindowsKeyboard>());
    manager.RegisterMouse(std::make_shared<ng::WindowsMouse>());

    manager.SetActiveKeyboard(0);
    manager.SetActiveMouse(0);

    for (;;)
    {
        manager.Update();

        if (manager.IsKeyDown(ng::Key::A))
        {
            std::println("A is held down");
        }

        if (manager.IsKeyDown(ng::Key::Escape))
        {
            std::println("Escape pressed - exiting demo");
            break;
        }

        if (manager.IsMouseButtonDown(ng::MouseButton::Left))
        {
            std::println("Left mouse button is down");
        }

        const auto &events = manager.GetEvents();
        for (const auto &event : events)
        {
            switch (event.type)
            {
            case ng::EventType::KeyPressed:
                std::println("Key pressed: {}", event.device);
                break;
            case ng::EventType::KeyReleased:
                std::println("Key released: {}", event.device);
                break;
            case ng::EventType::MouseButtonPressed:
                std::println("Mouse button pressed: {}", event.device);
                break;
            case ng::EventType::MouseButtonReleased:
                std::println("Mouse button released: {}", event.device);
                break;
            case ng::EventType::MouseMoved:
                std::println("Mouse moved");
                break;
            default:
                break;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    std::println("End Application");
}
