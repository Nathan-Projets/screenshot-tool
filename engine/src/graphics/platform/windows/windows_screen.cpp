#include "graphics/platform/windows/windows_screen.hpp"

#include <algorithm>
#include <cstdint>
#include <cstring>

namespace ng
{
    bool WindowsScreen::captureStream(Screen::PixelBuffer &pixels, std::pair<int, int> minCoords, std::pair<int, int> maxCoords)
    {
        const HDC screenDC = GetDC(nullptr);
        if (screenDC == nullptr)
        {
            return false;
        }

        const int screenWidth = GetSystemMetrics(SM_CXSCREEN);
        const int screenHeight = GetSystemMetrics(SM_CYSCREEN);

        const int x0 = std::clamp(std::min(minCoords.first, maxCoords.first), 0, screenWidth - 1);
        const int y0 = std::clamp(std::min(minCoords.second, maxCoords.second), 0, screenHeight - 1);
        const int x1 = std::clamp(std::max(minCoords.first, maxCoords.first), 0, screenWidth - 1);
        const int y1 = std::clamp(std::max(minCoords.second, maxCoords.second), 0, screenHeight - 1);

        const int regionWidth = std::max(1, x1 - x0 + 1);
        const int regionHeight = std::max(1, y1 - y0 + 1);

        const HDC memoryDC = CreateCompatibleDC(screenDC);
        if (memoryDC == nullptr)
        {
            ReleaseDC(nullptr, screenDC);
            return false;
        }

        const HBITMAP bitmap = CreateCompatibleBitmap(screenDC, regionWidth, regionHeight);
        if (bitmap == nullptr)
        {
            DeleteDC(memoryDC);
            ReleaseDC(nullptr, screenDC);
            return false;
        }

        const HGDIOBJ oldBitmap = SelectObject(memoryDC, bitmap);

        if (!BitBlt(memoryDC, 0, 0, regionWidth, regionHeight, screenDC, x0, y0, SRCCOPY | CAPTUREBLT))
        {
            SelectObject(memoryDC, oldBitmap);
            DeleteObject(bitmap);
            DeleteDC(memoryDC);
            ReleaseDC(nullptr, screenDC);
            return false;
        }

        // Setup bitmap info for direct region extraction
        BITMAPINFO bitmapInfo = {};
        bitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bitmapInfo.bmiHeader.biWidth = regionWidth;
        bitmapInfo.bmiHeader.biHeight = -regionHeight; // Negative for top-down
        bitmapInfo.bmiHeader.biPlanes = 1;
        bitmapInfo.bmiHeader.biBitCount = 32;
        bitmapInfo.bmiHeader.biCompression = BI_RGB;

        const std::size_t bytesNeeded = static_cast<std::size_t>(regionWidth) * regionHeight * 4;
        pixels.width = regionWidth;
        pixels.height = regionHeight;
        pixels.stride = regionWidth * 4;
        pixels.format = ColorFormat::BGRA;
        pixels.data.resize(bytesNeeded);

        if (GetDIBits(memoryDC, bitmap, 0, regionHeight, pixels.data.data(), &bitmapInfo, DIB_RGB_COLORS) == 0)
        {
            SelectObject(memoryDC, oldBitmap);
            DeleteObject(bitmap);
            DeleteDC(memoryDC);
            ReleaseDC(nullptr, screenDC);
            return false;
        }

        SelectObject(memoryDC, oldBitmap);
        DeleteObject(bitmap);
        DeleteDC(memoryDC);
        ReleaseDC(nullptr, screenDC);

        return true;
    }

    std::unique_ptr<Screen::PixelBuffer> WindowsScreen::screenshot(std::pair<int, int> minCoords, std::pair<int, int> maxCoords)
    {
        auto pixels = std::make_unique<Screen::PixelBuffer>();
        if (!captureStream(*pixels, minCoords, maxCoords))
        {
            return {};
        }

        return pixels;
    }
}
