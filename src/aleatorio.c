#include <openssl/rand.h>
#include "aleatorio.h"

int aleatorio_bytes(unsigned char *buf, size_t n) {
    return RAND_bytes(buf, (int)n) == 1;
}

int aleatorio_indice(unsigned limite) {
    unsigned char b;
    unsigned teto = 256 - (256 % limite); /* evita vies de modulo */
    do {
        if (!aleatorio_bytes(&b, 1)) return -1;
    } while (b >= teto);
    return (int)(b % limite);
}
