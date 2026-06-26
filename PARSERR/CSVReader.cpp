#include "CSVReader.h"
#include "../DATABASE/ProductDatabase.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

ProductDatabase CSVReader::loadProducts(const string &filename) {
  ProductDatabase database;

  ifstream file(filename);

  if (!file.is_open()) {
    cout << "Unable to open file!" << endl;
    return database;
  }

  string line;

  // Skip header
  getline(file, line);
  cout << "Header: " << line << endl;

  while (getline(file, line)) {
    if (line.empty())
      continue;

    vector<string> tokens;
    string current = "";
    bool inQuotes = false;
    for (size_t i = 0; i < line.length(); ++i) {
      char c = line[i];
      if (c == '\"') {
        inQuotes = !inQuotes;
      } else if (c == ',' && !inQuotes) {
        tokens.push_back(current);
        current = "";
      } else {
        current += c;
      }
    }
    tokens.push_back(current);

    if (tokens.size() < 8)
      continue;

    Product p;

    try {
      p.id = stoi(tokens[0]);
    } catch (...) {
      continue;
    }

    p.name = tokens[1];
    p.category = tokens[2];
    p.brand = tokens[3];

    try {
      p.mrp = stod(tokens[4]);
    } catch (...) {
      p.mrp = 0;
    }

    try {
      p.price = stod(tokens[5]);
    } catch (...) {
      p.price = 0;
    }

    p.offer = tokens[6];

    string stock = tokens[7];
    transform(stock.begin(), stock.end(), stock.begin(), ::tolower);
    p.inStock = (stock == "yes");

    database.addProduct(p);
  }

  file.close();

  return database;
}