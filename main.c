#include "merkle.h"

int main(void) {
    MerkleTree *t0 = merkle_tree_create(NULL, 0);
    printf("vacia : %s\n", t0->root->hash);

    char *datos[] = { "hola" };
    MerkleTree *t1 = merkle_tree_create(datos, 1);
    printf("1 hoja: %s\n", t1->root->hash);
    return 0;
}
