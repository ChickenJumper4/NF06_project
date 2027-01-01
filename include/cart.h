#ifndef CART_H
#define CART_H

typedef struct CartItem {
    char name[64];
    int quantity;
    float price;
    struct CartItem *next;
} CartItem;

void add_item_to_cart(const char *name, int quantity, float price, CartItem **head);

#endif