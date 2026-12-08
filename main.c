#include "merkle.h"

int main(void) {
    char *d5[] = { "uno", "dos", "tres", "cuatro", "cinco" };
    MerkleTree *t5 = merkle_tree_create(d5, 5);
    printf("5 hoja: %s\n", merkle_tree_get_root(t5));
    printf("NULL   : %p\n", (void *) merkle_tree_get_root(NULL));

    char *d3[] = { "a", "b", "c" };
    MerkleTree *t3 = merkle_tree_create(d3, 3);

    for (size_t idx = 0; idx < 3; idx++) {
        MerkleProof *p = merkle_tree_get_proof(t3, idx);
        printf("idx %zu (length=%zu): ", idx, p->length);
        for (size_t i = 0; i < p->length; i++)
            printf("[%s, is_left=%d] ", p->steps[i].hash, p->steps[i].is_left);
        printf("\n");
        merkle_proof_free(p);
    }

    char *d1[] = { "hola" };
    MerkleTree *t1 = merkle_tree_create(d1, 1);

    printf("fuera de rango: %p\n", (void *) merkle_tree_get_proof(t3, 3));
    MerkleProof *p1 = merkle_tree_get_proof(t1, 0);
    printf("1 hoja length: %zu\n", p1->length);
    merkle_proof_free(p1);

    MerkleProof *p2 = merkle_tree_get_proof(t3, 2);
    printf("correcta  : %d\n", verify_proof(t3->levels[0][2]->hash, p2, merkle_tree_get_root(t3)));
    printf("hoja ajena: %d\n", verify_proof(t3->levels[0][0]->hash, p2, merkle_tree_get_root(t3)));
    printf("raiz falsa: %d\n", verify_proof(t3->levels[0][2]->hash, p2, "0000000000000000"));
    printf("NULL      : %d\n", verify_proof(NULL, p2, merkle_tree_get_root(t3)));

    merkle_proof_free(p2);
    merkle_tree_free(t1);
    merkle_tree_free(t3);
    merkle_tree_free(t5);
    return 0;
}
