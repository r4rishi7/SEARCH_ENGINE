#include "TF_IDF.h"
#include "../UTILITIES/Tokenizer.h"

#include <algorithm>
#include <cmath>
#include <queue>
#include <unordered_set>

using namespace std;

TF_IDF::TF_IDF() {
  totalDocuments = 0;
  documentFrequency.clear();
}

void TF_IDF::buildTFIDF(const unordered_map<int, Product> &products) {
  documentFrequency.clear();
  totalDocuments = products.size();

  for (const auto &it : products) {
    const Product &prod = it.second;

    string text = Tokenizer::toLower(prod.name);

    vector<string> words = Tokenizer::tokenizeUnique(text);

    for (const string &word : words) {
      documentFrequency[word]++;
    }
  }
}

double TF_IDF::computeTFIDF(const string &text, const string &word) {
  string lowerText = Tokenizer::toLower(text);

  string lowerWord = Tokenizer::toLower(word);

  vector<string> tokens = Tokenizer::tokenize(lowerText);

  int tf = 0;

  for (const string &token : tokens) {
    if (token == lowerWord)
      tf++;
  }

  return tf;
}

double TF_IDF::computeTFIDFScore(const Product &product, const string &query) {
  vector<string> queryWords = Tokenizer::tokenize(Tokenizer::toLower(query));

  double score = 0.0;

  for (const string &word : queryWords) {
    double tf = computeTFIDF(product.name, word);

    double idf =
        log((double)(totalDocuments + 1) / (documentFrequency[word] + 1)) + 1.0;

    score += tf * idf;
  }

  double discount =
      ((double)(product.mrp - product.price) / product.mrp) * 100.0;

  if (Tokenizer::toLower(product.brand) == Tokenizer::toLower(query))
    score += 5.0;

  if (Tokenizer::toLower(product.name).find(Tokenizer::toLower(query)) == 0)
    score += 3.0;

  score += 0.08 * discount;
  score += 0.02 * (product.inStock ? 1.0 : 0.0);

  return score;
}
vector<int> TF_IDF::getTopKResults(const vector<int> &candidateProducts,
                                   const string &query,
                                   const unordered_map<int, Product> &products,
                                   int k) {
  priority_queue<SearchResult, vector<SearchResult>, Compare> heap;

  for (int id : candidateProducts) {
    auto it = products.find(id);

    if (it == products.end())
      continue;

    const Product &p = it->second;

    SearchResult curr;

    curr.id = id;
    curr.score = computeTFIDFScore(p, query);
    curr.price = p.price;
    curr.mrp = p.mrp;

    if (heap.size() < static_cast<size_t>(k)) {
      heap.push(curr);
    } else {
      const SearchResult &worst = heap.top();

      bool better = false;

      if (curr.score > worst.score) {
        better = true;
      } else if (fabs(curr.score - worst.score) < 1e-9) {
        if (curr.price < worst.price) {
          better = true;
        } else if (fabs(curr.price - worst.price) < 1e-9) {
          if (curr.mrp < worst.mrp) {
            better = true;
          } else if (fabs(curr.mrp - worst.mrp) < 1e-9 && curr.id < worst.id) {
            better = true;
          }
        }
      }

      if (better) {
        heap.pop();
        heap.push(curr);
      }
    }
  }

  vector<int> result;

  while (!heap.empty()) {
    result.push_back(heap.top().id);
    heap.pop();
  }

  reverse(result.begin(), result.end());
  return result;
}