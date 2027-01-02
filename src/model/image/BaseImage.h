#ifndef BASEIMAGE
#define BASEIMAGE

#include <string>
#include <vector>
#include <memory>
#include <mutex>

#include "TileCache.h"

class BaseImage {
    public:
        BaseImage(const std::string& filePath);
        virtual ~BaseImage();

        int getNumberOfLevels() const;
        void setCurrentLevel(const int level);
        int getCurrentLevel() const;

        virtual std::string getProperty(const std::string& property) = 0;

        virtual const std::pair<std::int64_t, std::int64_t> getBaseLevelDimensions() const;
        virtual const double getLevelDownsample(const int level) const;
        virtual const int getBestLevelForDownsample(const double factor) const;

        const std::string getFileType() const;

        virtual Tile readDataFromRegion(const std::int64_t x,
                                        const std::int64_t y,
                                        const std::int64_t width,
                                        const std::int64_t height,
                                        const std::int32_t level) = 0;

        std::shared_ptr<Tile> getTile(const std::int64_t x, const std::int64_t y, const std::int32_t level);


    private:
        int _currentLevel;
        std::vector<std::pair<std::int64_t, std::int64_t>> _levelDimensions;

        std::string _fileType;
        std::string _filePath;

        int _cacheSize;
        TileCache _cache;

        std::int64_t _tileWidth;
        std::int64_t _tileHeight;
        
    protected:
        std::unique_ptr<std::mutex> _cacheMutex;

        const std::string getFilePath() const;
        void addLevelDimension(std::pair<std::int64_t, std::int64_t> level);
};

#endif