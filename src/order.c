#include <stdlib.h>
#include <string.h>
#include "order.h"

void enqueue(int id, const char *address, float total, int priority, Order **head){
    Order *new_order = malloc(sizeof(Order));
    if (new_order == NULL) {
        return;
    }

    new_order->id = id;
    strncpy(new_order->address, address, sizeof(new_order->address) - 1);
    new_order->address[sizeof(new_order->address) - 1] = '\0';
    new_order->total = total;
    new_order->priority = priority;
    new_order->next = NULL;

    if (*head == NULL) {
        *head = new_order;
        return;
    }
    
    Order *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_order;
}

Order dequeue(Order **head){
    if (head == NULL || *head == NULL) {
        return (Order){.id = -1};
    }
    
    Order *to_delete = *head;
    Order value = *to_delete;
    *head = (*head)->next;
    free(to_delete);
    return value;

}