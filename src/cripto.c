#include <string.h>
#include <openssl/evp.h>
#include <openssl/crypto.h>
#include "aleatorio.h"
#include "cripto.h"

/* AES-256-GCM com chave derivada por PBKDF2-HMAC-SHA256 */
static int aes(int enc, const char *protecao, Registro *r,
               const unsigned char *in, unsigned char *out) {
    unsigned char chave[32];
    int n, fim, ok = 0;
    EVP_CIPHER_CTX *c = EVP_CIPHER_CTX_new();
    if (c &&
        PKCS5_PBKDF2_HMAC(protecao, (int)strlen(protecao), r->salt, SALT_LEN,
                          ITERACOES, EVP_sha256(), sizeof chave, chave) == 1 &&
        EVP_CipherInit_ex(c, EVP_aes_256_gcm(), NULL, chave, r->iv, enc) == 1 &&
        EVP_CipherUpdate(c, out, &n, in, r->tam) == 1 &&
        (enc || EVP_CIPHER_CTX_ctrl(c, EVP_CTRL_GCM_SET_TAG, TAG_LEN, r->tag) == 1) &&
        EVP_CipherFinal_ex(c, out + n, &fim) == 1 &&
        (!enc || EVP_CIPHER_CTX_ctrl(c, EVP_CTRL_GCM_GET_TAG, TAG_LEN, r->tag) == 1))
        ok = 1;
    OPENSSL_cleanse(chave, sizeof chave);
    EVP_CIPHER_CTX_free(c);
    return ok;
}

int cifrar(const char *senha, const char *protecao, Registro *r) {
    r->tam = (int)strlen(senha);
    if (r->tam > TAM_MAX || !aleatorio_bytes(r->salt, SALT_LEN) ||
        !aleatorio_bytes(r->iv, IV_LEN)) return 0;
    return aes(1, protecao, r, (const unsigned char *)senha, r->dados);
}

int decifrar(const Registro *r, const char *protecao, char *saida) {
    Registro copia = *r;
    if (!aes(0, protecao, &copia, r->dados, (unsigned char *)saida)) {
        OPENSSL_cleanse(saida, TAM_MAX + 1);
        return 0;
    }
    saida[r->tam] = '\0';
    return 1;
}
