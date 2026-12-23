#ifndef ESHOP_CSV_UTILS_H
#define ESHOP_CSV_UTILS_H

#include "product.h"

int read_csv(const char *path, Product *product_list, int max_products);

#endif