#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "product.h"
#include "csv_utils.h"
#include "cart.h"
#include "order.h"

#define NB_PRODUCT 16
int admin, choice, priority, quantity, livraison_done, running=1;
float cart_price = 0, chiffre_affaire = 0;
char delivery_point[100], product_name[64];
CartItem *head = NULL;

int main(){
    Product product_list[NB_PRODUCT];
    read_csv("inventory/stock.csv", product_list, NB_PRODUCT);
    
    while (running){
        printf("Type 0 if you are a client, 1 if you are an admin, 2 if you want to exit : ");
        scanf("%d", &admin);
        if (admin == 0){ // mode client
            while (running){
                printf("Type 1 to see products categories,\n"
                    "Type 2 to see products,\n"
                    "Type 3 to add an item to your cart,\n"
                    "Type 4 to see the price of your cart,\n"
                    "Type 5 to set a priority to the order,\n"
                    "Type 6 to set a delivery point,\n"
                    "Type 7 to validate your order, \n"
                    "Type 8 to exit : ");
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
                        printf("%s, %s, %f, %d \n",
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
                                add_item_to_cart(product_list[i].name, quantity, product_list[i].price, &head);
                                cart_price += product_list[i].price * quantity;
                            }
                            else{ // pas assez de stock
                                printf("Not enough stock.\n");
                            }
                            break;
                        }                    
                    }
                }
                else if (choice == 4){
                    printf("Total price of your cart: %f\n", cart_price);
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
                    enqueue(1, delivery_point, cart_price, priority, NULL); // order
                    while (head->next != NULL) {
                        for (int i = 0; i < NB_PRODUCT; i++) {
                            if (strcmp(product_list[i].name, head->name) == 0) {
                                update_stock(&product_list[i], head->quantity);
                                chiffre_affaire += product_list[i].price * head->quantity;
                                livraison_done += 1;
                                break;
                            }
                        }
                        CartItem *temp = head;
                        head = head->next;
                        free(temp); // Free the memory of the current cart item
                    }
                }
                else if (choice == 8){ // exit client mode
                    while (head != NULL) {
                        CartItem *temp = head;
                        head = head->next;
                        free(temp); // Free the memory of the current cart item
                    }
                    break;
                }
            }
        }
        
        else if (admin == 1){ // mode admin
            printf("Press 1 to see the total revenue, 2 to see the number of deliveries done, 3 to traiterles livraisons, 4 to exit : ");
            scanf("%d", &choice);
            while (running){
                if (choice == 1){ // voir le chiffre d'affaire
                    printf("Total revenue: %f\n", chiffre_affaire);
                }
                else if (choice == 2){ // voir le nombre de livraisons faites
                    printf("Number of deliveries done: %d\n", livraison_done);
                }
                else if (choice == 3){ // traiter les livraisons
                    printf("Processing deliveries...\n");
                    // Code to process deliveries goes here
                }
                else if (choice == 4){ // exit admin mode
                    break;
                }
            }
        }
        else if (admin == 2){ // fermer le programme
            printf("Exiting the program.\n");
            running = 0;
        }
    }

    return 0;
}