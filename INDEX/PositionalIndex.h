#ifndef POSITIONALINDEX_H
#define POSITIONALINDEX_H

#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

// Positional Inverted Index
// Structure:
//   word --> { productId --> [position0, position1, ...] }

class PositionalIndex {
private:
  unordered_map<string, unordered_map<int, vector<int>>> index;
  static string toLower(string s);

public:
  void insertPositional(const string &word, int productId, int position);

  const unordered_map<int, vector<int>> *getPositions(const string &word) const;

  vector<int> searchPhrase(const vector<string> &tokens) const;
};

#endif
