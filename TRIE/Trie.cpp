#include "Trie.h"

#include <algorithm>
#include <string>

using namespace std;

TrieNode::TrieNode() { isEnd = false; }

Trie::Trie() { root = new TrieNode(); }

string Trie::toLower(string s) {
  transform(s.begin(), s.end(), s.begin(), ::tolower);
  return s;
}

void Trie::insert(const string &word, int productID) {
  string s = toLower(word);

  TrieNode *curr = root;

  curr->productIDs.push_back(productID);

  for (char ch : s) {
    if (curr->children.find(ch) == curr->children.end()) {
      curr->children[ch] = new TrieNode();
    }

    curr = curr->children[ch];

    curr->productIDs.push_back(productID);
  }

  curr->isEnd = true;
}

bool Trie::startsWith(const string &prefix) {
  string s = toLower(prefix);

  TrieNode *curr = root;

  for (char ch : s) {
    auto it = curr->children.find(ch);

    if (it == curr->children.end())
      return false;

    curr = it->second;
  }

  return true;
}

bool Trie::search(const string &word) {
  string s = toLower(word);

  TrieNode *curr = root;

  for (char ch : s) {
    auto it = curr->children.find(ch);

    if (it == curr->children.end())
      return false;

    curr = it->second;
  }

  return curr->isEnd;
}

vector<int> Trie::autocomplete(const string &prefix) {
  string s = toLower(prefix);

  TrieNode *curr = root;

  for (char ch : s) {
    auto it = curr->children.find(ch);

    if (it == curr->children.end())
      return {};

    curr = it->second;
  }

  return curr->productIDs;
}