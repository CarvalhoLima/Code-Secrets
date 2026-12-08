CC ?= cc
CFLAGS = -std=c11 -Wall -Wextra -O2 -D_POSIX_C_SOURCE=200809L -Iinclude
OBJ = $(patsubst %.c,%.o,$(wildcard src/*.c))

senhas: $(OBJ)
	$(CC) -o $@ $(OBJ) -lcrypto
$(OBJ): $(wildcard include/*.h)
clean:
	rm -f senhas $(OBJ)
