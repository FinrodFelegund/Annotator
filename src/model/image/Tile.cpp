#include <utility>
#include "Tile.h"

Tile::Tile(std::vector<std::uint32_t> pixel, std::int64_t x, std::int64_t y, std::int64_t width, std::int64_t height, std::int32_t level){
    this->_pixel = std::move(pixel);
    this->_x = x;
    this->_y = y;
    this->_width = width;
    this->_height = height;
    this->_level = level;
}

std::int64_t Tile::getX() const {
    return this->_x;
}

std::int64_t Tile::getY() const {
    return this->_y;
}

std::int64_t Tile::getWidth() const {
    return this->_width;
}

std::int64_t Tile::getHeight() const {
    return this->_height;
}

std::int32_t Tile::getLevel() const {
    return this->_level;
}

const std::vector<std::uint32_t>& Tile::getPixel() const {
    return this->_pixel;
}

std::uint32_t Tile::operator[](const int &n){
    return this->_pixel[n];
}