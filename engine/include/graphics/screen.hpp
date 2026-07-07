#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <utility>
#include <vector>

namespace ng
{
    enum class ColorFormat
    {
        BGRA,
        RGBA
    };

    class Screen
    {
    public:
        struct PixelBuffer
        {
            std::vector<std::byte> data;
            int width{};
            int height{};
            int stride{};
            ColorFormat format{ColorFormat::BGRA};

            void convertToRGBA(std::vector<uint32_t> &output) const
            {
                if (format == ColorFormat::RGBA)
                {
                    output.resize(width * height);
                    std::memcpy(output.data(), data.data(), width * height * 4);
                    return;
                }

                // Convert BGRA to RGBA
                output.resize(width * height);
                const auto *src = reinterpret_cast<const uint32_t *>(data.data());
                for (int i = 0; i < width * height; ++i)
                {
                    const uint32_t bgra = src[i];
                    const uint8_t b = (bgra >> 0) & 0xFF;
                    const uint8_t g = (bgra >> 8) & 0xFF;
                    const uint8_t r = (bgra >> 16) & 0xFF;
                    const uint8_t a = (bgra >> 24) & 0xFF;
                    output[i] = (r << 24) | (g << 16) | (b << 8) | a;
                }
            }

            bool empty() const noexcept
            {
                return data.empty();
            }
        };

        virtual ~Screen() = default;

        virtual bool captureStream(PixelBuffer &pixels, std::pair<int, int> minCoords, std::pair<int, int> maxCoords) = 0;
        virtual std::unique_ptr<PixelBuffer> screenshot(std::pair<int, int> minCoords, std::pair<int, int> maxCoords) = 0;
    };
}