#ifndef PRODUCTDATABASE_H
#define PRODUCTDATABASE_H

#include "../MODELS/Product.h"
#include <unordered_map>

using namespace std;

class ProductDatabase {
private:
  unordered_map<int, Product> products;

public:
  void addProduct(Product p);

  Product getProduct(int id);

  bool exists(int id);

  int size();

  unordered_map<int, Product> &getAllProducts();
};

#endif
