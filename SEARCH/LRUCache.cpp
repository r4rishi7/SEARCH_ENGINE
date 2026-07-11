#include "LRUCache.h"
#include <list>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

LRUCache::LRUCache(int cap) : capacity(cap), hits(0), misses(0) {}

bool LRUCache::get(const string &query, vector<Product> &results) {
  auto it = cacheMap.find(query);
  if (it == cacheMap.end()) {
    ++misses;
    return false; // not found
  }
  // Move accessed entry to front (most recent)
  cacheList.splice(cacheList.begin(), cacheList, it->second);
  results = it->second->results;
  ++hits;
  return true;
}

// Insert or update cache entry for a query.
void LRUCache::put(const string &query, const vector<Product> &results) {
  auto it = cacheMap.find(query);
  if (it != cacheMap.end()) {
    // Update existing entry and move to front
    it->second->results = results;
    cacheList.splice(cacheList.begin(), cacheList, it->second);
    return;
  }
  // Insert new entry at front of the list
  cacheList.emplace_front();
  cacheList.front().query = query;
  cacheList.front().results = results;
  cacheMap[query] = cacheList.begin();

  // Evict least recently used if over capacity
  if ((int)cacheMap.size() > capacity) {
    auto last = cacheList.end();
    --last;
    cacheMap.erase(last->query);
    cacheList.pop_back();
  }
}

// Clear all cached data and reset statistics
void LRUCache::clear() {
  cacheList.clear();
  cacheMap.clear();
  hits = misses = 0;
}

int LRUCache::getHits() const { return hits; }
int LRUCache::getMisses() const { return misses; }

double LRUCache::hitRate() const {
  int total = hits + misses;
  return total ? static_cast<double>(hits) / total : 0.0;
}
