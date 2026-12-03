#ifndef MERKLE_H_INCLUDED
#define MERKLE_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

typedef struct MerkleNode {
    char * hash ; // Hash en formato hexadecimal ( string )
    struct MerkleNode * left ;
    struct MerkleNode * right ;
} MerkleNode ;

typedef struct {
    MerkleNode *root;        // raíz (apunta al MISMO nodo que levels[height][0])
    MerkleNode ***levels;    // arreglo de niveles: levels[0] = hojas, levels[height] = [raíz]
    size_t *level_sizes;     // cuántos nodos tiene cada nivel (paralelo a levels)
    size_t height;           // índice del último nivel = cantidad de niveles - 1
    size_t num_leaves;       // cantidad de hojas originales (count)
} MerkleTree;

typedef struct {
    char * hash ;
    int is_left ; // 1 si el hermano esta a la izquierda
} ProofStep ;

typedef struct {
ProofStep * steps ;
size_t length ;
} MerkleProof ;



char * hash_data ( const char * data ) ; // proporcionada
MerkleTree * merkle_tree_create ( char ** data , size_t count ) ;
char * merkle_tree_get_root ( MerkleTree * tree ) ;
MerkleProof * merkle_tree_get_proof ( MerkleTree * tree , size_t index ) ;
bool verify_proof ( const char * leaf_hash , MerkleProof * proof , const char * root ) ;
void merkle_tree_free ( MerkleTree * tree ) ;
void merkle_proof_free ( MerkleProof * proof ) ;



#endif // MERKLE_H_INCLUDED
