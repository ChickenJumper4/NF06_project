#include <stdio.h>
#include "product.h"

int update_stock(Product *product, int quantity){
    if ((*product).stock == -1){
        return 0;
    }
    else if ((*product).stock >= quantity){
        (*product).stock -= quantity;
        return 0;
    }
    else{
        return 1;
    }
}