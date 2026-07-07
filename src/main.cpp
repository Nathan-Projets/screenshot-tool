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

    bool isStateScreenshot = false;
    bool startDragging = false;
    std::pair<int, int> startPosition{0, 0};

    int WIDTH = 800;
    int HEIGHT = 600;

    // SDL resources - only created when needed
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    SDL_Texture *texture = nullptr;
    std::vector<uint32_t> framebuffer;

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::println("SDL_Init failed: {}", std::string{SDL_GetError()});
        return EXIT_FAILURE;
    }

    auto createWindowResources = [&]()
    {
        if (window)
            return true; // Already created

        window = SDL_CreateWindow("Rasterizer", WIDTH, HEIGHT, 0);
        if (!window)
        {
            std::println("Failed to create window: {}", std::string{SDL_GetError()});
            return false;
        }

        renderer = SDL_CreateRenderer(window, nullptr);
        if (!renderer)
        {
            std::println("Failed to create renderer: {}", std::string{SDL_GetError()});
            SDL_DestroyWindow(window);
            window = nullptr;
            return false;
        }

        texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
        if (!texture)
        {
            std::println("Failed to create texture: {}", std::string{SDL_GetError()});
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            renderer = nullptr;
            window = nullptr;
            return false;
        }

        framebuffer.resize(WIDTH * HEIGHT);
        std::fill(framebuffer.begin(), framebuffer.end(), 0x00000000);

        return true;
    };

    auto destroyWindowResources = [&]()
    {
        if (texture)
        {
            SDL_DestroyTexture(texture);
            texture = nullptr;
        }
        if (renderer)
        {
            SDL_DestroyRenderer(renderer);
            renderer = nullptr;
        }
        if (window)
        {
            SDL_DestroyWindow(window);
            window = nullptr;
        }
        framebuffer.clear();
    };

    bool running = true;

    while (running)
    {
        manager.Update();

        // Only process window events if window exists
        if (window)
        {
            SDL_Event event;
            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_EVENT_QUIT)
                {
                    destroyWindowResources();
                }
            }
        }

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

                auto pixels = screen->screenshot(startPosition, {manager.GetActiveMouse()->GetX(), manager.GetActiveMouse()->GetY()});
                if (pixels && !pixels->empty())
                {
                    WIDTH = pixels->width;
                    HEIGHT = pixels->height;

                    if (window)
                    {
                        destroyWindowResources();
                    }

                    if (!createWindowResources())
                    {
                        std::println("Failed to create window resources");
                        running = false;
                        continue;
                    }

                    framebuffer.resize(WIDTH * HEIGHT);
                    std::fill(framebuffer.begin(), framebuffer.end(), 0x00000000);

                    SDL_DestroyTexture(texture);
                    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);

                    if (!texture)
                    {
                        std::println("Failed to recreate texture: {}", std::string{SDL_GetError()});
                        destroyWindowResources();
                        continue;
                    }

                    pixels->convertToRGBA(framebuffer);

                    std::println("Screenshot displayed. Close window to continue.");
                }
            }
            else if (manager.WasMouseButtonPressed(ng::MouseButton::Right))
            {
                startDragging = false;
                isStateScreenshot = false;
            }
        }

        if (window && texture)
        {
            SDL_UpdateTexture(texture, nullptr, framebuffer.data(), WIDTH * sizeof(uint32_t));

            SDL_RenderClear(renderer);
            SDL_RenderTexture(renderer, texture, nullptr, nullptr);
            SDL_RenderPresent(renderer);
        }

        if (manager.WasKeyPressed(ng::Key::Escape))
        {
            running = false;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    destroyWindowResources();

    SDL_Quit();
}
