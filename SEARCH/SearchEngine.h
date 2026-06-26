#ifndef SEARCHENGINE_H
#define SEARCHENGINE_H

#include "../DATABASE/ProductDatabase.h"
#include "../INDEX/InvertedIndex.h"
#include "../TRIE/Trie.h"
#include "../RANKING_ENGINE/Ranker.h"
#include <string>
#include <vector>

using namespace std;

class SearchEngine {
private:
  ProductDatabase db;
  InvertedIndex invertedIndex;
  Trie trie;
  RANKER ranker;

public:
  void loadData(const string& filename);
  void buildIndices();
  vector<Product> searchKeyword(const string& query, int k = 10);
  vector<Product> searchAutocomplete(const string& prefix);
};

#endif
