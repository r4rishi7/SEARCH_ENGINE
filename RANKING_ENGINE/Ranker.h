#ifndef RANKER_H
#define RANKER_H

#include <string>
#include <vector>
#include <unordered_map>

#include "../DATABASE/ProductDatabase.h"

using namespace std;

class RANKER {
private:
  static string toLower(string s);

public:
  vector<int> getTopKResults(const vector<int> &matchedProducts,
                             const string &query,
                             const unordered_map<int, Product> &products, int k);
};

#endif