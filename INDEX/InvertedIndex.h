#ifndef INVERTEDINDEX_H
#define INVERTEDINDEX_H

#include "../MODELS/product.h"
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>


using namespace std;

class InvertedIndex {
private:
  unordered_map<string, vector<int>> index;
  static string toLower(string s);

public:
  void insert(const string &word, int productId);
  void sortPostingLists();

  vector<int> search(string keyword) const;
  vector<int> searchMultiple(string query);
};

#endif