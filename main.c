#include "merkle.h"

int main(void) {
    char *d5[] = { "uno", "dos", "tres", "cuatro", "cinco" };
    MerkleTree *t5 = merkle_tree_create(d5, 5);
    printf("5 hoja: %s\n", merkle_tree_get_root(t5));
    printf("NULL   : %p\n", (void *) merkle_tree_get_root(NULL));
    return 0;
}
