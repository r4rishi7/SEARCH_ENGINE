#include "SEARCH/SearchEngine.h"
#include <iostream>
#include <string>

using namespace std;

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
  engine.loadData("DATASET_LAYER/formatted_amazon.csv");
  engine.buildIndices();
  cout << "Initialization complete!" << endl << endl;

  while (true) {
    cout << "==========================" << endl;
    cout << "SearchSphere" << endl;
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

    if (choice == 3) {
      break;
    }

    if (choice == 1) {
      cout << "Enter keyword(s): ";
      string query;
      cin.ignore();
      getline(cin, query);

      vector<Product> results = engine.searchKeyword(query, 10);
      if (results.empty()) {
        cout << "No results found." << endl;
      } else {
        cout << "\n--- Search Results ---" << endl;
        for (const auto &p : results) {
          displayProduct(p);
        }
      }
      cout << endl;
    } else if (choice == 2) {
      cout << "Enter prefix: ";
      string prefix;
      cin >> prefix;

      vector<Product> results = engine.searchAutocomplete(prefix);
      if (results.empty()) {
        cout << "No results found." << endl;
      } else {
        cout << "\n--- Autocomplete Matches ---" << endl;
        for (const auto &p : results) {
          displayProduct(p);
        }
      }
      cout << endl;
    } else {
      cout << "Invalid choice. Please try again." << endl;
    }
  }

  return 0;
}