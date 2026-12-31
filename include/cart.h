#ifndef CART_H
#define CART_H

typedef struct CartItem {
    char name[64];
    int quantity;
    int price;
    struct CartItem *next;
} CartItem;

#endif