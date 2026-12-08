#include <stdio.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>
#include "terminal.h"

int ler_oculto(const char *aviso, char *buf, size_t n) {
    struct termios antigo, novo;
    int tty = tcgetattr(STDIN_FILENO, &antigo) == 0;
    fputs(aviso, stderr);
    if (tty) {
        novo = antigo;
        novo.c_lflag &= ~(tcflag_t)ECHO;
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &novo);
    }
    int ok = fgets(buf, (int)n, stdin) != NULL;
    if (tty) tcsetattr(STDIN_FILENO, TCSAFLUSH, &antigo);
    fputc('\n', stderr);
    if (ok) buf[strcspn(buf, "\r\n")] = '\0';
    return ok;
}
