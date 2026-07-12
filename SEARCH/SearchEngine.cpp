#include "SearchEngine.h"
#include "../PARSERR/CSVReader.h"
#include "../UTILITIES/Tokenizer.h"
#include "Fuzzy_search.h"
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>

using namespace std;

void SearchEngine::loadData(const string &filename) {
  CSVReader reader;
  db = reader.loadProducts(filename);
}

string SearchEngine::spellcheck(const string &query) {
  stringstream ss(query);
  string token;
  stringstream result;
  while (ss >> token) {
    string corrected = fuzzySearch.getClosestWord(token, dictionary);
    if (!corrected.empty()) {
      result << corrected << " ";
    } else {
      result << token << " ";
    }
  }
  string ans = result.str();

  if (!ans.empty())
    ans.pop_back();

  return ans;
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
      dictionary.insert(Tokenizer::toLower(word));
    }
    trie.insert(p.name, id);
    vector<string> orderedWords = Tokenizer::tokenize(p.name);
    for (int i = 0; i < static_cast<int>(orderedWords.size()); ++i) {
      positionalIndex.insertPositional(orderedWords[i], id, i);
    }
  }
  invertedIndex.sortPostingLists();
  tfidf.buildTFIDF(db.getAllProducts());
}

vector<Product> SearchEngine::searchKeyword(const string &query, int k) {
  string finalQuery = query;
  vector<int> matchedIds = invertedIndex.searchMultiple(finalQuery);

  if (matchedIds.empty()) {
    finalQuery = spellcheck(query);

    if (finalQuery != query) {
      cout << "Did you mean: " << finalQuery << " ?\n";
    }

    matchedIds = invertedIndex.searchMultiple(finalQuery);

    if (matchedIds.empty()) {
      return {};
    }
  }

  vector<int> topIds =
      tfidf.getTopKResults(matchedIds, finalQuery, db.getAllProducts(), k);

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
vector<Product> SearchEngine::searchBoolean(const string &query, int k) {
  vector<int> matchedIds = boolSearch.search(query, invertedIndex);

  if (matchedIds.empty()) {
    return {};
  }

  string rankingQuery;
  {
    stringstream ss(Tokenizer::toLower(query));
    string tok;
    while (ss >> tok) {
      if (tok != "and" && tok != "or" && tok != "not") {
        if (!rankingQuery.empty())
          rankingQuery += ' ';

        rankingQuery += tok;
      }
    }
  }

  vector<int> topIds =
      tfidf.getTopKResults(matchedIds, rankingQuery, db.getAllProducts(), k);

  vector<Product> results;
  for (int id : topIds) {
    results.push_back(db.getProduct(id));
  }
  return results;
}

vector<Product> SearchEngine::searchPhrase(const string &phrase, int k) {
  string p = phrase;
  if (p.size() >= 2 && p.front() == '"' && p.back() == '"') {
    p = p.substr(1, p.size() - 2);
  }

  vector<string> tokens = Tokenizer::tokenize(p);
  if (tokens.empty()) {
    return {};
  }

  vector<int> matchedIds = positionalIndex.searchPhrase(tokens);

  if (matchedIds.empty()) {
    return {};
  }

  vector<int> topIds =
      tfidf.getTopKResults(matchedIds, p, db.getAllProducts(), k);

  vector<Product> results;
  for (int id : topIds) {
    results.push_back(db.getProduct(id));
  }
  return results;
}
