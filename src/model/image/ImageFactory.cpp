#include "ImageFactory.h"
#include "OpenslideImage.h"
#include <stdexcept>


ImageFactory::ImageFactory(const std::string& filePath){
    this->_filePath = filePath;
}

ImageFactory::~ImageFactory(){

}

std::unique_ptr<BaseImage> ImageFactory::create(){
    if(openslide_detect_vendor(this->_filePath.c_str())){
        return std::make_unique<OpenslideImage>(this->_filePath);
    } else {
        throw std::runtime_error("Unrecognized file type");
    }
}

