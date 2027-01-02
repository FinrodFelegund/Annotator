#include "BaseImage.h"

BaseImage::BaseImage() : _cache() {
    this->_numberOfLevels = 0;
    this->_currentLevel = 0;
    this->_levelDimensions.push_back(std::pair<int, int>(0, 0));

    this->_fileType = "";
    this->_filePath = "";

    this->_isValid = false;

    this->_cacheSize = 0;

    this->_workerMutex.reset(new std::mutex());
    this->_cacheMutex.reset(new std::mutex());
}

BaseImage::~BaseImage(){
    std::scoped_lock<std::mutex> lock(*this->_workerMutex);
    this->destruct();
}

bool BaseImage::initialize(const std::string& filePath){
    this->_filePath = filePath;
    return initializeType(filePath);
}

int BaseImage::getNumberOfLevels() const {
    return this->_numberOfLevels;
}

void BaseImage::setCurrentLevel(const int level){
    this->_currentLevel = level;
}

int BaseImage::getCurrentLevel() const {
    return this->_currentLevel;
}

const std::pair<int, int> BaseImage::getBaseLevelDimensions() const {
    if(this->_isValid){
        return this->_levelDimensions[0];
    }

    return std::pair<int, int>(0, 0);
}

const double BaseImage::getLevelDownsample(const int level) const {
    if(this->_isValid && level >= 0 && level < this->getNumberOfLevels()){
        return this->_levelDimensions[0].first / this->_levelDimensions[level].first;
    } else {
        return -1.0;
    }
}

const int BaseImage::getBestLevelForDownsample(const double factor) const {
    if(this->_isValid){
        if(factor < 1.0){
            return 0;
        }

        for(int i = 1; i < this->getNumberOfLevels(); i++){
            float previousFactor = this->getLevelDownsample(i - 1);
            float currentFactor = this->getLevelDownsample(i);
            if(factor < currentFactor){
                if(std::abs(previousFactor - factor) < std::abs(currentFactor - factor)){
                    return i - 1;
                } else {
                    return i;
                }
            }
        }

        return this->getNumberOfLevels() - 1;

    } else {
        return -1;
    }
}

const std::string BaseImage::getFileType() const {
    return this->_fileType;
}