#ifndef CRIPTO_H
#define CRIPTO_H
#include "config.h"
typedef struct {
    unsigned char salt[SALT_LEN], iv[IV_LEN], tag[TAG_LEN];
    unsigned char dados[TAM_MAX];
    int tam;
} Registro;
int cifrar(const char *senha, const char *protecao, Registro *r);
int decifrar(const Registro *r, const char *protecao, char *saida);
#endif
