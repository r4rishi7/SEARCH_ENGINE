#include "PositionalIndex.h"
#include <algorithm>
using namespace std;

string PositionalIndex::toLower(string s) {
  transform(s.begin(), s.end(), s.begin(), ::tolower);
  return s;
}

void PositionalIndex::insertPositional(const string &word, int productId,
                                       int position) {
  index[toLower(word)][productId].push_back(position);
}

const unordered_map<int, vector<int>> *
PositionalIndex::getPositions(const string &word) const {
  string lower = word;
  transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
  auto it = index.find(lower);
  if (it != index.end())
    return &it->second;
  return nullptr;
}

vector<int> PositionalIndex::searchPhrase(const vector<string> &tokens) const {
  if (tokens.empty())
    return {};

  // Step 1 – seed candidates from the first token
  const auto *firstMap = getPositions(tokens[0]);
  if (!firstMap)
    return {};

  // candidates[pid] = list of valid start positions of tokens[0]
  unordered_map<int, vector<int>> candidates = *firstMap;

  // Step 2 – refine candidates token by token
  for (int i = 1; i < static_cast<int>(tokens.size()); ++i) {
    const auto *nextMap = getPositions(tokens[i]);
    if (!nextMap)
      return {}; // token not in index at all

    unordered_map<int, vector<int>> newCandidates;
    newCandidates.reserve(candidates.size());

    for (const auto &[pid, startPositions] : candidates) {
      auto it = nextMap->find(pid);
      if (it == nextMap->end())
        continue; // product doesn't contain this token

      const vector<int> &nextPos = it->second; // sorted (natural insert order)

      vector<int> validStarts;
      for (int startPos : startPositions) {
        int required = startPos + i;
        // Binary search — nextPos is sorted
        if (binary_search(nextPos.begin(), nextPos.end(), required)) {
          validStarts.push_back(startPos);
        }
      }

      if (!validStarts.empty()) {
        newCandidates[pid] = move(validStarts);
      }
    }

    candidates = move(newCandidates);
    if (candidates.empty())
      return {};
  }

  // Step 3 – extract and sort matching product IDs
  vector<int> result;
  result.reserve(candidates.size());
  for (const auto &[pid, _] : candidates) {
    result.push_back(pid);
  }
  sort(result.begin(), result.end());
  return result;
}
