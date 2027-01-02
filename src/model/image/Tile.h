#ifndef TILE
#define TILE

#include <vector>
#include <cstdint>

class Tile {
    public:
        Tile(std::vector<std::uint32_t> pixel, int width, int height);
        int getWidth() const;
        int getHeight() const;
        const std::vector<std::uint32_t>& getPixel() const;

    private:
        std::vector<std::uint32_t> _pixel;
        int _width;
        int _height;
};

#endif