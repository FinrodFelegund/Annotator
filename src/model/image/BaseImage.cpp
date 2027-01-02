#include "BaseImage.h"

BaseImage::BaseImage(const std::string& filePath) {
    this->_filePath = filePath;
    this->_currentLevel = 0;
    this->_levelDimensions.clear();

    this->_fileType = "";

    this->_cacheSize = 200;

    this->_cacheMutex.reset(new std::mutex());

    this->_cache.setMaxSize(200);
}

BaseImage::~BaseImage(){

}

int BaseImage::getNumberOfLevels() const {
    return this->_levelDimensions.size();
}

void BaseImage::setCurrentLevel(const int level){
    this->_currentLevel = level;
}

int BaseImage::getCurrentLevel() const {
    return this->_currentLevel;
}

const std::pair<std::int64_t, std::int64_t> BaseImage::getBaseLevelDimensions() const {
    if(this->_levelDimensions.size() == 0){
        return std::pair<std::int64_t, std::int64_t>(0, 0);
    }

    return this->_levelDimensions[0];
}

const double BaseImage::getLevelDownsample(const int level) const {
    if(level >= 0 && level < this->getNumberOfLevels()){
        return (double)this->_levelDimensions[0].first / (double)this->_levelDimensions[level].first;
    } else {
        return -1.0;
    }
}

const int BaseImage::getBestLevelForDownsample(const double factor) const {
    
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
}

const std::string BaseImage::getFileType() const {
    return this->_fileType;
}

const std::string BaseImage::getFilePath() const {
    return this->_filePath;
}

void BaseImage::addLevelDimension(std::pair<std::int64_t, std::int64_t> level){
    this->_levelDimensions.push_back(level);
}