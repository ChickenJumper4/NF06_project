#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "product.h"

#define NB_PRODUCT 16

int main(){
    FILE *file = fopen("inventory/stock.csv", "r");
    if (file == NULL) {
        perror("Erreur d'ouverture du fichier");
        return 1;
    }

    char category[64];
    char name[64];
    float price;
    int stock;
    Product product_list[NB_PRODUCT];
    
    int i=0;
    while ((feof(file)==0)&&(i<NB_PRODUCT)){
        fscanf(file, " %63[^,],%63[^,],%f,%d", category, name, &price, &stock);
        strncpy(product_list[i].category, category, 64);
        strncpy(product_list[i].name, name, 64);
        product_list[i].price = price;
        product_list[i].stock = stock;

        i++;
    }

    fclose(file);
    printf("Output code : 0");
    return 0;
}