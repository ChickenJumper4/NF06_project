#ifndef ESHOP_PRODUCT_H
#define ESHOP_PRODUCT_H


#define MAX_NAME 64

typedef struct {
    char category[MAX_NAME];
    char name[MAX_NAME];
    float price;
    int stock;
} Product;

int update_stock(Product *product, int quantity);
int enough_stock(Product *product, int quantity);


#endif