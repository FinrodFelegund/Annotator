#ifndef BASEIMAGE
#define BASEIMAGE

#include <string>
#include <vector>
#include <memory>
#include <mutex>

#include "TileCache.h"

class BaseImage {
    public:
        BaseImage(const int maxCacheSize=200);
        virtual ~BaseImage();

        bool initialize(const std::string& filePath);
        virtual bool initializeType(const std::string& filePath) = 0;

        int getNumberOfLevels() const;
        void setCurrentLevel(const int level);
        int getCurrentLevel() const;

        virtual std::string getProperty(const std::string& property) = 0;

        virtual const std::pair<int, int> getBaseLevelDimensions() const;
        virtual const double getLevelDownsample(const int level) const;
        virtual const int getBestLevelForDownsample(const double factor) const;

        const std::string getFileType() const;

        virtual void destruct() = 0;

        virtual void* readDataFromRegion(const int x,
                                         const int y,
                                         const int width,
                                         const int height,
                                         const int level) = 0;


    private:
        int _numberOfLevels;
        int _currentLevel;
        std::vector<std::pair<int, int>> _levelDimensions;

        std::string _fileType;
        std::string _filePath;

        bool _isValid;

        std::unique_ptr<std::mutex> _workerMutex;
        std::unique_ptr<std::mutex> _cacheMutex;

        int _cacheSize;
        TileCache _cache;
};

#endif