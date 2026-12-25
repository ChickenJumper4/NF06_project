#include <stdio.h>
#include "product.h"
#include "csv_utils.h"

#define NB_PRODUCT 16

int main(){
    Product product_list[NB_PRODUCT];
    read_csv("inventory/stock.csv", product_list, NB_PRODUCT);

    for (int i=0; i<16; i++){
        printf("%s, %s, %d, %d \n",
            product_list[i].category,
            product_list[i].name,
            product_list[i].price,
            product_list[i].stock);
    }
    
    printf("Output code : 0");
    return 0;
}