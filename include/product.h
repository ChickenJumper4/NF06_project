#ifndef ESHOP_STOCK_H
#define ESHOP_STOCK_H

#include <stddef.h>

#define MAX_NAME 64

typedef struct {
    char category[MAX_NAME];
    char name[MAX_NAME];
    int price;
    int stock;
} Product;

int update_stock(Product *product, int quantity);
#endif