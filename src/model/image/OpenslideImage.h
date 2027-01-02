#ifndef OPENSLIDEIMAGE
#define OPENSLIDEIMAGE

#include <string>
#include "BaseImage.h"
#include "openslide.h"

class OpenslideImage: public BaseImage {
    public:
        OpenslideImage(const std::string& filePath);
        ~OpenslideImage();

        std::string getProperty(const std::string& property) override;

        Tile readDataFromRegion(const std::int64_t x,
                                const std::int64_t y,
                                const std::int64_t width,
                                const std::int64_t height,
                                const std::int32_t level) override;

    protected:
        void initializeOpenslideObject();
    private:
        openslide_t* _slide;

};

#endif