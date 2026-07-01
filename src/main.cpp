#include <chrono>
#include <thread>
#include <print>
#include <memory>

#include <input/factory/input_factory.hpp>
#include <input/manager/input_manager.hpp>
#include <input/platform/windows/windows_input_factory.hpp>
#include <input/platform/windows/windows_keyboard.hpp>
#include <input/platform/windows/windows_mouse.hpp>

int main(int argc, char const *argv[])
{
    std::println("Start Application");

    std::unique_ptr<ng::IInputFactory> factory = std::make_unique<ng::WindowsInputFactory>();

    ng::InputManager manager;
    manager.RegisterKeyboard(factory->CreateKeyboard());
    manager.RegisterMouse(factory->CreateMouse());

    for (;;)
    {
        manager.Update();

        if (manager.WasKeyPressed(ng::Key::A))
        {
            std::println("A is pressed");
        }

        if (manager.WasKeyReleased(ng::Key::A))
        {
            std::println("A is released");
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

        if (manager.IsComboDown({ng::Key::A, ng::Key::LeftCtrl}))
        {
            std::println("CTRL + A clicked");
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    std::println("End Application");
}
