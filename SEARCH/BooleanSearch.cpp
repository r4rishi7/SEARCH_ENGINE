#include "BooleanSearch.h"
#include <algorithm>
#include <iostream>
#include <sstream>
using namespace std;

string BooleanSearch::toLower(string s) {
  transform(s.begin(), s.end(), s.begin(), ::tolower);
  return s;
}

bool BooleanSearch::isKeyword(const string &tok) {
  return tok == "and" || tok == "or" || tok == "not";
}

vector<int> BooleanSearch::setIntersect(const vector<int> &a,
                                        const vector<int> &b) {
  vector<int> result;
  set_intersection(a.begin(), a.end(), b.begin(), b.end(),
                   back_inserter(result));
  return result;
}

vector<int> BooleanSearch::setUnion(const vector<int> &a,
                                    const vector<int> &b) {
  vector<int> result;
  set_union(a.begin(), a.end(), b.begin(), b.end(), back_inserter(result));
  return result;
}

vector<int> BooleanSearch::setDifference(const vector<int> &a,
                                         const vector<int> &b) {
  vector<int> result;
  set_difference(a.begin(), a.end(), b.begin(), b.end(), back_inserter(result));
  return result;
}

vector<int> BooleanSearch::parseTerm() {
  if (pos >= static_cast<int>(tokens.size())) {
    cerr << "[BooleanSearch] Unexpected end of query; a search term was "
            "expected.\n";
    return {};
  }

  const string &tok = tokens[pos];

  if (isKeyword(tok)) {
    cerr << "[BooleanSearch] Operator '" << tok
         << "' found where a search term was expected.\n";
    return {};
  }

  ++pos;
  return idx->search(tok);
}

// NotExpr := Term [ NOT Term ]
//   — If a NOT follows the left term, consume it and compute the difference.
vector<int> BooleanSearch::parseNot() {
  vector<int> left = parseTerm();

  if (pos < static_cast<int>(tokens.size()) && tokens[pos] == "not") {
    ++pos; // consume NOT
    vector<int> right = parseTerm();
    return setDifference(left, right);
  }

  return left;
}

// AndExpr := NotExpr ( AND NotExpr )*
vector<int> BooleanSearch::parseAnd() {
  vector<int> left = parseNot();

  while (pos < static_cast<int>(tokens.size()) && tokens[pos] == "and") {
    ++pos; // consume AND
    vector<int> right = parseNot();
    left = setIntersect(left, right);
  }

  return left;
}

// Expr := AndExpr ( OR AndExpr )*
vector<int> BooleanSearch::parseOr() {
  vector<int> left = parseAnd();

  while (pos < static_cast<int>(tokens.size()) && tokens[pos] == "or") {
    ++pos; // consume OR
    vector<int> right = parseAnd();
    left = setUnion(left, right);
  }

  return left;
}

// ---------------------------------------------------------------------------
// Public entry point
// ---------------------------------------------------------------------------

vector<int> BooleanSearch::search(const string &query,
                                  const InvertedIndex &index) {
  // Bind the index for this parse
  idx = &index;

  // Tokenize and lowercase the query
  string q = toLower(query);
  stringstream ss(q);
  string tok;
  tokens.clear();
  while (ss >> tok) {
    tokens.push_back(tok);
  }

  if (tokens.empty())
    return {};

  // Leading NOT (without a left operand) would require a full-corpus scan
  // and is explicitly unsupported.
  if (tokens[0] == "not") {
    cerr << "[BooleanSearch] A leading NOT without a left operand is not "
            "supported (it would require scanning the entire dataset).\n";
    return {};
  }

  pos = 0;
  return parseOr();
}
