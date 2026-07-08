#include <algorithm>
#include <chrono>
#include <thread>
#include <print>
#include <memory>
#include <utility>

#include <SDL3/SDL.h>

#include <factory/input_factory.hpp>
#include <input/manager/input_manager.hpp>

#include <graphics/platform/windows/windows_screen.hpp>
#include <graphics/display.hpp>

enum class Mode
{
    Idle,
    Screenshot,
    Test
};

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

    std::unique_ptr<ng::Screen> screen = std::make_unique<ng::WindowsScreen>();

    ng::Display display("Screenshot Tool", 800, 600);
    if (!display.init())
    {
        std::println("Failed to initialize display");
        return EXIT_FAILURE;
    }
    display.hide();

    Mode state = Mode::Idle;
    bool startDragging = false;
    std::pair<int, int> startPosition{0, 0};

    bool running = true;
    int currentColor = 0x00000000;

    while (running)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED)
            {
                display.hide();
            }
        }

        manager.Update();

        if (manager.WasKeyPressed(ng::Key::Escape))
        {
            running = false;
        }
        if (manager.WasKeyPressed(ng::Key::W))
        {
            display.show();
        }
        if (manager.WasKeyPressed(ng::Key::X))
        {
            display.hide();
        }
        if (manager.WasKeyPressed(ng::Key::D))
        {
            currentColor = currentColor == 0xFF0000FF ? 0x00000000 : 0xFF0000FF; // Red
        }

        bool isLeftCombo = manager.IsComboDown({ng::Key::Asterisk, ng::Key::LeftCtrl});
        bool isRightCombo = manager.IsComboDown({ng::Key::Asterisk, ng::Key::RightCtrl});

        if (state == Mode::Idle && (isLeftCombo || isRightCombo))
        {
            std::println("Screenshot mode activated");
            state = Mode::Screenshot;
        }

        if (state == Mode::Screenshot)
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
                state = Mode::Idle;

                auto pixels = screen->screenshot(startPosition, {manager.GetActiveMouse()->GetX(), manager.GetActiveMouse()->GetY()});
                if (pixels && !pixels->empty())
                {
                    display.show();
                    if (display.resize(pixels->width, pixels->height))
                    {
                        pixels->convertToRGBA(display.pixels());
                        std::println("Screenshot displayed. Close window to continue.");
                    }
                }
            }
            else if (manager.WasMouseButtonPressed(ng::MouseButton::Right))
            {
                startDragging = false;
                state = Mode::Idle;
            }
        }

        display.draw();

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    SDL_Quit();
}
