#include "ProductDatabase.h"
#include <unordered_map>
using namespace std;

void ProductDatabase::addProduct(Product p) { products[p.id] = p; }

Product ProductDatabase::getProduct(int id) { return products[id]; }

bool ProductDatabase::exists(int id) {
  return products.find(id) != products.end();
}

int ProductDatabase::size() { return products.size(); }

unordered_map<int, Product> &ProductDatabase::getAllProducts() {
  return products;
}