#include <chrono>
#include <thread>
#include <print>

#include <input/manager/input_manager.hpp>
#include <input/platform/windows/windows_keyboard.hpp>
#include <input/platform/windows/windows_mouse.hpp>

int main(int argc, char const *argv[])
{
    std::println("Start Application");

    ng::InputManager manager{};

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

        if (manager.IsComboDown({ng::Key::A, ng::Key::LeftCtrl}))
        {
            std::println("CTRL + A clicked");
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    std::println("End Application");
}
