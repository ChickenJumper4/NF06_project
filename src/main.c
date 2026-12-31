#include <stdio.h>
#include "product.h"
#include "csv_utils.h"
#include "cart.h"

#define NB_PRODUCT 16
int admin, choice,priority, quantity, price;
char delivery_point[100], product_name[64];
CartItem *head = NULL;
int main(){
    Product product_list[NB_PRODUCT];
    read_csv("inventory/stock.csv", product_list, NB_PRODUCT);
    
    printf("Output code : 0");
    return 0;

    printf("Type 0 if you are a client, 1 if you are an admin, 2 if you want to exit : ");
    scanf("%d", &admin);
    if (admin == 0){ // mode client
        printf("Type 1 to see products categories,\nType 2 to see products,\nType 3 to add an item to your cart,\nType 4 to see the price of your cart,\nType 5 to set a priority to the order,\nType 6 to set a delivery point,\nType 7 to validate your order : ");
        scanf("%d", &choice);
        if (choice == 1){ // see products categories
            printf("Categories : \n");
            for (int i=0; i<16; i++){
                printf("%s \n", product_list[i].category);
            }
        }
        else if (choice == 2){// see products
            printf("Products : \n");
            for (int i=0; i<16; i++){
                printf("%s, %s, %d, %d \n",
                    product_list[i].category,
                    product_list[i].name,
                    product_list[i].price,
                    product_list[i].stock);
            }
        }
        else if (choice == 3){ // add an item to the cart
            printf ("Please enter the name of the product you want to add to your cart : \n");
            scanf("%s", product_name);
            for (int i=0; i<16; i++){
                if (strcmp(product_list[i].name, product_name) == 0){ //compare les deux chaines de caracteres
                    printf("Please enter the quantity you want to add to your cart : \n");
                    scanf("%d", &quantity);
                    if (enough_stock(&product_list[i], quantity) == 1){ //verifie si la quantité est disponible
                        if (head==NULL){ //verifie si le panier est vide
                            head = malloc(sizeof(CartItem));
                            if (head == NULL) {
                                printf("Memory allocation failed.\n");
                                return 1;
                            }
                            strcpy(head->name, product_list[i].name); //copie le nom du produit dans le panier
                            head->quantity = quantity;
                            head->price = product_list[i].price;
                            head->next = NULL;
                        }
                        else{ // Panier pas vide
                            CartItem *new_item = malloc(sizeof(CartItem));
                            if (new_item == NULL) {
                                printf("Memory allocation failed.\n");
                                return 1;
                            }
                            strcpy(new_item->name, product_list[i].name); //copie le nom du produit dans le panier
                            new_item->quantity = quantity;
                            new_item->price = product_list[i].price;
                            new_item->next = head;
                            head = new_item;
                        }
                        printf("Product added to your cart.\n");
                        price += product_list[i].price * quantity;
                    }
                    else{ // pas assez de stock
                        printf("Not enough stock.\n");
                    }
                            return 1;
                    }                    
                }
            }
        }
        else if (choice == 4){
            printf("Total price of your cart: %d\n", price);
        }
        else if (choice == 5){
            printf("Set order priority : \n");
            scanf("%d", &priority);
        }
        else if (choice == 6){
            printf("Please enter your delivery point : \n");
            scanf("%s", delivery_point);
        }
        else if (choice == 7){
            enqueue(1, delivery_point, price, priority, NULL); // Example order
            while (head->next != NULL) {
                for (int i = 0; i < NB_PRODUCT; i++) {
                    if (strcmp(product_list[i].name, head->name) == 0) {
                        update_stock(&product_list[i], head->quantity);
                        break;
                    }
                }
                CartItem *temp = head;
                head = head->next;
                free(temp); // Free the memory of the current cart item
            }
        }
       
    else if (admin == 1){ // mode admin
        printf("Put the choice");
        scanf("%d", &choice);
    }
    else if (admin == 2){ // fermer le programme
        printf("Exiting the program.\n");
        return 0;
    }
}