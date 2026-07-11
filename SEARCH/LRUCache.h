#ifndef LRUCACHE_H
#define LRUCACHE_H

#include "../DATABASE/ProductDatabase.h"
#include <list>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class LRUCache {
private:
  struct CacheEntry {
    string query;
    vector<Product> results;
  };

  int capacity;

  list<CacheEntry> cacheList;

  unordered_map<string, list<CacheEntry>::iterator> cacheMap;

  int hits;
  int misses;

public:
  LRUCache(int cap = 20);

  bool get(const string &query, vector<Product> &results);

  void put(const string &query, const vector<Product> &results);

  void clear();

  int getHits() const;

  int getMisses() const;

  double hitRate() const;
};

#endif