#include "Fuzzy_search.h"
#include "../UTILITIES/Tokenizer.h"
#include <algorithm>
#include <climits>
#include <vector>
using namespace std;

int FuzzySearch::editDistance(const string &a, const string &b) {
  int n = a.size();
  int m = b.size();

  vector<vector<int>> dp(n + 1, vector<int>(m + 1));
  for (int i = 0; i <= n; i++)
    dp[i][m] = n - i;

  for (int j = 0; j <= m; j++)
    dp[n][j] = m - j;
  for (int i = n; i >= 0; i--) {
    for (int j = m; j >= 0; j--) {
      if (i == n) {
        dp[i][j] = m - j;
        continue;
      }
      if (j == m) {
        dp[i][j] = n - i;
        continue;
      }
      if (a[i] == b[j]) {
        dp[i][j] = dp[i + 1][j + 1];
      } else {
        dp[i][j] = 1 + min({dp[i + 1][j + 1], dp[i + 1][j], dp[i][j + 1]});
      }
    }
  }
  return dp[0][0];
}

string FuzzySearch::getClosestWord(const string &query,
                                   const unordered_set<string> &dictionary) {
  string q1 = Tokenizer::toLower(query);
  int bestDistance = INT_MAX;
  string bestWord;
  for (const string &word : dictionary) {
    string w1 = Tokenizer::toLower(word);
    if (abs((int)query.size() - (int)word.size()) > 2)
      continue;
    int distance = editDistance(q1, w1);
    if (distance == 0)
      return word;
    if (distance < bestDistance) {
      bestDistance = distance;
      bestWord = word;
    }
  }
  if (bestDistance <= 2)
    return bestWord;
  else
    return "";
}