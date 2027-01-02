#include <stdexcept>
#include <iostream>
#include "TileCache.h"

ListNode::ListNode(std::string key, std::shared_ptr<Tile> tile){
    this->_key = key;
    this->_tile = tile;
    this->_prev = nullptr;
    this->_next = nullptr;
}

ListNode::~ListNode(){
    this->_prev = nullptr;
    this->_next = nullptr;
}

TileCache::TileCache() : _maxCacheSize(0) {
    this->_isValid = false;

    this->_cacheSize = 0;
    this->_head = new ListNode("", nullptr);
    this->_tail = new ListNode("", nullptr);
    this->_head->_next = this->_tail;
    this->_head->_prev = this->_head;
    this->_tail->_prev = this->_head;
    this->_tail->_next = this->_tail;
}

TileCache::~TileCache(){    
    while(this->_head->_next != this->_tail){
        ListNode* del = this->_head->_next;
        this->_head->_next = del->_next;
        del->_next->_prev = this->_head;
        del->_next = nullptr;
        del->_prev = nullptr;
        delete del;
    }

    delete this->_head;
    delete this->_tail;
}

void TileCache::setMaxSize(const int maxCacheSize){
    if(maxCacheSize < 1){
        throw std::runtime_error("Tile cache was initialized with 0 or less capacity");
    }

    this->_maxCacheSize = maxCacheSize;
    this->_isValid = true;
}

std::shared_ptr<Tile> TileCache::get(const std::string& key){
    std::shared_ptr<Tile> tile = nullptr;
    
    
    if(this->_map.contains(key) && this->_isValid){
        ListNode* elem = this->_map[key];
        elem->_prev->_next = elem->_next;
        elem->_next->_prev = elem->_prev;
        
        elem->_next = this->_head->_next;
        elem->_next->_prev = elem;
        this->_head->_next = elem;
        elem->_prev = this->_head; 
        tile = elem->_tile;
    }
    return tile;
}

/*
    only invoked if key is not present.
    Evict the last element, if cache is full and insert new element at the front.
*/
void TileCache::put(const std::string& key, const std::shared_ptr<Tile> tile){
    if(this->_map.contains(key) || !this->_isValid){
        return;
    }

    if(this->_cacheSize == this->_maxCacheSize){
        ListNode* last = this->_tail->_prev;
        this->_map.erase(last->_key);

        last->_prev->_next = this->_tail;
        this->_tail->_prev = last->_prev;
        delete last;
        this->_cacheSize--;
    }
    ListNode* first = new ListNode(key, tile);
    this->_map[key] = first;
    this->_cacheSize++;

    first->_next = this->_head->_next;
    first->_next->_prev = first;
    first->_prev = this->_head;
    this->_head->_next = first;
}

int TileCache::getCurrentCacheSize() const {
    if(!this->_isValid){
        return -1;
    }
    return this->_cacheSize;
}

int TileCache::getMaxCacheSize() const {
    if(!this->_isValid){
        return -1;
    }
    return this->_maxCacheSize;
}

