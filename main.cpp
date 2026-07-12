#include "SEARCH/SearchEngine.h"
#include <chrono>
#include <iostream>
#include <string>

using namespace std;
using namespace std::chrono;

void displayProduct(const Product &p) {
  cout << "Product ID  : " << p.id << endl;
  cout << "Product Name: " << p.name << endl;
  cout << "Category    : " << p.category << endl;
  cout << "Brand       : " << p.brand << endl;
  cout << "MRP         : Rs." << p.mrp << endl;
  cout << "Price       : Rs." << p.price << endl;
  cout << "Offer       : " << p.offer << endl;
  cout << "In Stock    : " << (p.inStock ? "Yes" : "No") << endl;
  cout << "-----------------------------------" << endl;
}

int main() {

  SearchEngine engine;

  cout << "Loading products and building indices..." << endl;

  // ===========================
  // Benchmark Dataset Loading
  // ===========================
  auto loadStart = high_resolution_clock::now();

  engine.loadData("DATASET_LAYER/formatted_amazon.csv");

  auto loadEnd = high_resolution_clock::now();

  cout << "Dataset Load Time: "
       << duration_cast<milliseconds>(loadEnd - loadStart).count() << " ms"
       << endl;

  // ===========================
  // Benchmark Index Building
  // ===========================
  auto indexStart = high_resolution_clock::now();

  engine.buildIndices();

  auto indexEnd = high_resolution_clock::now();

  cout << "Index Build Time: "
       << duration_cast<milliseconds>(indexEnd - indexStart).count() << " ms"
       << endl;

  cout << "Initialization complete!" << endl << endl;

  while (true) {

    cout << "==========================" << endl;
    cout << "      SearchSphere" << endl;
    cout << "==========================" << endl;
    cout << "1. Keyword Search" << endl;
    cout << "2. Autocomplete" << endl;
    cout << "3. Boolean Search  (AND / OR / NOT)" << endl;
    cout << "4. Phrase Search   (exact phrase)" << endl;
    cout << "5. Exit" << endl;
    cout << "Select an option: ";

    int choice;

    if (!(cin >> choice)) {
      cin.clear();
      cin.ignore(10000, '\n');
      continue;
    }

    if (choice == 5)
      break;

    // ------------------------------------------------------------------
    // Option 1 — Keyword Search (unchanged)
    // ------------------------------------------------------------------
    if (choice == 1) {

      cout << "Enter keyword(s): ";
      string query;
      cin.ignore();
      getline(cin, query);

      auto searchStart = high_resolution_clock::now();

      vector<Product> results = engine.searchKeyword(query, 10);

      auto searchEnd = high_resolution_clock::now();

      cout << "\nSearch completed in "
           << duration_cast<microseconds>(searchEnd - searchStart).count()
           << " microseconds.\n\n";

      if (results.empty()) {
        cout << "No results found." << endl;
      } else {
        cout << "--- Search Results ---" << endl;
        for (const auto &p : results)
          displayProduct(p);
      }

      cout << endl;
    }

    // ------------------------------------------------------------------
    // Option 2 — Autocomplete (unchanged)
    // ------------------------------------------------------------------
    else if (choice == 2) {

      cout << "Enter prefix: ";
      string prefix;
      cin >> prefix;

      auto autoStart = high_resolution_clock::now();

      vector<Product> results = engine.searchAutocomplete(prefix);

      auto autoEnd = high_resolution_clock::now();

      cout << "\nAutocomplete completed in "
           << duration_cast<microseconds>(autoEnd - autoStart).count()
           << " microseconds.\n\n";

      if (results.empty()) {
        cout << "No results found." << endl;
      } else {
        cout << "--- Autocomplete Matches ---" << endl;
        for (const auto &p : results)
          displayProduct(p);
      }

      cout << endl;
    }

    // ------------------------------------------------------------------
    // Option 3 — Boolean Search  (Feature 1)
    // ------------------------------------------------------------------
    // Supports: AND  OR  NOT  (case-insensitive operators)
    // Examples:
    //   apple AND iphone
    //   gaming OR laptop
    //   apple NOT macbook
    //   wireless AND headphones AND sony
    // ------------------------------------------------------------------
    else if (choice == 3) {

      cout << "Enter boolean query (e.g.  apple AND iphone): ";
      string query;
      cin.ignore();
      getline(cin, query);

      auto searchStart = high_resolution_clock::now();

      vector<Product> results = engine.searchBoolean(query, 10);

      auto searchEnd = high_resolution_clock::now();

      cout << "\nBoolean search completed in "
           << duration_cast<microseconds>(searchEnd - searchStart).count()
           << " microseconds.\n\n";

      if (results.empty()) {
        cout << "No results found." << endl;
      } else {
        cout << "--- Boolean Search Results ---" << endl;
        for (const auto &p : results)
          displayProduct(p);
      }

      cout << endl;
    }

    // ------------------------------------------------------------------
    // Option 4 — Phrase Search  (Feature 2)
    // ------------------------------------------------------------------
    // Matches only products whose title contains the exact consecutive
    // phrase (positional index comparison, not substring matching).
    // Surrounding quotes are optional.
    // Examples:
    //   wireless headphones
    //   "gaming mouse"
    //   apple iphone
    // ------------------------------------------------------------------
    else if (choice == 4) {

      cout << "Enter exact phrase (quotes optional, e.g.  wireless "
              "headphones): ";
      string phrase;
      cin.ignore();
      getline(cin, phrase);

      auto searchStart = high_resolution_clock::now();

      vector<Product> results = engine.searchPhrase(phrase, 10);

      auto searchEnd = high_resolution_clock::now();

      cout << "\nPhrase search completed in "
           << duration_cast<microseconds>(searchEnd - searchStart).count()
           << " microseconds.\n\n";

      if (results.empty()) {
        cout << "No results found." << endl;
      } else {
        cout << "--- Phrase Search Results ---" << endl;
        for (const auto &p : results)
          displayProduct(p);
      }

      cout << endl;
    }

    else {
      cout << "Invalid choice. Please try again." << endl;
    }
  }

  return 0;
}