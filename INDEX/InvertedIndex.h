#ifndef INVERTEDINDEX_H
#define INVERTEDINDEX_H

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "../MODELS/product.h"

using namespace std;

class InvertedIndex {
private:
  unordered_map<string, vector<int>> index;
  static string toLower(string s);

public:
  void insert(const string& word, int productId);

  vector<int> search(string keyword) const;
  vector<int> searchMultiple(string query);
};

#endif