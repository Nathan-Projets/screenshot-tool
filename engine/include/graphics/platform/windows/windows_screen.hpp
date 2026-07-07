#pragma once

#include <memory>
#include <print>
#include <utility>
#include <vector>

#ifndef NOMINMAX // thanks copilot, would never have thought that windows inject min and max macros into the global namespace, which breaks std::min and std::max
#define NOMINMAX
#endif

#include <windows.h>

#include "graphics/screen.hpp"

namespace ng
{
    class WindowsScreen : public Screen
    {
    public:
        bool captureStream(Screen::PixelBuffer& pixels, std::pair<int, int> minCoords, std::pair<int, int> maxCoords) override;
        std::unique_ptr<Screen::PixelBuffer> screenshot(std::pair<int, int> minCoords, std::pair<int, int> maxCoords) override;
    };
}