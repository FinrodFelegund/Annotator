#ifndef TILECACHE
#define TILECACHE

#include <string>
#include <unordered_map>
#include <memory>
#include "Tile.h"

struct ListNode {
    ListNode(std::string key, std::shared_ptr<Tile> tile);
    ~ListNode();
    std::string _key;
    std::shared_ptr<Tile> _tile;
    ListNode* _prev;
    ListNode* _next;
};


class TileCache {
    public:
        TileCache(const int maxCacheSize=1);
        ~TileCache();
        void initialize(const int maxCacheSize);
        std::shared_ptr<Tile>get(const std::string& key);
        void put(const std::string& key, const std::shared_ptr<Tile> tile);
        int getCurrentCacheSize() const;
        int getMaxCacheSize() const;
        
        //if we enable multiple images, each with a cache, we should make sure, these are not possible to copy
        TileCache(const TileCache&) = delete;
        TileCache& operator=(const TileCache&) = delete;

    private:
        int _maxCacheSize;
        int _cacheSize;
        ListNode* _head;
        ListNode* _tail;
        std::unordered_map<std::string, ListNode*> _map;
};

#endif