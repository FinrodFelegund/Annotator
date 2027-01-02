#ifndef TILE
#define TILE

#include <vector>
#include <cstdint>

class Tile {
    public:
        Tile(std::vector<std::uint32_t> pixel, std::int64_t x, std::int64_t y, std::int64_t width, std::int64_t height, std::int32_t level);
        std::int64_t getX() const;
        std::int64_t getY() const;
        std::int64_t getWidth() const;
        std::int64_t getHeight() const;
        std::int32_t getLevel() const;
        const std::vector<std::uint32_t>& getPixel() const;
        std::uint32_t operator[](const int &n);

    private:
        std::vector<std::uint32_t> _pixel;
        std::int64_t _x;
        std::int64_t _y;
        std::int64_t _width;
        std::int64_t _height;
        std::int32_t _level;
};

#endif