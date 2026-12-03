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
