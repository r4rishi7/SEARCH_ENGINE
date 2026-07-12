#ifndef FUZZYSEARCH_H
#define FUZZYSEARCH_H

#include <string>
#include <unordered_set>

using namespace std;

class FuzzySearch {

public:
  // Compute Levenshtein Distance
  int editDistance(const string &a, const string &b);

  // Return closest matching dictionary word
  string getClosestWord(const string &query,
                        const unordered_set<string> &dictionary);
};

#endif