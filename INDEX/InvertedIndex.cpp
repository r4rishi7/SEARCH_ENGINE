#include "InvertedIndex.h"
#include <algorithm>
#include <set>
#include <sstream>

using namespace std;

string InvertedIndex::toLower(string s) {
  transform(s.begin(), s.end(), s.begin(), ::tolower);
  return s;
}

void InvertedIndex::insert(const string &word, int productId) {
  index[word].push_back(productId);
}

void InvertedIndex::sortPostingLists() {
  for (auto &entry : index) {
    sort(entry.second.begin(), entry.second.end());

    entry.second.erase(unique(entry.second.begin(), entry.second.end()),
                       entry.second.end());
  }
}

vector<int> InvertedIndex::search(string keyword) const {
  keyword = toLower(keyword);

  auto it = index.find(keyword);

  if (it != index.end()) {
    cout << it->second.size();
    return it->second;
  }

  return {};
}

vector<int> InvertedIndex::searchMultiple(string query) {
  string q = toLower(query);
  stringstream ss(q);
  string word;
  vector<vector<int>> res;

  while (ss >> word) {
    auto p = index.find(word);

    if (p == index.end())
      return {};

    res.push_back(p->second);
  }

  if (res.empty())
    return {};

  vector<int> ans = res[0];
  for (size_t i = 1; i < res.size(); i++) {
    vector<int> temp;

    set_intersection(ans.begin(), ans.end(), res[i].begin(), res[i].end(),
                     back_inserter(temp));

    ans = temp;

    // Early exit
    if (ans.empty())
      return {};
  }

  return ans;
}
