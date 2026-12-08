#ifndef ALEATORIO_H
#define ALEATORIO_H
#include <stddef.h>
int aleatorio_bytes(unsigned char *buf, size_t n);
int aleatorio_indice(unsigned limite); /* [0, limite), limite <= 256 */
#endif
