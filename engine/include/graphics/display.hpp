#pragma once

#include <vector>
#include <cstdint>
#include <print>

#include <SDL3/SDL.h>

namespace ng
{
    class Display
    {
    public:
        Display(const std::string &title = "Default Title", int width = 600, int height = 600);
        ~Display();

        bool init();
        bool show();
        bool hide();
        bool draw();
        bool resize(int width, int height);
        void clear(int color = 0x00000000);

        std::vector<uint32_t> &pixels();

    private:
        std::vector<uint32_t> m_framebuffer;

        SDL_Window *m_window;
        SDL_Renderer *m_renderer;
        SDL_Texture *m_texture;

        std::string m_title;
        int m_width;
        int m_height;
        bool m_dirty;
    };
}