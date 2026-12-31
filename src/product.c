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
int enough_stock(Product *product, int quantity){ //renvoie 1 si la quantité est disponible, 0 sinon
    if ((*product).stock == -1){
        return 1;
    }
    else if ((*product).stock >= quantity){
        return 1;
    }
    else{
        return 0;
    }
}