#include <chrono>
#include <thread>
#include <print>
#include <memory>

#include <input/factory/input_factory.hpp>
#include <input/manager/input_manager.hpp>

int main(int argc, char const *argv[])
{
    std::unique_ptr<ng::IInputFactory> factory = ng::IInputFactory::CreateFactory();
    if (!factory)
    {
        std::println("No input factory available for this platform");
        return EXIT_FAILURE;
    }

    ng::InputManager manager;
    manager.RegisterKeyboard(factory->CreateKeyboard());
    manager.RegisterMouse(factory->CreateMouse());

    bool isStateScreenshot = false;

    bool startDragging = false;
    std::pair<int, int> startPosition{0, 0};

    while (true)
    {
        manager.Update();

        bool isLeftCombo = manager.IsComboDown({ng::Key::Asterisk, ng::Key::LeftCtrl});
        bool isRightCombo = manager.IsComboDown({ng::Key::Asterisk, ng::Key::RightCtrl});

        if (!isStateScreenshot && (isLeftCombo || isRightCombo))
        {
            std::println("Screenshot mode activated");
            isStateScreenshot = true;
        }

        if (isStateScreenshot)
        {
            if (manager.WasMouseButtonPressed(ng::MouseButton::Left))
            {
                startDragging = true;
                startPosition.first = manager.GetActiveMouse()->GetX();
                startPosition.second = manager.GetActiveMouse()->GetY();
            }
            else if (manager.WasMouseButtonReleased(ng::MouseButton::Left) && startDragging)
            {
                startDragging = false;
                isStateScreenshot = false;

                std::pair<int, int> minPosition{std::min(startPosition.first, manager.GetActiveMouse()->GetX()),
                                                std::min(startPosition.second, manager.GetActiveMouse()->GetY())};
                std::pair<int, int> maxPosition{std::max(startPosition.first, manager.GetActiveMouse()->GetX()),
                                                std::max(startPosition.second, manager.GetActiveMouse()->GetY())};

                // TODO: Implement screenshot functionality here

                std::println("Screenshot taken from ({}, {}) to ({}, {})", minPosition.first, minPosition.second, maxPosition.first, maxPosition.second);
            }
            else if (manager.WasMouseButtonPressed(ng::MouseButton::Right))
            {
                startDragging = false;
                isStateScreenshot = false;
            }
        }

        if (manager.WasKeyPressed(ng::Key::Escape))
        {
            break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}
