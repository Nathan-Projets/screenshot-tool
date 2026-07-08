#include "graphics/display.hpp"

namespace ng
{
    Display::Display(const std::string &title, int width, int height) : m_framebuffer(width * height), m_window(nullptr), m_renderer(nullptr), m_texture(nullptr), m_title(title), m_width(width), m_height(height), m_dirty(false)
    {
    }

    Display::~Display()
    {
        if (m_window)
        {
            SDL_DestroyWindow(m_window);
        }
        if (m_renderer)
        {
            SDL_DestroyRenderer(m_renderer);
        }
        if (m_texture)
        {
            SDL_DestroyTexture(m_texture);
        }
    }

    bool Display::init()
    {
        if (!SDL_Init(SDL_INIT_VIDEO))
        {
            std::println("SDL_Init failed: {}", std::string{SDL_GetError()});
            return false;
        }

        m_window = SDL_CreateWindow(m_title.c_str(), m_width, m_height, 0);
        if (!m_window)
        {
            std::println("Failed to create m_window: {}", std::string{SDL_GetError()});
            return false;
        }

        m_renderer = SDL_CreateRenderer(m_window, nullptr);
        if (!m_renderer)
        {
            std::println("Failed to create m_renderer: {}", std::string{SDL_GetError()});
            SDL_DestroyWindow(m_window);
            m_window = nullptr;
            return false;
        }

        m_texture = SDL_CreateTexture(m_renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, m_width, m_height);
        if (!m_texture)
        {
            std::println("Failed to create m_texture: {}", std::string{SDL_GetError()});
            SDL_DestroyRenderer(m_renderer);
            SDL_DestroyWindow(m_window);
            m_renderer = nullptr;
            m_window = nullptr;
            return false;
        }

        return true;
    }

    bool Display::show()
    {
        if (!SDL_ShowWindow(m_window))
        {
            std::println("Failed to show m_window: {}", std::string{SDL_GetError()});
            return false;
        }
        return true;
    }

    bool Display::hide()
    {
        if (!SDL_HideWindow(m_window))
        {
            std::println("Failed to hide m_window: {}", std::string{SDL_GetError()});
            return false;
        }
        return true;
    }

    bool Display::draw()
    {
        if (!SDL_UpdateTexture(m_texture, nullptr, m_framebuffer.data(), m_width * sizeof(uint32_t)))
        {
            std::println("Failed to update texture: {}", std::string{SDL_GetError()});
            return false;
        }

        if (!SDL_RenderClear(m_renderer))
        {
            std::println("Failed to clear renderer: {}", std::string{SDL_GetError()});
            return false;
        }

        if (!SDL_RenderTexture(m_renderer, m_texture, nullptr, nullptr))
        {
            std::println("Failed to render texture: {}", std::string{SDL_GetError()});
            return false;
        }

        if (!SDL_RenderPresent(m_renderer))
        {
            std::println("Failed to present renderer: {}", std::string{SDL_GetError()});
            return false;
        }

        return true;
    }

    bool Display::resize(int width, int height)
    {
        if (width <= 0 || height <= 0)
        {
            std::println("Invalid display size: {}x{}", width, height);
            return false;
        }

        if (!m_window || !m_renderer)
        {
            std::println("Display is not initialized");
            return false;
        }

        if (!SDL_SetWindowSize(m_window, width, height))
        {
            std::println("Failed to resize m_window: {}", std::string{SDL_GetError()});
            return false;
        }

        if (m_texture)
        {
            SDL_DestroyTexture(m_texture);
            m_texture = nullptr;
        }

        m_width = width;
        m_height = height;
        m_framebuffer.resize(static_cast<std::size_t>(width) * static_cast<std::size_t>(height), 0);

        m_texture = SDL_CreateTexture(m_renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, m_width, m_height);
        if (!m_texture)
        {
            std::println("Failed to create m_texture after resize: {}", std::string{SDL_GetError()});
            return false;
        }

        return true;
    }

    void Display::clear(int color)
    {
        std::fill(m_framebuffer.begin(), m_framebuffer.end(), color);
    }

    std::vector<uint32_t> &Display::pixels()
    {
        return m_framebuffer;
    }
}