#ifndef TOKENIZER_H
#define TOKENIZER_H

#include <string>
#include <vector>
#include <unordered_set>

using namespace std;

class Tokenizer {
public:
  static string toLower(string s);
  static vector<string> tokenize(const string& text);
  static vector<string> tokenizeUnique(const string& text);
};

#endif
