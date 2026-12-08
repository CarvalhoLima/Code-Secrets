#ifndef COFRE_H
#define COFRE_H
#include "cripto.h"
long cofre_salvar(const Registro *r); /* ID ou 0 */
int cofre_ler(long id, Registro *r);
#endif
