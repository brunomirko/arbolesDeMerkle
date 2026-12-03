#include "merkle.h"
#include <stdint.h>
#include <string.h>


// O(L) L = longitud de la cadena
char * hash_data ( const char * data ) {
    uint64_t hash = 14695981039346656037ULL ;
    for ( const unsigned char * p = ( const unsigned char *) data ; * p ; p ++) {
    hash ^= * p ;
    hash *= 1099511628211ULL ;
    }
    char * result = ( char *) malloc (17 * sizeof ( char ) ) ;
    snprintf ( result , 17 , "%016llx",(unsigned long long) hash ) ;
    return result ;
}

//  Crea un nodo que pasa a tener el hash de malloc
//  O(1)
static MerkleNode *new_node(char *hash) {
    MerkleNode *nodo = malloc(sizeof(MerkleNode));
    if (nodo == NULL) return NULL;
    nodo->hash = hash;
    nodo->left = NULL;
    nodo->right = NULL;
    return nodo;
}

// Construye el árbol con los datos originales.
// O(count x L)
// Las hojas hashean L y los niveles son O(count) porque los hashes tienen longitud fija
MerkleTree *merkle_tree_create(char **data, size_t count) {
    MerkleTree *tree = malloc(sizeof(MerkleTree));
    if (tree == NULL) return NULL;

    // Caso de lista vacía
    if (count == 0) {
        char *cero = malloc(17);
        strcpy(cero, "0000000000000000");
        MerkleNode *root = new_node(cero);

        tree->root = root;
        tree->num_leaves = 0;
        tree->height = 0;
        tree->level_sizes = malloc(sizeof(size_t) * 1);
        tree->level_sizes[0] = 1;
        tree->levels = malloc(sizeof(MerkleNode **) * 1);
        tree->levels[0] = malloc(sizeof(MerkleNode *) * 1);
        tree->levels[0][0] = root;
        return tree;
    }

    if (data == NULL) {
        free(tree);
        return NULL;
    }

    // Crear hojas
    tree->num_leaves = count;
    tree->height = 0;

    tree->level_sizes = malloc(sizeof(size_t) * 1);
    tree->level_sizes[0] = count;

    tree->levels   = malloc(sizeof(MerkleNode **) * 1);
    tree->levels[0] = malloc(sizeof(MerkleNode *) * count);
    for (size_t i = 0; i < count; i++) {
        char *h = hash_data(data[i]);
        tree->levels[0][i] = new_node(h);
    }

    if (count == 1) tree->root = tree->levels[0][0];
    else tree->root = NULL;

    // --- Paso 2: subir nivel por nivel (B.2 líneas 28-53) ---
    // MIENTRAS nivel_actual tenga > 1 nodo:
    //   siguiente_nivel = []
    //   mientras i < tam:
    //     left = actual[i]
    //     si hay siguiente: right = actual[i+1]
    //     sino: right = new_node(COPIA del hash de left)   ← trampa 3
    //     concatenado = left->hash + right->hash  (malloc para strlen+strlen+1)
    //     padre = new_node(hash_data(concatenado))  ← ¿y quién libera concatenado?
    //     padre->left = right... (los dos)
    //     agregar padre; i += 2
    //   agregar siguiente_nivel a levels (¿realloc?)
    //
    // --- Final: root, levels, height = num_niveles - 1, num_leaves, level_sizes ---

    return tree;
}
