#include "Tokenizer.h"
#include <algorithm>
#include <sstream>

using namespace std;

string Tokenizer::toLower(string s) {
  transform(s.begin(), s.end(), s.begin(), ::tolower);
  return s;
}

vector<string> Tokenizer::tokenize(const string& text) {
  string s = toLower(text);
  stringstream ss(s);
  string word;
  vector<string> words;
  while (ss >> word) {
    words.push_back(word);
  }
  return words;
}

vector<string> Tokenizer::tokenizeUnique(const string& text) {
  string s = toLower(text);
  stringstream ss(s);
  string word;
  vector<string> words;
  unordered_set<string> seen;
  while (ss >> word) {
    if (seen.find(word) == seen.end()) {
      words.push_back(word);
      seen.insert(word);
    }
  }
  return words;
}
