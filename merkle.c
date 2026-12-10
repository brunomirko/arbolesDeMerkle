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

    // Subir niveles O(count x L)
    MerkleNode **actual = tree->levels[0];
    size_t tam_actual = tree->level_sizes[0];
    size_t num_niveles = 1;

    while (tam_actual > 1) {
        MerkleNode **siguiente = malloc(sizeof(MerkleNode *) * ((tam_actual + 1) / 2));
        size_t tam_sig = 0;

        for (size_t i = 0; i < tam_actual; i += 2) {
            MerkleNode *left = actual[i];
            MerkleNode *right;

            if (i + 1 < tam_actual) {
                right = actual[i + 1];
            } else {
                // nodo impar uso variable auxiliar
                char *copia = malloc(strlen(left->hash) + 1);
                strcpy(copia, left->hash);
                right = new_node(copia);
            }

            // nodoizq + nododer
            char *concat = malloc(strlen(left->hash) + strlen(right->hash) + 1);
            strcpy(concat, left->hash);
            strcat(concat, right->hash);

            MerkleNode *padre = new_node(hash_data(concat));
            free(concat);

            padre->left = left;
            padre->right = right;
            siguiente[tam_sig] = padre;
            tam_sig++;
        }

        MerkleNode ***tmp_levels = realloc(tree->levels, sizeof(MerkleNode **) * (num_niveles + 1));
        if (tmp_levels == NULL) {
            fprintf(stderr, "Error: sin memoria para levels\n");
            free(siguiente);
            exit(EXIT_FAILURE);
        }
        tree->levels = tmp_levels;
        tree->levels[num_niveles] = siguiente;

        size_t *tmp_sizes = realloc(tree->level_sizes, sizeof(size_t) * (num_niveles + 1));
        if (tmp_sizes == NULL) {
            fprintf(stderr, "Error: sin memoria para level_sizes\n");
            exit(EXIT_FAILURE);
        }
        tree->level_sizes = tmp_sizes;
        tree->level_sizes[num_niveles] = tam_sig;

        actual = siguiente;
        tam_actual = tam_sig;
        num_niveles++;
    }

    tree->height = num_niveles - 1;
    tree->root = actual[0];

    return tree;
}

// Devuelve una copia del hash de la raíz, el que la llama la libera
// O(1)
char *merkle_tree_get_root(MerkleTree *tree) {
    if (tree == NULL || tree->root == NULL) return NULL;
    char *copia = malloc(strlen(tree->root->hash) + 1);
    if (copia == NULL) return NULL;
    strcpy(copia, tree->root->hash);
    return copia;
}

// O(log n) height aprox. es log2 de las hojas y cada paso O(1)
MerkleProof *merkle_tree_get_proof(MerkleTree *tree, size_t index) {
    if (tree == NULL) return NULL;
    if (index >= tree->num_leaves) return NULL;

    MerkleProof *proof = malloc(sizeof(MerkleProof));
    proof->length = tree->height;
    proof->steps = NULL;
    if (tree->height > 0)
        proof->steps = malloc(sizeof(ProofStep) * tree->height);

    size_t idx = index;
    for (size_t nivel = 0; nivel < tree->height; nivel++) {
        MerkleNode **nodos = tree->levels[nivel];
        size_t tam = tree->level_sizes[nivel];
        char *hash_hermano;
        int es_izquierda;

        if (idx % 2 == 0) {
            if (idx + 1 < tam)                  // izquierdo
                hash_hermano = nodos[idx+1]->hash;
            else
                hash_hermano = nodos[idx]->hash;  // último impar nosotros mismos
            es_izquierda = 0;
        } else {                                   // derecho
            hash_hermano = nodos[idx-1]->hash;
            es_izquierda = 1;
        }

        // uso una copia para usar sus hashes
        proof->steps[nivel].hash = malloc(strlen(hash_hermano) + 1);
        strcpy(proof->steps[nivel].hash, hash_hermano);
        proof->steps[nivel].is_left = es_izquierda;

        idx /= 2;                          // subo al padre
    }
    return proof;
}


// Con la hoja arma la raíz y la compara con la original
// O(log n) — height pasos. Cada paso procesa siempre 32 caracteres, sin importar cuántas hojas haya
bool verify_proof(const char *leaf_hash, MerkleProof *proof, const char *root) {
    if (leaf_hash == NULL || proof == NULL || root == NULL) return false;

    char *actual = malloc(strlen(leaf_hash) + 1);
    strcpy(actual, leaf_hash);

    for (size_t i = 0; i < proof->length; i++) {
        char *concat = malloc(strlen(actual) + strlen(proof->steps[i].hash) + 1);

        if (proof->steps[i].is_left) {
            // izquierda
            strcpy(concat, proof->steps[i].hash);
            strcat(concat, actual);
        } else {
            // derecha
            strcpy(concat, actual);
            strcat(concat, proof->steps[i].hash);
        }

        char *nuevo = hash_data(concat);
        free(concat);
        free(actual);
        actual = nuevo;
    }

    bool ok = (strcmp(actual, root) == 0);
    free(actual);
    return ok;
}


// Liberación de los nodos con algoritmo post-order
// O(n)
static void free_nodos(MerkleNode *nodo) {
    if (nodo == NULL) return;
    free_nodos(nodo->left);
    free_nodos(nodo->right);
    free(nodo->hash);
    free(nodo);
}

// O(n)
void merkle_tree_free(MerkleTree *tree) {
    if (tree == NULL) return;

    free_nodos(tree->root);

    for (size_t i = 0; i <= tree->height; i++)
        free(tree->levels[i]);

    free(tree->levels);
    free(tree->level_sizes);
    free(tree);
}

// Libera la prueba y sus hashes
// O(log n) un paso por nivel
void merkle_proof_free(MerkleProof *proof) {
    if (proof == NULL) return;
    for (size_t i = 0; i < proof->length; i++)
        free(proof->steps[i].hash);
    free(proof->steps);
    free(proof);
}

