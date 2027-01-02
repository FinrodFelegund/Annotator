#include <utility>
#include "Tile.h"

Tile::Tile(std::vector<std::uint32_t> pixel, int width, int height){
    this->_pixel = std::move(pixel);
    this->_width = width;
    this->_height = height;
}

int Tile::getWidth() const {
    return this->_width;
}

int Tile::getHeight() const {
    return this->_height;
}

const std::vector<std::uint32_t>& Tile::getPixel() const {
    return this->_pixel;
}