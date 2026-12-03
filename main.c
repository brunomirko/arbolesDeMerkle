#include "merkle.h"

int main(void) {
    MerkleTree *t0 = merkle_tree_create(NULL, 0);
    printf("vacia : %s\n", t0->root->hash);

    char *d1[] = { "hola" };
    printf("1 hoja: %s\n", merkle_tree_create(d1, 1)->root->hash);

    char *d2[] = { "hola", "mundo" };
    printf("2 hoja: %s\n", merkle_tree_create(d2, 2)->root->hash);

    char *d3[] = { "a", "b", "c" };
    printf("3 hoja: %s\n", merkle_tree_create(d3, 3)->root->hash);

    char *d4[] = { "a", "b", "c", "d" };
    printf("4 hoja: %s\n", merkle_tree_create(d4, 4)->root->hash);

    char *d5[] = { "uno", "dos", "tres", "cuatro", "cinco" };
    printf("5 hoja: %s\n", merkle_tree_create(d5, 5)->root->hash);
    return 0;
}
