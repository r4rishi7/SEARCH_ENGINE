#ifndef BOOLEANSEARCH_H
#define BOOLEANSEARCH_H

#include "../INDEX/InvertedIndex.h"
#include <string>
#include <vector>

using namespace std;
class BooleanSearch {
private:
  const InvertedIndex *idx; // set to &invertedIndex at search() entry
  vector<string> tokens;    // lowercased, space-split query tokens
  int pos;                  // current token index

  static string toLower(string s);
  static bool isKeyword(const string &tok); // true for "and"/"or"/"not"

  static vector<int> setIntersect(const vector<int> &a, const vector<int> &b);
  static vector<int> setUnion(const vector<int> &a, const vector<int> &b);
  static vector<int> setDifference(const vector<int> &a, const vector<int> &b);

  // -----------------------------------------------------------------------
  // Recursive-descent grammar
  //
  //   Expr    := AndExpr  ( OR  AndExpr  )*
  //   AndExpr := NotExpr  ( AND NotExpr  )*
  //   NotExpr := Term     [ NOT Term     ]
  //   Term    := <word>                        // looks up InvertedIndex
  // -----------------------------------------------------------------------
  vector<int> parseOr();
  vector<int> parseAnd();
  vector<int> parseNot();
  vector<int> parseTerm();

public:
  BooleanSearch() : idx(nullptr), pos(0) {}
  vector<int> search(const string &query, const InvertedIndex &index);
};

#endif
