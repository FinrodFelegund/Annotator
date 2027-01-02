#include "OpenslideImage.h"
#include <stdexcept>
#include <utility>

OpenslideImage::OpenslideImage(const std::string& filePath) : BaseImage(filePath) {
    this->_slide = nullptr;
    this->initializeOpenslideObject();
}

OpenslideImage::~OpenslideImage(){
    if(this->_slide != nullptr){
        openslide_close(this->_slide);
        this->_slide = nullptr;
    }
}

void OpenslideImage::initializeOpenslideObject(){
    const std::string filePath = this->getFilePath();
    const char* error_ptr;
    std::string error_msg;

    this->_slide = openslide_open(filePath.c_str());
    if(this->_slide == nullptr){
        throw std::runtime_error("Opening openslide file failed");
    }

    error_ptr = openslide_get_error(this->_slide);
    if(error_ptr != nullptr){
        error_msg = std::string(error_ptr);
        openslide_close(this->_slide);
        throw std::runtime_error(error_msg);
    }

    const std::int32_t n_levels = openslide_get_level_count(this->_slide);
    for(std::int32_t i = 0; i < n_levels; i++){
        std::int64_t x, y;
        openslide_get_level_dimensions(this->_slide, i, &x, &y);
        this->addLevelDimension(std::pair<std::int64_t, std::int64_t>(x, y));
    }

    error_ptr = openslide_get_error(this->_slide);
    if(error_ptr != nullptr){
        error_msg = std::string(error_ptr);
        openslide_close(this->_slide);
        throw std::runtime_error(error_msg);
    }
}

std::string OpenslideImage::getProperty(const std::string& propertyName){
    std::string property;

    if(this->_slide != nullptr){
        const char* prp = openslide_get_property_value(this->_slide, propertyName.c_str());
        if(prp != nullptr){
            property = std::string(prp);
        }
    }
    return property;
}

Tile OpenslideImage::readDataFromRegion(const std::int64_t x, const std::int64_t y,
                                        const std::int64_t width, const std::int64_t height, const std::int32_t level){

    const char* error_ptr = nullptr;

    if((width > 1024 || width <= 0) || (height > 1024 || height <= 0) || (level >= this->getNumberOfLevels() || level < 0)){
        throw std::invalid_argument("Received invalid arguments to read from openslide file");
    }

    std::vector<std::uint32_t> buffer = std::vector<std::uint32_t>(width * height, 0);
    openslide_read_region(this->_slide, buffer.data(), x, y, level, width, height);

    error_ptr = openslide_get_error(this->_slide);
    if(error_ptr != nullptr){
        throw std::runtime_error(std::string(error_ptr));
    }


    return Tile(std::move(buffer), x, y, width, height, level);
}
