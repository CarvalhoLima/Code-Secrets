#include <string.h>
#include "aleatorio.h"
#include "config.h"
#include "gerador.h"

static const char *GRUPOS[] = {
    "abcdefghijklmnopqrstuvwxyz", "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
    "0123456789", "!@#$%&*()-_=+[]{};:,.?"
};

int gerar_senha(char *saida, size_t tam) {
    char todos[128] = "";
    if (tam < TAM_MIN || tam > TAM_MAX) return 0;
    for (int i = 0; i < 4; i++) strcat(todos, GRUPOS[i]);
    for (size_t i = 0; i < tam; i++) { /* um de cada grupo, resto livre */
        const char *g = i < 4 ? GRUPOS[i] : todos;
        int k = aleatorio_indice((unsigned)strlen(g));
        if (k < 0) return 0;
        saida[i] = g[k];
    }
    for (size_t i = tam - 1; i > 0; i--) { /* Fisher-Yates */
        int j = aleatorio_indice((unsigned)i + 1);
        if (j < 0) return 0;
        char t = saida[i]; saida[i] = saida[j]; saida[j] = t;
    }
    saida[tam] = '\0';
    return 1;
}
