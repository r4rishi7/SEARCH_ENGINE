#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <unordered_map>
#include <vector>


using namespace std;

class TrieNode {
public:
  unordered_map<char, TrieNode *> children;

  bool isEnd;

  vector<int> productIDs;

  TrieNode();
};

class Trie {
private:
  TrieNode *root;

  string toLower(string s);

public:
  Trie();

  // Insert a word along with its product ID
  void insert(const string &word, int productID);

  // Return all product IDs matching the prefix
  vector<int> autocomplete(const string &prefix);

  // Check if a prefix exists
  bool startsWith(const string &prefix);

  // Check if an exact word exists
  bool search(const string &word);
};

#endif