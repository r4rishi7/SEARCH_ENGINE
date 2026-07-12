#ifndef SEARCHENGINE_H
#define SEARCHENGINE_H

#include "../DATABASE/ProductDatabase.h"
#include "../INDEX/InvertedIndex.h"
#include "../INDEX/PositionalIndex.h"
#include "../RANKING_ENGINE/Ranker.h"
#include "../RANKING_ENGINE/TF_IDF.h"
#include "../TRIE/Trie.h"
#include "BooleanSearch.h"
#include "Fuzzy_search.h"
#include "LRUCache.h"
#include <string>
#include <vector>

using namespace std;

class SearchEngine {
private:
  ProductDatabase db;
  InvertedIndex invertedIndex;
  PositionalIndex positionalIndex; // Feature 2: phrase search
  Trie trie;
  RANKER ranker;
  TF_IDF tfidf;
  BooleanSearch boolSearch; // Feature 1: boolean search
  FuzzySearch fuzzySearch;
  unordered_set<string> dictionary;

public:
  void loadData(const string &filename);
  void buildIndices();
  string spellcheck(const string &query);
  vector<Product> searchKeyword(const string &query, int k = 10);
  vector<Product> searchAutocomplete(const string &prefix);
  vector<Product> searchBoolean(const string &query, int k = 10);
  vector<Product> searchPhrase(const string &phrase, int k = 10);
};

#endif
