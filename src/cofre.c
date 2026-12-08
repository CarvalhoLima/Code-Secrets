#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "cofre.h"

static void hex_escrever(FILE *f, const unsigned char *d, int n, char fim) {
    for (int i = 0; i < n; i++) fprintf(f, "%02x", d[i]);
    fputc(fim, f);
}

static int hex_ler(const char *t, unsigned char *d, int max) {
    int n = (int)strlen(t);
    if (n % 2 || n / 2 > max) return -1;
    for (int i = 0; i < n / 2; i++) {
        unsigned v;
        if (sscanf(t + 2 * i, "%2x", &v) != 1) return -1;
        d[i] = (unsigned char)v;
    }
    return n / 2;
}

long cofre_salvar(const Registro *r) {
    int fd = open(ARQUIVO_COFRE, O_RDWR | O_CREAT | O_APPEND, 0600);
    if (fd < 0) return 0;
    FILE *f = fdopen(fd, "a+");
    if (!f) { close(fd); return 0; }
    char l[512];
    long id = 1;
    rewind(f);
    while (fgets(l, sizeof l, f)) id++;
    fseek(f, 0, SEEK_END);
    hex_escrever(f, r->salt, SALT_LEN, ' ');
    hex_escrever(f, r->iv, IV_LEN, ' ');
    hex_escrever(f, r->tag, TAG_LEN, ' ');
    hex_escrever(f, r->dados, r->tam, '\n');
    return fclose(f) == 0 ? id : 0;
}

int cofre_ler(long id, Registro *r) {
    FILE *f = fopen(ARQUIVO_COFRE, "r");
    if (!f) return 0;
    char l[512], s[33], v[25], t[33], d[2 * TAM_MAX + 1];
    long atual = 0;
    int ok = 0;
    while (fgets(l, sizeof l, f)) {
        if (++atual != id) continue;
        if (sscanf(l, "%32s %24s %32s %256s", s, v, t, d) == 4 &&
            hex_ler(s, r->salt, SALT_LEN) == SALT_LEN &&
            hex_ler(v, r->iv, IV_LEN) == IV_LEN &&
            hex_ler(t, r->tag, TAG_LEN) == TAG_LEN) {
            r->tam = hex_ler(d, r->dados, TAM_MAX);
            ok = r->tam > 0;
        }
        break;
    }
    fclose(f);
    return ok;
}
