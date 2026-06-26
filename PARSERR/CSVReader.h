#ifndef CSVREADER_H
#define CSVREADER_H

#include "../DATABASE/ProductDatabase.h"
#include <string>

using namespace std;

class CSVReader {
public:
  ProductDatabase loadProducts(const string &filename);
};

#endif