#include <stdio.h>
#include "product.h"

int read_csv(const char *path, Product *product_list, int max_products) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        perror("Erreur d'ouverture du fichier");
        return 1;
    }

    char category[64];
    char name[64];
    float price;
    int stock;

    int i = 0;
    while (i < max_products && fscanf(file, " %63[^,],%63[^,],%f,%d",
        category, name, &price, &stock) == 4) {

        snprintf(product_list[i].category, sizeof(product_list[i].category), "%s", category);
        snprintf(product_list[i].name, sizeof(product_list[i].name), "%s", name);
        product_list[i].price = price;
        product_list[i].stock = stock;
        i++;
   
    }

    fclose(file);
    return 0;
}