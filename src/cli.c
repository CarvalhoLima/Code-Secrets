#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/crypto.h>
#include "cli.h"
#include "cofre.h"
#include "gerador.h"
#include "terminal.h"

static long numero(const char *s) {
    char *fim;
    long v = strtol(s, &fim, 10);
    return (*s && !*fim) ? v : -1;
}

static int uso(void) {
    printf("Uso:\n  senhas gerar [quantidade 1-%d] [tamanho %d-%d]\n  senhas abrir <id>\n",
           QTD_MAX, TAM_MIN, TAM_MAX);
    return 1;
}

static int gerar(long qtd, long tam) {
    if (qtd < 1 || qtd > QTD_MAX || tam < TAM_MIN || tam > TAM_MAX) return uso();
    for (long i = 0; i < qtd; i++) {
        char senha[TAM_MAX + 1], protecao[TAM_MAX + 1];
        Registro r;
        long id = 0;
        if (gerar_senha(senha, (size_t)tam) &&
            gerar_senha(protecao, TAM_PADRAO) &&
            cifrar(senha, protecao, &r))
            id = cofre_salvar(&r);
        if (id) printf("ID: %ld\n  Senha:    %s\n  Protecao: %s\n", id, senha, protecao);
        OPENSSL_cleanse(senha, sizeof senha);
        OPENSSL_cleanse(protecao, sizeof protecao);
        if (!id) { fputs("Erro ao gerar ou salvar.\n", stderr); return 1; }
    }
    puts("\nGuarde as senhas de protecao: elas nao sao salvas.");
    return 0;
}

static int abrir(long id) {
    Registro r;
    char protecao[TAM_MAX + 2], senha[TAM_MAX + 1];
    if (!cofre_ler(id, &r)) { fputs("ID nao encontrado.\n", stderr); return 1; }
    if (!ler_oculto("Senha de protecao: ", protecao, sizeof protecao)) return 1;
    int ok = decifrar(&r, protecao, senha);
    if (ok) printf("Senha: %s\n", senha);
    else fputs("Senha incorreta ou cofre alterado.\n", stderr);
    OPENSSL_cleanse(protecao, sizeof protecao);
    OPENSSL_cleanse(senha, sizeof senha);
    return !ok;
}

int cli_executar(int argc, char **argv) {
    if (argc >= 2 && argc <= 4 && !strcmp(argv[1], "gerar"))
        return gerar(argc > 2 ? numero(argv[2]) : 1,
                     argc > 3 ? numero(argv[3]) : TAM_PADRAO);
    if (argc == 3 && !strcmp(argv[1], "abrir")) return abrir(numero(argv[2]));
    return uso();
}
