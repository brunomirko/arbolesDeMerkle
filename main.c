#include "merkle.h"
#include <string.h>

static int fallos = 0;

static void check(const char *nombre, bool ok) {
    printf("[%s] %s\n", ok ? "PASS" : "FAIL", nombre);
    if (!ok) fallos++;
}

int main(void) {
    // ---------- Datos ----------
    char *d1[] = { "hola" };
    char *d2[] = { "hola", "mundo" };
    char *d3[] = { "a", "b", "c" };
    char *d4[] = { "a", "b", "c", "d" };
    char *d5[] = { "uno", "dos", "tres", "cuatro", "cinco" };

    MerkleTree *t0 = merkle_tree_create(NULL, 0);
    MerkleTree *t1 = merkle_tree_create(d1, 1);
    MerkleTree *t2 = merkle_tree_create(d2, 2);
    MerkleTree *t3 = merkle_tree_create(d3, 3);
    MerkleTree *t4 = merkle_tree_create(d4, 4);
    MerkleTree *t5 = merkle_tree_create(d5, 5);

    // ---------- Demostración ----------
    printf("=== Demostracion ===\n");
    printf("vacia : %s\n", merkle_tree_get_root(t0));
    printf("1 hoja: %s\n", merkle_tree_get_root(t1));
    printf("2 hojas: %s\n", merkle_tree_get_root(t2));
    printf("3 hojas: %s\n", merkle_tree_get_root(t3));
    printf("4 hojas: %s\n", merkle_tree_get_root(t4));
    printf("5 hojas: %s\n", merkle_tree_get_root(t5));

    printf("\n=== Bateria de pruebas ===\n");

    // raíces: strcmp() == 0
    check("raiz lista vacia", strcmp(merkle_tree_get_root(t0), "0000000000000000") == 0);
    check("raiz 1 hoja",      strcmp(merkle_tree_get_root(t1), "4029fbcc7e6d3137") == 0);
    check("raiz 2 hojas",     strcmp(merkle_tree_get_root(t2), "c821a0912885c0fa") == 0);
    check("raiz 3 hojas",      strcmp(merkle_tree_get_root(t3), "8905c7390e356b8c") == 0);
    check("raiz 4 hojas",     strcmp(merkle_tree_get_root(t4), "856c5de6b01eb27c") == 0);
    check("raiz 5 hojas",   strcmp(merkle_tree_get_root(t5), "a693818c166d5a1f") == 0);

    // entradas inválidas: puntero == NULL
    check("create(NULL,3) devuelve NULL", merkle_tree_create(NULL, 3) == NULL);
    check("get_root(NULL) devuelve NULL", merkle_tree_get_root(NULL) == NULL);
    check("get_proof indice invalido",    merkle_tree_get_proof(t3, 3) == NULL);
    check("get_proof de arbol NULL",      merkle_tree_get_proof(NULL, 0) == NULL);

    //largos de prueba: p->length == n
    MerkleProof *p1 = merkle_tree_get_proof(t1, 0);
    check("proof 1 hoja: length 0", p1 != NULL && p1->length == 0);

    MerkleProof *p2 = merkle_tree_get_proof(t3, 2);
    check("proof 3 hojas: length 2", p2 != NULL && p2->length == 2);

    // verify: == true o == false
    check("verify positivo (B.6)",
          verify_proof(t3->levels[0][2]->hash, p2, merkle_tree_get_root(t3)) == true);
    check("verify hoja ajena -> false",
          verify_proof(t3->levels[0][0]->hash, p2, merkle_tree_get_root(t3)) == false);
    check("verify raiz alterada -> false",
          verify_proof(t3->levels[0][2]->hash, p2, "0000000000000000") == false);
    check("verify NULL -> false",
          verify_proof(NULL, p2, merkle_tree_get_root(t3)) == false);

    // ---------- Free ----------
    merkle_proof_free(p1);
    merkle_proof_free(p2);
    merkle_tree_free(t0);
    merkle_tree_free(t1);
    merkle_tree_free(t2);
    merkle_tree_free(t3);
    merkle_tree_free(t4);
    merkle_tree_free(t5);

    // ---------- Resultados ----------
    printf("\nResultado: %d tests fallidos\n", fallos);
    return fallos == 0 ? 0 : 1;
}
