#include "merkle.h"
#include <string.h>

static int fallos = 0;

// Imprime la raíz del árbol y libera la copia de get_root.
static void mostrar_raiz(const char *etiqueta, MerkleTree *t) {
    char *r = merkle_tree_get_root(t);
    printf("%s: %s\n", etiqueta, r);
    free(r);
}

// Comparo la raíz copiada con el valor esperado y libero la copia
static bool raiz_igual(MerkleTree *t, const char *esperado) {
    char *r = merkle_tree_get_root(t);
    bool ok = (r != NULL) && (strcmp(r, esperado) == 0);
    free(r);
    return ok;
}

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
    mostrar_raiz("vacia", t0);
    mostrar_raiz("1 hoja", t1);
    mostrar_raiz("2 hojas", t2);
    mostrar_raiz("3 hojas", t3);
    mostrar_raiz("4 hojas", t4);
    mostrar_raiz("5 hojas", t5);

    printf("\n=== Bateria de pruebas ===\n");

    // raíces usando raiz_igual
    check("raiz lista vacia", raiz_igual(t0, "0000000000000000"));
    check("raiz 1 hoja", raiz_igual(t1, "4029fbcc7e6d3137"));
    check("raiz 2 hojas", raiz_igual(t2, "c821a0912885c0fa"));
    check("raiz 3 hojas", raiz_igual(t3, "8905c7390e356b8c"));
    check("raiz 4 hojas", raiz_igual(t4, "856c5de6b01eb27c"));
    check("raiz 5 hojas", raiz_igual(t5, "a693818c166d5a1f"));

    // entradas inválidas: puntero == NULL
    check("create(NULL,3) devuelve NULL", merkle_tree_create(NULL, 3) == NULL);
    check("get_root(NULL) devuelve NULL", merkle_tree_get_root(NULL) == NULL);
    check("get_proof indice invalido", merkle_tree_get_proof(t3, 3) == NULL);
    check("get_proof de arbol NULL", merkle_tree_get_proof(NULL, 0) == NULL);

    //largos de prueba: p->length == n
    MerkleProof *p1 = merkle_tree_get_proof(t1, 0);
    check("proof 1 hoja: length 0", p1 != NULL && p1->length == 0);

    MerkleProof *p2 = merkle_tree_get_proof(t3, 2);
    check("proof 3 hojas: length 2", p2 != NULL && p2->length == 2);

    // verify: == true o == false
    char *raiz3 = merkle_tree_get_root(t3);
    check("verify positivo (B.6)", verify_proof(t3->levels[0][2]->hash, p2, raiz3) == true);
    check("verify hoja ajena -> false", verify_proof(t3->levels[0][0]->hash, p2, raiz3) == false);
    check("verify raiz alterada -> false", verify_proof(t3->levels[0][2]->hash, p2, "0000000000000000") == false);
    check("verify NULL -> false", verify_proof(NULL, p2, raiz3) == false);
    free(raiz3);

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
