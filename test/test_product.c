#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <product.h>

static void test_update_stock_normal(void){
    Product p = {"Electronique", "Clavier", 25, 10};
    int result = update_stock(&p, 3);
    assert(result == 0);
    assert(p.stock == 7);
}

static void test_update_stock_infinite(void){
    Product p = {"Electronique", "Transistor", 0.001, -1};
    int result = update_stock(&p, 1000);
    assert(result == 0);
    assert(p.stock = -1);
}

static void test_update_stock_insufficient(void){
    Product p = {"Electronique", "RAM", 1000, 0};
    int result = update_stock(&p, 1);
    assert(result == 1);
    assert(p.stock == 0);
}

int main(void){
    test_update_stock_normal();
    test_update_stock_infinite();
    test_update_stock_insufficient();
    printf("All stock tests are OK.\n");

    return 0;
}