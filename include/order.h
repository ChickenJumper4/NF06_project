#ifndef ESHOP_ORDER_H
#define ESHOP_ORDER_H

#include <stddef.h>


typedef struct Order {
int id;
char address[100];
float total;
int priority; // 1 = hight, 2 = normal
struct Order* next;
} Order;

void enqueue(int id, const char *adress, float total, int priority, Order **head);
Order dequeue(Order **head);

#endif