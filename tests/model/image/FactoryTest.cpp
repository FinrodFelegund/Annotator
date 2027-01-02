#include <filesystem>
#include <gtest/gtest.h>
#include "model/image/ImageFactory.h"

ImageFactory createFactory(std::string& path){
    return ImageFactory(path);
}

std::string getProjectPath(){
    std::string testPath =  std::filesystem::current_path();
    return testPath + "/../..";
}

TEST(ImageFactoryTest, MissingFile){
    std::string path = getProjectPath() + "/img/missing_file.svs";
    EXPECT_ANY_THROW(createFactory(path).create());
}

TEST(ImageFactoryTest, TextFile){
    std::string path = getProjectPath() + "/img/UnitTestSpoof.txt";
    EXPECT_THROW(createFactory(path).create(), std::runtime_error);
}

TEST(ImageFactoryTest, AperioSlide){
    std::string path = getProjectPath() + "/img/CMU-1-Small-Region.svs";
    std::unique_ptr<BaseImage> img = createFactory(path).create();
    EXPECT_EQ(img->getNumberOfLevels(), 1);
}

TEST(ImageFactoryTest, HamamatsuSlide){
    std::string path = getProjectPath() + "/img/CMU-2.ndpi";
    EXPECT_NO_THROW(createFactory(path).create());
}

TEST(ImageFactoryTest, OverlappingRegions){
    std::string path = getProjectPath() + "/img/CMU-1-Small-Region.svs";
    std::unique_ptr<BaseImage> img = createFactory(path).create();
    
    Tile a = img->readDataFromRegion(0, 0, 256, 256, 0);
    Tile b = img->readDataFromRegion(0, 0, 64, 64, 0);

    EXPECT_EQ(a.getX(), 0);
    EXPECT_EQ(a.getY(), 0);
    EXPECT_EQ(a.getWidth(), 256);
    EXPECT_EQ(a.getHeight(), 256);

    for(int i = 0; i < 64; i++){
        for(int j = 0; j < 64; j++){
            EXPECT_EQ(a[i * 256 + j], b[i * 64 + j]);
        }
    }
}

TEST(ImageFactoryTest, OffsetOverlappingRegions){
    std::string path = getProjectPath() + "/img/CMU-1-Small-Region.svs";
    std::unique_ptr<BaseImage> img = createFactory(path).create();
    
    //x==col y ==row
    Tile a = img->readDataFromRegion(45, 55, 256, 256, 0);
    Tile b = img->readDataFromRegion(0, 0, 64, 64, 0);

    for(int row = 0; row < 9; row++){
        for(int col = 0; col < 19; col++){
            EXPECT_EQ(a[row*256+col], b[(55+row)*64+(col+45)]);
        }
    }
}