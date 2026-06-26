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
    cout << "3. Exit" << endl;
    cout << "Select an option: ";

    int choice;

    if (!(cin >> choice)) {
      cin.clear();
      cin.ignore(10000, '\n');
      continue;
    }

    if (choice == 3)
      break;

    if (choice == 1) {

      cout << "Enter keyword(s): ";
      string query;
      cin.ignore();
      getline(cin, query);

      // ===========================
      // Benchmark Keyword Search
      // ===========================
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

    else if (choice == 2) {

      cout << "Enter prefix: ";
      string prefix;
      cin >> prefix;

      // ===========================
      // Benchmark Autocomplete
      // ===========================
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

    else {
      cout << "Invalid choice. Please try again." << endl;
    }
  }

  return 0;
}