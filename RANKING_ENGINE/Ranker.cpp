#include "Ranker.h"

#include <algorithm>
#include <queue>
#include <sstream>
#include <unordered_set>

using namespace std;

string RANKER::toLower(string s) {
  transform(s.begin(), s.end(), s.begin(), ::tolower);
  return s;
}

vector<int> RANKER::getTopKResults(const vector<int> &matchedProducts,
                                   const string &query,
                                   const unordered_map<int, Product> &products,
                                   int k) {
  string q = toLower(query);

  vector<string> queryWords;
  stringstream qs(q);
  string word;

  while (qs >> word)
    queryWords.push_back(word);

  priority_queue<pair<int, int>, vector<pair<int, int>>,
                 greater<pair<int, int>>>
      pq;

  for (int id : matchedProducts) {
    auto it = products.find(id);
    if (it == products.end())
      continue;
    const Product &p = it->second;

    string name = toLower(p.name);
    string brand = toLower(p.brand);
    string category = toLower(p.category);

    int score = 0;

    // Exact full name match gets highest priority
    if (name == q)
      score += 50;

    unordered_set<string> nameWords, brandWords, categoryWords;
    string word;

    stringstream ns(name);
    while (ns >> word)
      nameWords.insert(word);

    stringstream bs(brand);
    while (bs >> word)
      brandWords.insert(word);

    stringstream cs(category);
    while (cs >> word)
      categoryWords.insert(word);

    // Score based on word matches across different fields
    for (const string &qw : queryWords) {
      if (nameWords.find(qw) != nameWords.end()) {
        score += 10; // High relevance for title matches
      }
      if (brandWords.find(qw) != brandWords.end()) {
        score += 8; // Good relevance for brand matches
      }
      if (categoryWords.find(qw) != categoryWords.end()) {
        score += 5; // Moderate relevance for category matches
      }
    }

    // Small boost for being in stock
    if (p.inStock) {
      score += 2;
    }

    pq.push({score, id});

    if (pq.size() > static_cast<size_t>(k))
      pq.pop();
  }

  vector<int> ans;

  while (!pq.empty()) {
    ans.push_back(pq.top().second);
    pq.pop();
  }

  reverse(ans.begin(), ans.end());

  return ans;
}