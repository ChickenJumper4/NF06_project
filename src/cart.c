#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cart.h"

void add_item_to_cart(const char *name, int quantity, float price, CartItem **head) {
    if (head == NULL || name == NULL) {
        return;
    }

    CartItem *new_item = malloc(sizeof(*new_item));
    if (new_item == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    strncpy(new_item->name, name, sizeof(new_item->name) - 1);
    new_item->name[sizeof(new_item->name) - 1] = '\0';
    new_item->quantity = quantity;
    new_item->price = price;

    new_item->next = *head;
    *head = new_item;

    printf("Product added to your cart.\n");
}