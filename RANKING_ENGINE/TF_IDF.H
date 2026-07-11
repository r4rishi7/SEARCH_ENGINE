#ifndef TF_IDF_H
#define TF_IDF_H

#include <string>
#include <unordered_map>
#include <vector>

#include "../DATABASE/ProductDatabase.h"

using namespace std;

struct SearchResult {
  int id;
  double score;
  double price;
  double mrp;
};
struct Compare {
  bool operator()(const SearchResult &a, const SearchResult &b) const {

    if (fabs(a.score - b.score) > 1e-9)
      return a.score > b.score;

    return a.id > b.id;
  }
};

class TF_IDF {
private:
  int totalDocuments;
  unordered_map<string, int> documentFrequency;

public:
  TF_IDF();

  void buildTFIDF(const unordered_map<int, Product> &products);

  double computeTFIDF(const string &text, const string &word);

  double computeTFIDFScore(const Product &product, const string &query);

  vector<int> getTopKResults(const vector<int> &candidateProducts,
                             const string &query,
                             const unordered_map<int, Product> &products,
                             int k);
};

#endif