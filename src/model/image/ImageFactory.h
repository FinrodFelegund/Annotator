#ifndef IMAGEFACTORY
#define IMAGEFACTORY

#include <string>
#include <memory>
#include "BaseImage.h"

class ImageFactory{
    public:
        ImageFactory(const std::string& filePath);
        ~ImageFactory();

        std::unique_ptr<BaseImage> create();

    private:
        std::string _filePath;
};

#endif