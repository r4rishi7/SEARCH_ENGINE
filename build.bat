@echo off
g++ -std=c++17 -Wall -Wextra -o SearchSphere.exe ^
main.cpp ^
PARSERR/CSVReader.cpp ^
DATABASE/ProductDatabase.cpp ^
INDEX/InvertedIndex.cpp ^
INDEX/PositionalIndex.cpp ^
UTILITIES/Tokenizer.cpp ^
TRIE/Trie.cpp ^
RANKING_ENGINE/TF_IDF.cpp ^
RANKING_ENGINE/Ranker.cpp ^
SEARCH/LRUCache.cpp ^
SEARCH/BooleanSearch.cpp ^
SEARCH/Fuzzy_Search.cpp ^
SEARCH/SearchEngine.cpp > build_output.txt 2>&1

echo Exit code: %ERRORLEVEL% >> build_output.txt