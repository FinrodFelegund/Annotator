#include <gtest/gtest.h>
#include "model/image/TileCache.h"

std::shared_ptr<Tile> createTile(int width, int height, int fillValue){
    int count = width * height;
    std::vector<std::uint32_t> pixel(count, fillValue);
    return std::make_shared<Tile>(pixel, 0, 0, width, height, 0);
}

TEST(TileCacheTest, UnknownKey){
    TileCache cache = TileCache();
    cache.setMaxSize(2);
    std::shared_ptr<Tile> a = createTile(32, 32, 5);
    std::shared_ptr<Tile> b = createTile(32, 32, 5);
    cache.put("A", a);
    cache.put("B", b);

    EXPECT_EQ(cache.get("C"), nullptr);
}

TEST(TileCacheTest, Identity){
    TileCache cache = TileCache();
    cache.setMaxSize(2);
    std::shared_ptr<Tile> t = createTile(32, 32, 5);
    cache.put("A", t);

    EXPECT_EQ(cache.get("A"), t);
}

TEST(TileCacheTest, ExceedLimit){
    TileCache cache = TileCache();
    cache.setMaxSize(2);
    std::shared_ptr<Tile> a = createTile(32, 32, 5);
    std::shared_ptr<Tile> b = createTile(32, 32, 5);
    std::shared_ptr<Tile> c = createTile(32, 32, 5);

    cache.put("A", a);
    EXPECT_EQ(cache.getCurrentCacheSize(), 1);
    cache.put("B", b);
    EXPECT_EQ(cache.getCurrentCacheSize(), 2);

    EXPECT_EQ(cache.get("A"), a);
    EXPECT_EQ(cache.get("B"), b);

    cache.put("C", c);
    EXPECT_EQ(cache.get("A"), nullptr);
    EXPECT_EQ(cache.get("B"), b);
    EXPECT_EQ(cache.get("C"), c);
}

TEST(TileCacheTest, PointerOwnership){
    TileCache cache = TileCache();
    cache.setMaxSize(1);
    std::shared_ptr<Tile> a = createTile(32, 32, 5);
    std::shared_ptr<Tile> b = createTile(32, 32, 7);
    cache.put("A", a);
    auto view = cache.get("A");
    a.reset();
    cache.put("B", b);

    EXPECT_EQ(cache.get("A"), nullptr);
    EXPECT_EQ(cache.get("B"), b);
    for(int i = 0; i < view->getHeight() * view->getWidth(); i ++){
        EXPECT_EQ(view->getPixel()[i], 5);
    }
}

TEST(TileCacheTest, RepopulateCache){
    TileCache cache = TileCache();
    cache.setMaxSize(2);
    std::shared_ptr<Tile> a = createTile(32, 32, 5);
    std::shared_ptr<Tile> b = createTile(32, 32, 5);
    cache.put("A", a);
    cache.put("B", b);

    EXPECT_EQ(cache.get("A"), a);

    std::shared_ptr<Tile> c = createTile(32, 32, 5);
    std::shared_ptr<Tile> d = createTile(32, 32, 5);
    cache.put("C", c);
    cache.put("D", d);

    EXPECT_EQ(cache.get("A"), nullptr);
    EXPECT_EQ(cache.get("B"), nullptr);
    EXPECT_EQ(cache.get("C"), c);
    EXPECT_EQ(cache.get("D"), d);
}

TEST(TileCacheTest, SameKeyDifferentTile){
    TileCache cache = TileCache();
    cache.setMaxSize(2);
    std::shared_ptr<Tile> a = createTile(32, 32, 5);
    std::shared_ptr<Tile> b = createTile(32, 32, 5);
    cache.put("A", a);
    cache.put("A", b);
    EXPECT_EQ(cache.get("A"), a);
}

TEST(TileCacheTest, ZeroCacheCapacity){
    TileCache cache = TileCache();
    EXPECT_THROW(cache.setMaxSize(0), std::runtime_error);
}

TEST(TileCacheTest, LRU){
    TileCache cache = TileCache();
    cache.setMaxSize(2);
    std::shared_ptr<Tile> a = createTile(32, 32, 5);
    std::shared_ptr<Tile> b = createTile(32, 32, 5);
    std::shared_ptr<Tile> c = createTile(32, 32, 5);

    cache.put("A", a);
    cache.put("B", b);
    cache.get("A");
    cache.put("C", c);

    EXPECT_EQ(cache.get("A"), a);
    EXPECT_EQ(cache.get("B"), nullptr);
    EXPECT_EQ(cache.get("C"), c);
}

TEST(TileCacheTest, DifferentTileFullCache){
    TileCache cache = TileCache();
    cache.setMaxSize(2);
    std::shared_ptr<Tile> a = createTile(32, 32, 5);
    std::shared_ptr<Tile> b = createTile(32, 32, 5);
    std::shared_ptr<Tile> c = createTile(32, 32, 5);

    cache.put("A", a);
    cache.put("B", b);
    cache.put("A", c);
    EXPECT_EQ(cache.get("A"), a);
    cache.put("A", a);
    EXPECT_EQ(cache.get("A"), a);
}

//redundants father
TEST(TileCacheTest, SameTileTwice){
    TileCache cache = TileCache();
    cache.setMaxSize(2);
    std::shared_ptr<Tile> a = createTile(32, 32, 5);
    cache.put("A", a);
    cache.put("A", a);
    EXPECT_EQ(cache.get("A"), a);
    EXPECT_EQ(cache.getCurrentCacheSize(), 1);
}