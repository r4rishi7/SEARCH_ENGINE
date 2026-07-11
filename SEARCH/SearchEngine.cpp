#include "SearchEngine.h"
#include "../PARSERR/CSVReader.h"
#include "../UTILITIES/Tokenizer.h"
#include <iostream>
#include <unordered_set>

using namespace std;

void SearchEngine::loadData(const string &filename) {
  CSVReader reader;
  db = reader.loadProducts(filename);
}

void SearchEngine::buildIndices() {
  auto &allProducts = db.getAllProducts();

  for (const auto &pair : allProducts) {
    int id = pair.first;
    const Product &p = pair.second;

    vector<string> uniqueWords = Tokenizer::tokenizeUnique(p.name);
    for (const string &word : uniqueWords) {
      invertedIndex.insert(word, id);
      trie.insert(word, id);
    }
    // Also insert the complete product name for prefix autocomplete
    trie.insert(p.name, id);
  }
  tfidf.buildTFIDF(db.getAllProducts());
}

vector<Product> SearchEngine::searchKeyword(const string &query, int k) {
  vector<int> matchedIds = invertedIndex.searchMultiple(query);

  if (matchedIds.empty()) {
    return {};
  }

  vector<int> topIds =
      tfidf.getTopKResults(matchedIds, query, db.getAllProducts(), k);

  vector<Product> results;
  for (int id : topIds) {
    results.push_back(db.getProduct(id));
  }
  return results;
}

vector<Product> SearchEngine::searchAutocomplete(const string &prefix) {
  vector<int> candidateIds = trie.autocomplete(prefix);

  if (candidateIds.empty()) {
    return {};
  }

  const int DEFAULT_K = 10;
  vector<int> topIds = tfidf.getTopKResults(candidateIds, prefix,
                                            db.getAllProducts(), DEFAULT_K);

  vector<Product> results;
  unordered_set<int> seen;
  for (int id : topIds) {
    if (seen.find(id) == seen.end()) {
      results.push_back(db.getProduct(id));
      seen.insert(id);
    }
  }
  return results;
}
